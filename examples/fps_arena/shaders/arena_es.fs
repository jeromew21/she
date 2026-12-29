#version 100
precision mediump float;

varying vec3 fragPosition;
varying vec2 fragTexCoord;
varying vec4 fragColor;
varying vec3 fragNormal;

uniform sampler2D texture0;
uniform vec4 colDiffuse;

uniform vec3 viewPos;
uniform vec3 viewDir;
uniform float time;
uniform float flashlightOn;

uniform vec3 flashPos;
uniform vec3 flashColor;
uniform float flashIntensity;

uniform vec3 pulsePos;
uniform vec3 pulseColor;
uniform float pulseIntensity;

vec3 calcPointLight(vec3 lightPos, vec3 lightCol, float intensity, float radius, vec3 N, vec3 V) {
    vec3 L = lightPos - fragPosition;
    float d = length(L);
    if (d > radius) return vec3(0.0);
    L /= max(d, 0.0001);
    float atten = clamp(1.0 - d / radius, 0.0, 1.0);
    atten = atten * atten;

    float diff = max(dot(N, L), 0.0);
    vec3 H = normalize(L + V);
    float spec = pow(max(dot(N, H), 0.0), 32.0) * 0.55;
    return lightCol * (diff + spec) * atten * intensity;
}

void main() {
    vec4 texel = texture2D(texture0, fragTexCoord) * colDiffuse * fragColor;
    vec3 N = normalize(fragNormal);
    vec3 V = normalize(viewPos - fragPosition);

    // 1. Hemisphere ambient (cool cyber sky + dark slate ground bounce)
    float hemi = N.y * 0.5 + 0.5;
    vec3 ambient = mix(vec3(0.08, 0.10, 0.16), vec3(0.22, 0.28, 0.42), hemi);

    // 2. Key directional sun light (warm retro-magenta) + cyan rim fill
    vec3 keyDir = normalize(vec3(0.15, 0.55, -0.82));
    vec3 rimDir = normalize(vec3(-0.65, 0.35, 0.68));
    float keyDiff = max(dot(N, keyDir), 0.0);
    float rimDiff = max(dot(N, rimDir), 0.0);
    vec3 Hkey = normalize(keyDir + V);
    float keySpec = pow(max(dot(N, Hkey), 0.0), 28.0) * 0.40;

    vec3 light = ambient
        + keyDiff * vec3(0.85, 0.72, 0.85)
        + rimDiff * vec3(0.16, 0.55, 0.74);
    vec3 specAccum = vec3(keySpec) * vec3(0.85, 0.92, 1.0);

    // 3. Four pulsing neon pillar point lights (scaled for 68x68 multi-level arena)
    float p1 = 0.85 + 0.20 * sin(time * 2.4);
    float p2 = 0.85 + 0.20 * sin(time * 2.4 + 1.57);
    light += calcPointLight(vec3(-16.0, 5.6, -16.0), vec3(0.15, 0.85, 1.00), 1.55 * p1, 28.0, N, V);
    light += calcPointLight(vec3( 16.0, 5.6, -16.0), vec3(1.00, 0.22, 0.65), 1.55 * p2, 28.0, N, V);
    light += calcPointLight(vec3(-16.0, 5.6,  16.0), vec3(1.00, 0.22, 0.65), 1.55 * p2, 28.0, N, V);
    light += calcPointLight(vec3( 16.0, 5.6,  16.0), vec3(0.15, 0.85, 1.00), 1.55 * p1, 28.0, N, V);

    // 4. Player tactical flashlight / spotlight
    if (flashlightOn > 0.5) {
        vec3 toFrag = fragPosition - viewPos;
        float distF = length(toFrag);
        vec3 Lf = -toFrag / max(distF, 0.0001);
        float theta = dot(normalize(toFrag), normalize(viewDir));
        float cone = smoothstep(0.84, 0.96, theta);
        float spotAtten = clamp(1.0 - distF / 26.0, 0.0, 1.0);
        spotAtten = spotAtten * spotAtten;
        float spotDiff = max(dot(N, Lf), 0.0);
        vec3 Hf = normalize(Lf + V);
        float spotSpec = pow(max(dot(N, Hf), 0.0), 36.0) * 0.65;
        light += vec3(0.90, 0.96, 1.0) * spotDiff * cone * spotAtten * 1.45;
        specAccum += vec3(0.85, 0.95, 1.0) * spotSpec * cone * spotAtten;
    }

    // 5. Dynamic muzzle flash / explosion point light
    if (flashIntensity > 0.01) {
        light += calcPointLight(flashPos, flashColor, flashIntensity, 18.0, N, V);
    }

    // 6. Dynamic laser / pickup glow point light
    if (pulseIntensity > 0.01) {
        light += calcPointLight(pulsePos, pulseColor, pulseIntensity, 11.0, N, V);
    }

    // 7. Subtle Fresnel edge rim glow
    float fresnel = pow(1.0 - max(dot(N, V), 0.0), 3.2) * 0.22;
    vec3 rimGlow = vec3(0.12, 0.58, 0.85) * fresnel;

    vec3 lit = texel.rgb * light + specAccum + rimGlow;

    // 8. Smooth atmospheric distance fog into sky color
    float dist = length(viewPos - fragPosition);
    float fog = clamp((dist - 34.0) / 64.0, 0.0, 0.86);
    vec3 fogCol = vec3(0.031, 0.043, 0.086);
    gl_FragColor = vec4(mix(lit, fogCol, fog), texel.a);
}
