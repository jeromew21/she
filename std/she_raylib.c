#include <math.h>
#include <raylib.h>
#include <rlgl.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef __APPLE__
#include <objc/message.h>
#include <objc/runtime.h>
#endif
#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#endif

typedef struct {
    int raster_size;
    Font font;
} CachedFont;

static char g_font_path[1024];
static CachedFont *g_fonts = NULL;
static int g_font_count = 0;
static int g_font_cap = 0;

#define SHE_RL_MAX_HANDLES 256
static Texture2D g_textures[SHE_RL_MAX_HANDLES];
static bool g_texture_used[SHE_RL_MAX_HANDLES];
static Sound g_sounds[SHE_RL_MAX_HANDLES];
static bool g_sound_used[SHE_RL_MAX_HANDLES];
static Music g_musics[SHE_RL_MAX_HANDLES];
static bool g_music_used[SHE_RL_MAX_HANDLES];
static Shader g_shaders[SHE_RL_MAX_HANDLES];
static bool g_shader_used[SHE_RL_MAX_HANDLES];
static Model g_models[SHE_RL_MAX_HANDLES];
static bool g_model_used[SHE_RL_MAX_HANDLES];

static float get_dpi_scale_x(void) {
#ifdef __EMSCRIPTEN__
    double dpr = EM_ASM_DOUBLE({ return window.devicePixelRatio || 1.0; });
    return dpr >= 1.0 ? (float)dpr : 1.0f;
#else
    int sw = GetScreenWidth();
    int rw = GetRenderWidth();
    if (sw > 0 && rw > sw) {
        return (float)rw / (float)sw;
    }
    Vector2 dpi = GetWindowScaleDPI();
    return dpi.x >= 1.0f ? dpi.x : 1.0f;
#endif
}

static float get_dpi_scale_y(void) {
#ifdef __EMSCRIPTEN__
    double dpr = EM_ASM_DOUBLE({ return window.devicePixelRatio || 1.0; });
    return dpr >= 1.0 ? (float)dpr : 1.0f;
#else
    int sh = GetScreenHeight();
    int rh = GetRenderHeight();
    if (sh > 0 && rh > sh) {
        return (float)rh / (float)sh;
    }
    Vector2 dpi = GetWindowScaleDPI();
    return dpi.y >= 1.0f ? dpi.y : 1.0f;
#endif
}

static float get_dpi_scale(void) {
    float sx = get_dpi_scale_x();
    float sy = get_dpi_scale_y();
    return sx > sy ? sx : sy;
}

static int64_t g_virt_w = 0;
static int64_t g_virt_h = 0;
static bool g_virt_active = false;
static double g_virt_scale = 1.0;
static double g_virt_ox = 0.0;
static double g_virt_oy = 0.0;

static float get_effective_font_scale(void) {
    float dpi = get_dpi_scale();
    float vscale = (g_virt_w > 0 && g_virt_h > 0) ? (float)g_virt_scale : 1.0f;
    float eff = dpi * vscale;
    float q = ceilf(eff * 2.0f) * 0.5f;
    if (q < 1.0f) q = 1.0f;
    if (q > 4.0f) q = 4.0f;
    return q;
}

static Font *find_cached_font(int raster_size) {
    for (int i = 0; i < g_font_count; ++i) {
        if (g_fonts[i].raster_size == raster_size) {
            return &g_fonts[i].font;
        }
    }
    return NULL;
}

static Font get_font_for_logical_size(int64_t handle, int64_t logical_size) {
    if (handle <= 0 || g_font_path[0] == '\0') {
        return GetFontDefault();
    }
    float eff_scale = get_effective_font_scale();
    int raster_size = (int)lroundf((float)logical_size * eff_scale);
    if (raster_size < 12) {
        raster_size = 12;
    }
    Font *cached = find_cached_font(raster_size);
    if (cached) {
        return *cached;
    }
    Font f = LoadFontEx(g_font_path, raster_size, NULL, 0);
    if (f.texture.id == 0) {
        return GetFontDefault();
    }
#ifdef __EMSCRIPTEN__
    SetTextureFilter(f.texture, TEXTURE_FILTER_BILINEAR);
#else
    GenTextureMipmaps(&f.texture);
    SetTextureFilter(f.texture, TEXTURE_FILTER_TRILINEAR);
#endif
    if (g_font_count >= g_font_cap) {
        int new_cap = g_font_cap == 0 ? 16 : g_font_cap * 2;
        CachedFont *grown = (CachedFont *)realloc(g_fonts, (size_t)new_cap * sizeof(CachedFont));
        if (grown) {
            g_fonts = grown;
            g_font_cap = new_cap;
        }
    }
    if (g_font_count < g_font_cap) {
        g_fonts[g_font_count].raster_size = raster_size;
        g_fonts[g_font_count].font = f;
        g_font_count++;
    }
    return f;
}

static Color unpack_color(int64_t rgba) {
    uint32_t u = (uint32_t)rgba;
    Color c;
    c.r = (unsigned char)(u & 0xFFu);
    c.g = (unsigned char)((u >> 8) & 0xFFu);
    c.b = (unsigned char)((u >> 16) & 0xFFu);
    c.a = (unsigned char)((u >> 24) & 0xFFu);
    return c;
}

// --- HiDPI Font, Wheel, Clipboard (preserved) ---

int64_t she_load_font(const char *path, int64_t size) {
    if (!path || path[0] == '\0') {
        return 0;
    }
    snprintf(g_font_path, sizeof(g_font_path), "%s", path);
    int raster_size = (int)size;
    if (raster_size < 8) {
        raster_size = 8;
    }
    if (!find_cached_font(raster_size)) {
        Font f = LoadFontEx(g_font_path, raster_size, NULL, 0);
        if (f.texture.id == 0) {
            return 0;
        }
#ifdef __EMSCRIPTEN__
        SetTextureFilter(f.texture, TEXTURE_FILTER_BILINEAR);
#else
        GenTextureMipmaps(&f.texture);
        SetTextureFilter(f.texture, TEXTURE_FILTER_TRILINEAR);
#endif
        if (g_font_count >= g_font_cap) {
            int new_cap = g_font_cap == 0 ? 16 : g_font_cap * 2;
            CachedFont *grown = (CachedFont *)realloc(g_fonts, (size_t)new_cap * sizeof(CachedFont));
            if (grown) {
                g_fonts = grown;
                g_font_cap = new_cap;
            }
        }
        if (g_font_count < g_font_cap) {
            g_fonts[g_font_count].raster_size = raster_size;
            g_fonts[g_font_count].font = f;
            g_font_count++;
        }
    }
    return 1;
}

void she_unload_font(int64_t handle) {
    (void)handle;
    for (int i = 0; i < g_font_count; ++i) {
        if (g_fonts[i].font.texture.id != 0) {
            UnloadFont(g_fonts[i].font);
        }
    }
    free(g_fonts);
    g_fonts = NULL;
    g_font_count = 0;
    g_font_cap = 0;
}

void she_draw_text_ex(int64_t font_handle, const char *text, int64_t x, int64_t y, int64_t size, int64_t spacing,
                      int64_t color_rgba) {
    if (!text || text[0] == '\0') {
        return;
    }
    Font f = get_font_for_logical_size(font_handle, size);
    Color col = unpack_color(color_rgba);
    float vs = g_virt_active ? (float)g_virt_scale : 1.0f;
    float sx = get_dpi_scale_x() * vs;
    float sy = get_dpi_scale_y() * vs;

    float scale = (float)size / (float)f.baseSize;
    float cursor_x = (float)x;
    float base_y = roundf((float)y * sy) / sy;

    const char *p = text;
    while (*p != '\0') {
        int cp_bytes = 0;
        int cp = GetCodepointNext(p, &cp_bytes);
        if (cp_bytes <= 0) {
            break;
        }
        int idx = GetGlyphIndex(f, cp);
        if (cp != ' ' && cp != '\t') {
            float draw_x = roundf(cursor_x * sx) / sx;
            Vector2 pos = {draw_x, base_y};
            DrawTextCodepoint(f, cp, pos, (float)size, col);
        }
        float adv = 0.0f;
        if (idx >= 0 && idx < f.glyphCount) {
            adv = (f.glyphs[idx].advanceX == 0) ? f.recs[idx].width * scale : (float)f.glyphs[idx].advanceX * scale;
        }
        cursor_x += adv + (float)spacing;
        p += cp_bytes;
    }
}

int64_t she_measure_text_ex(int64_t font_handle, const char *text, int64_t size, int64_t spacing) {
    if (!text || text[0] == '\0') {
        return 0;
    }
    Font f = get_font_for_logical_size(font_handle, size);
    float scale = (float)size / (float)f.baseSize;
    float width = 0.0f;
    const char *p = text;
    while (*p != '\0') {
        int cp_bytes = 0;
        int cp = GetCodepointNext(p, &cp_bytes);
        if (cp_bytes <= 0) {
            break;
        }
        int idx = GetGlyphIndex(f, cp);
        float adv = 0.0f;
        if (idx >= 0 && idx < f.glyphCount) {
            adv = (f.glyphs[idx].advanceX == 0) ? f.recs[idx].width * scale : (float)f.glyphs[idx].advanceX * scale;
        }
        width += adv + (float)spacing;
        p += cp_bytes;
    }
    return (int64_t)lroundf(width);
}

int64_t she_get_dpi_scale_pct(void) {
    return (int64_t)lroundf(get_dpi_scale() * 100.0f);
}

int64_t she_get_mouse_wheel(void) {
    return (int64_t)lroundf(GetMouseWheelMove());
}

void she_set_clipboard(const char *text) {
    SetClipboardText(text ? text : "");
}

const char *she_get_clipboard(void) {
    const char *s = GetClipboardText();
    return s ? s : "";
}

// --- Window, Timing & Cursor ---

#ifdef __APPLE__
static double g_macos_pinch_delta = 0.0;
static bool g_macos_pinch_installed = false;

static void she_macos_magnify_handler(id self, SEL _cmd, id event) {
    (void)self;
    (void)_cmd;
    if (!event) return;
    SEL mag_sel = sel_registerName("magnification");
#if defined(__x86_64__)
    double mag = ((double (*)(id, SEL))objc_msgSend_fpret)(event, mag_sel);
#else
    double mag = ((double (*)(id, SEL))objc_msgSend)(event, mag_sel);
#endif
    g_macos_pinch_delta += mag;
}

static void she_macos_install_pinch_monitor(void) {
    if (g_macos_pinch_installed) return;
    Class cls = objc_getClass("GLFWContentView");
    if (!cls) cls = objc_getClass("NSView");
    if (cls) {
        SEL sel = sel_registerName("magnifyWithEvent:");
        class_addMethod(cls, sel, (IMP)she_macos_magnify_handler, "v@:@");
        g_macos_pinch_installed = true;
    }
}
#endif

void she_rl_set_config_flags(int64_t flags) { SetConfigFlags((unsigned int)flags); }
void she_rl_init_window(int64_t w, int64_t h, const char *title) {
#ifdef __EMSCRIPTEN__
    int bw = EM_ASM_INT({ return Math.floor(window.innerWidth * (window.devicePixelRatio || 1)); });
    int bh = EM_ASM_INT({ return Math.floor(window.innerHeight * (window.devicePixelRatio || 1)); });
    if (bw > 0 && bh > 0) {
        w = (int64_t)bw;
        h = (int64_t)bh;
    }
#endif
    InitWindow((int)w, (int)h, title ? title : "");
#ifdef __APPLE__
    she_macos_install_pinch_monitor();
#endif
}
void she_rl_close_window(void) { CloseWindow(); }
bool she_rl_window_should_close(void) { return WindowShouldClose(); }
void she_rl_set_window_title(const char *title) { SetWindowTitle(title ? title : ""); }
void she_rl_set_window_size(int64_t w, int64_t h) { SetWindowSize((int)w, (int)h); }
void she_rl_set_window_position(int64_t x, int64_t y) { SetWindowPosition((int)x, (int)y); }
void she_rl_set_exit_key(int64_t key) { SetExitKey((int)key); }
void she_rl_set_target_fps(int64_t fps) { SetTargetFPS((int)fps); }
int64_t she_rl_get_screen_width(void) { return (int64_t)GetScreenWidth(); }
int64_t she_rl_get_screen_height(void) { return (int64_t)GetScreenHeight(); }
int64_t she_rl_get_render_width(void) { return (int64_t)GetRenderWidth(); }
int64_t she_rl_get_render_height(void) { return (int64_t)GetRenderHeight(); }
bool she_rl_is_window_resized(void) { return IsWindowResized(); }
bool she_rl_is_window_focused(void) { return IsWindowFocused(); }
void she_rl_toggle_fullscreen(void) { ToggleFullscreen(); }
double she_rl_get_frame_time(void) { return (double)GetFrameTime(); }
double she_rl_get_time(void) { return GetTime(); }
int64_t she_rl_get_fps(void) { return (int64_t)GetFPS(); }
void she_rl_hide_cursor(void) { HideCursor(); }
void she_rl_show_cursor(void) { ShowCursor(); }
bool she_rl_is_cursor_hidden(void) { return IsCursorHidden(); }

static void she_rl_update_virtual_metrics(void) {
    if (g_virt_w <= 0 || g_virt_h <= 0) {
        g_virt_scale = 1.0;
        g_virt_ox = 0.0;
        g_virt_oy = 0.0;
        return;
    }
    double sw = (double)GetScreenWidth();
    double sh = (double)GetScreenHeight();
    if (sw <= 0.0 || sh <= 0.0) {
        g_virt_scale = 1.0;
        g_virt_ox = 0.0;
        g_virt_oy = 0.0;
        return;
    }
    double sx = sw / (double)g_virt_w;
    double sy = sh / (double)g_virt_h;
    g_virt_scale = (sx < sy) ? sx : sy;
    if (g_virt_scale <= 0.0001) g_virt_scale = 0.0001;
    g_virt_ox = (sw - (double)g_virt_w * g_virt_scale) * 0.5;
    g_virt_oy = (sh - (double)g_virt_h * g_virt_scale) * 0.5;
}

void she_rl_set_virtual_size(int64_t w, int64_t h) {
    g_virt_w = w;
    g_virt_h = h;
    she_rl_update_virtual_metrics();
}

void she_rl_set_window_min_size(int64_t w, int64_t h) {
    SetWindowMinSize((int)w, (int)h);
}

// --- Drawing, Scissors & Camera2D ---

void she_rl_begin_drawing(void) {
#ifdef __EMSCRIPTEN__
    int bw = EM_ASM_INT({ return Math.floor(window.innerWidth * (window.devicePixelRatio || 1)); });
    int bh = EM_ASM_INT({ return Math.floor(window.innerHeight * (window.devicePixelRatio || 1)); });
    if (bw > 0 && bh > 0 && (bw != GetScreenWidth() || bh != GetScreenHeight())) {
        SetWindowSize(bw, bh);
    }
#endif
    BeginDrawing();
    if (g_virt_w > 0 && g_virt_h > 0) {
        she_rl_update_virtual_metrics();
        ClearBackground((Color){ 10, 12, 18, 255 });
        int vx = (int)floor(g_virt_ox + 0.5);
        int vy = (int)floor(g_virt_oy + 0.5);
        int vw = (int)floor((double)g_virt_w * g_virt_scale + 0.5);
        int vh = (int)floor((double)g_virt_h * g_virt_scale + 0.5);
        BeginScissorMode(vx, vy, vw, vh);
        rlDrawRenderBatchActive();
        rlPushMatrix();
        rlTranslatef((float)g_virt_ox, (float)g_virt_oy, 0.0f);
        rlScalef((float)g_virt_scale, (float)g_virt_scale, 1.0f);
        g_virt_active = true;
    } else {
        g_virt_active = false;
    }
}
void she_rl_end_drawing(void) {
    if (g_virt_active) {
        rlDrawRenderBatchActive();
        rlPopMatrix();
        EndScissorMode();
        g_virt_active = false;
    }
    EndDrawing();
#if defined(__EMSCRIPTEN__) && !defined(SHE_RL_NO_ASYNCIFY)
    emscripten_sleep(0);
#endif
}
void she_rl_clear_background(int64_t rgba) {
    if (g_virt_active) {
        DrawRectangle(0, 0, (int)g_virt_w, (int)g_virt_h, unpack_color(rgba));
    } else {
        ClearBackground(unpack_color(rgba));
    }
}
void she_rl_begin_scissor_mode(int64_t x, int64_t y, int64_t w, int64_t h) {
    if (g_virt_active) {
        int sx = (int)floor(g_virt_ox + (double)x * g_virt_scale + 0.5);
        int sy = (int)floor(g_virt_oy + (double)y * g_virt_scale + 0.5);
        int sw = (int)floor((double)w * g_virt_scale + 0.5);
        int sh = (int)floor((double)h * g_virt_scale + 0.5);
        BeginScissorMode(sx, sy, sw, sh);
    } else {
        BeginScissorMode((int)x, (int)y, (int)w, (int)h);
    }
}
void she_rl_end_scissor_mode(void) {
    if (g_virt_active) {
        int vx = (int)floor(g_virt_ox + 0.5);
        int vy = (int)floor(g_virt_oy + 0.5);
        int vw = (int)floor((double)g_virt_w * g_virt_scale + 0.5);
        int vh = (int)floor((double)g_virt_h * g_virt_scale + 0.5);
        BeginScissorMode(vx, vy, vw, vh);
    } else {
        EndScissorMode();
    }
}
void she_rl_begin_mode_2d(double ox, double oy, double tx, double ty, double rot, double zoom) {
    Camera2D cam;
    cam.offset = (Vector2){(float)ox, (float)oy};
    cam.target = (Vector2){(float)tx, (float)ty};
    cam.rotation = (float)rot;
    cam.zoom = (float)zoom;
    BeginMode2D(cam);
}
void she_rl_end_mode_2d(void) { EndMode2D(); }

// --- Shapes & Collisions ---

void she_rl_draw_pixel(int64_t x, int64_t y, int64_t rgba) { DrawPixel((int)x, (int)y, unpack_color(rgba)); }
void she_rl_draw_line(int64_t x1, int64_t y1, int64_t x2, int64_t y2, int64_t rgba) {
    DrawLine((int)x1, (int)y1, (int)x2, (int)y2, unpack_color(rgba));
}
void she_rl_draw_line_ex(double x1, double y1, double x2, double y2, double thick, int64_t rgba) {
    DrawLineEx((Vector2){(float)x1, (float)y1}, (Vector2){(float)x2, (float)y2}, (float)thick, unpack_color(rgba));
}
void she_rl_draw_circle(int64_t cx, int64_t cy, double radius, int64_t rgba) {
    DrawCircle((int)cx, (int)cy, (float)radius, unpack_color(rgba));
}
void she_rl_draw_circle_v(double cx, double cy, double radius, int64_t rgba) {
    DrawCircleV((Vector2){(float)cx, (float)cy}, (float)radius, unpack_color(rgba));
}
void she_rl_draw_circle_lines(int64_t cx, int64_t cy, double radius, int64_t rgba) {
    DrawCircleLines((int)cx, (int)cy, (float)radius, unpack_color(rgba));
}
void she_rl_draw_ellipse(int64_t cx, int64_t cy, double rx, double ry, int64_t rgba) {
    DrawEllipse((int)cx, (int)cy, (float)rx, (float)ry, unpack_color(rgba));
}
void she_rl_draw_ring(double cx, double cy, double inner_r, double outer_r, double start_a, double end_a,
                      int64_t segs, int64_t rgba) {
    DrawRing((Vector2){(float)cx, (float)cy}, (float)inner_r, (float)outer_r, (float)start_a, (float)end_a,
             (int)segs, unpack_color(rgba));
}
void she_rl_draw_rectangle(int64_t x, int64_t y, int64_t w, int64_t h, int64_t rgba) {
    DrawRectangle((int)x, (int)y, (int)w, (int)h, unpack_color(rgba));
}
void she_rl_draw_rectangle_lines(int64_t x, int64_t y, int64_t w, int64_t h, int64_t rgba) {
    DrawRectangleLines((int)x, (int)y, (int)w, (int)h, unpack_color(rgba));
}
void she_rl_draw_rectangle_rounded(double x, double y, double w, double h, double roundness, int64_t segs,
                                   int64_t rgba) {
    DrawRectangleRounded((Rectangle){(float)x, (float)y, (float)w, (float)h}, (float)roundness, (int)segs,
                         unpack_color(rgba));
}
void she_rl_draw_rectangle_rounded_lines(double x, double y, double w, double h, double roundness, int64_t segs,
                                         int64_t rgba) {
    DrawRectangleRoundedLines((Rectangle){(float)x, (float)y, (float)w, (float)h}, (float)roundness, (int)segs,
                              unpack_color(rgba));
}
void she_rl_draw_triangle(double x1, double y1, double x2, double y2, double x3, double y3, int64_t rgba) {
    DrawTriangle((Vector2){(float)x1, (float)y1}, (Vector2){(float)x2, (float)y2}, (Vector2){(float)x3, (float)y3},
                 unpack_color(rgba));
}
void she_rl_draw_triangle_lines(double x1, double y1, double x2, double y2, double x3, double y3, int64_t rgba) {
    DrawTriangleLines((Vector2){(float)x1, (float)y1}, (Vector2){(float)x2, (float)y2},
                      (Vector2){(float)x3, (float)y3}, unpack_color(rgba));
}
void she_rl_draw_poly(double cx, double cy, int64_t sides, double radius, double rot, int64_t rgba) {
    DrawPoly((Vector2){(float)cx, (float)cy}, (int)sides, (float)radius, (float)rot, unpack_color(rgba));
}
bool she_rl_check_collision_recs(double x1, double y1, double w1, double h1, double x2, double y2, double w2,
                                 double h2) {
    return CheckCollisionRecs((Rectangle){(float)x1, (float)y1, (float)w1, (float)h1},
                              (Rectangle){(float)x2, (float)y2, (float)w2, (float)h2});
}
bool she_rl_check_collision_circles(double x1, double y1, double r1, double x2, double y2, double r2) {
    return CheckCollisionCircles((Vector2){(float)x1, (float)y1}, (float)r1, (Vector2){(float)x2, (float)y2},
                                 (float)r2);
}
bool she_rl_check_collision_point_rec(double px, double py, double x, double y, double w, double h) {
    return CheckCollisionPointRec((Vector2){(float)px, (float)py}, (Rectangle){(float)x, (float)y, (float)w, (float)h});
}
bool she_rl_check_collision_point_circle(double px, double py, double cx, double cy, double r) {
    return CheckCollisionPointCircle((Vector2){(float)px, (float)py}, (Vector2){(float)cx, (float)cy}, (float)r);
}

// --- Text ---

void she_rl_draw_text(const char *text, int64_t x, int64_t y, int64_t size, int64_t rgba) {
    DrawText(text ? text : "", (int)x, (int)y, (int)size, unpack_color(rgba));
}
int64_t she_rl_measure_text(const char *text, int64_t size) {
    return (int64_t)MeasureText(text ? text : "", (int)size);
}

// --- Textures ---

int64_t she_rl_load_texture(const char *path) {
    if (!path || path[0] == '\0') {
        return 0;
    }
    Texture2D tex = LoadTexture(path);
    if (tex.id == 0) {
        return 0;
    }
    GenTextureMipmaps(&tex);
    SetTextureFilter(tex, TEXTURE_FILTER_TRILINEAR);
    for (int i = 1; i < SHE_RL_MAX_HANDLES; ++i) {
        if (!g_texture_used[i]) {
            g_texture_used[i] = true;
            g_textures[i] = tex;
            return (int64_t)i;
        }
    }
    UnloadTexture(tex);
    return 0;
}
void she_rl_unload_texture(int64_t handle) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_texture_used[handle]) {
        UnloadTexture(g_textures[handle]);
        g_texture_used[handle] = false;
    }
}
int64_t she_rl_get_texture_width(int64_t handle) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_texture_used[handle]) {
        return (int64_t)g_textures[handle].width;
    }
    return 0;
}
int64_t she_rl_get_texture_height(int64_t handle) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_texture_used[handle]) {
        return (int64_t)g_textures[handle].height;
    }
    return 0;
}
void she_rl_draw_texture(int64_t handle, int64_t x, int64_t y, int64_t tint) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_texture_used[handle]) {
        DrawTexture(g_textures[handle], (int)x, (int)y, unpack_color(tint));
    }
}
void she_rl_draw_texture_pro(int64_t handle, double sx, double sy, double sw, double sh, double dx, double dy,
                             double dw, double dh, double ox, double oy, double rot, int64_t tint) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_texture_used[handle]) {
        DrawTexturePro(g_textures[handle], (Rectangle){(float)sx, (float)sy, (float)sw, (float)sh},
                       (Rectangle){(float)dx, (float)dy, (float)dw, (float)dh}, (Vector2){(float)ox, (float)oy},
                       (float)rot, unpack_color(tint));
    }
}

// --- Input (Keyboard, Mouse, Gamepad) ---

bool she_rl_is_key_pressed(int64_t key) { return IsKeyPressed((int)key); }
bool she_rl_is_key_pressed_repeat(int64_t key) { return IsKeyPressedRepeat((int)key); }
bool she_rl_is_key_down(int64_t key) { return IsKeyDown((int)key); }
bool she_rl_is_key_released(int64_t key) { return IsKeyReleased((int)key); }
bool she_rl_is_key_up(int64_t key) { return IsKeyUp((int)key); }
int64_t she_rl_get_key_pressed(void) { return (int64_t)GetKeyPressed(); }
int64_t she_rl_get_char_pressed(void) { return (int64_t)GetCharPressed(); }

int64_t she_rl_get_mouse_x(void) {
    if (g_virt_w > 0 && g_virt_h > 0) {
        she_rl_update_virtual_metrics();
        return (int64_t)floor(((double)GetMouseX() - g_virt_ox) / g_virt_scale + 0.5);
    }
    return (int64_t)GetMouseX();
}
int64_t she_rl_get_mouse_y(void) {
    if (g_virt_w > 0 && g_virt_h > 0) {
        she_rl_update_virtual_metrics();
        return (int64_t)floor(((double)GetMouseY() - g_virt_oy) / g_virt_scale + 0.5);
    }
    return (int64_t)GetMouseY();
}
double she_rl_get_mouse_delta_x(void) {
    if (g_virt_w > 0 && g_virt_h > 0) {
        she_rl_update_virtual_metrics();
        return (double)GetMouseDelta().x / g_virt_scale;
    }
    return (double)GetMouseDelta().x;
}
double she_rl_get_mouse_delta_y(void) {
    if (g_virt_w > 0 && g_virt_h > 0) {
        she_rl_update_virtual_metrics();
        return (double)GetMouseDelta().y / g_virt_scale;
    }
    return (double)GetMouseDelta().y;
}
void she_rl_set_mouse_position(int64_t x, int64_t y) { SetMousePosition((int)x, (int)y); }
bool she_rl_is_mouse_button_pressed(int64_t btn) { return IsMouseButtonPressed((int)btn); }
bool she_rl_is_mouse_button_down(int64_t btn) { return IsMouseButtonDown((int)btn); }
bool she_rl_is_mouse_button_released(int64_t btn) { return IsMouseButtonReleased((int)btn); }
bool she_rl_is_mouse_button_up(int64_t btn) { return IsMouseButtonUp((int)btn); }
double she_rl_get_mouse_wheel_move(void) { return (double)GetMouseWheelMove(); }
double she_rl_get_mouse_wheel_move_x(void) { return (double)GetMouseWheelMoveV().x; }
double she_rl_get_mouse_wheel_move_y(void) { return (double)GetMouseWheelMoveV().y; }
double she_rl_get_pinch_delta(void) {
#ifdef __APPLE__
    double d = g_macos_pinch_delta;
    g_macos_pinch_delta = 0.0;
    return d;
#else
    return 0.0;
#endif
}

bool she_rl_is_gamepad_available(int64_t gp) { return IsGamepadAvailable((int)gp); }
bool she_rl_is_gamepad_button_pressed(int64_t gp, int64_t btn) { return IsGamepadButtonPressed((int)gp, (int)btn); }
bool she_rl_is_gamepad_button_down(int64_t gp, int64_t btn) { return IsGamepadButtonDown((int)gp, (int)btn); }
double she_rl_get_gamepad_axis_movement(int64_t gp, int64_t axis) {
    return (double)GetGamepadAxisMovement((int)gp, (int)axis);
}

// --- Audio ---

void she_rl_init_audio_device(void) { InitAudioDevice(); }
void she_rl_close_audio_device(void) { CloseAudioDevice(); }
bool she_rl_is_audio_device_ready(void) { return IsAudioDeviceReady(); }
void she_rl_set_master_volume(double vol) { SetMasterVolume((float)vol); }

int64_t she_rl_load_sound(const char *path) {
    if (!path || path[0] == '\0') {
        return 0;
    }
    Sound s = LoadSound(path);
    for (int i = 1; i < SHE_RL_MAX_HANDLES; ++i) {
        if (!g_sound_used[i]) {
            g_sound_used[i] = true;
            g_sounds[i] = s;
            return (int64_t)i;
        }
    }
    UnloadSound(s);
    return 0;
}
void she_rl_unload_sound(int64_t handle) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_sound_used[handle]) {
        UnloadSound(g_sounds[handle]);
        g_sound_used[handle] = false;
    }
}
void she_rl_play_sound(int64_t handle) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_sound_used[handle]) {
        PlaySound(g_sounds[handle]);
    }
}
void she_rl_stop_sound(int64_t handle) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_sound_used[handle]) {
        StopSound(g_sounds[handle]);
    }
}
void she_rl_set_sound_volume(int64_t handle, double vol) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_sound_used[handle]) {
        SetSoundVolume(g_sounds[handle], (float)vol);
    }
}
bool she_rl_is_sound_playing(int64_t handle) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_sound_used[handle]) {
        return IsSoundPlaying(g_sounds[handle]);
    }
    return false;
}

int64_t she_rl_load_music(const char *path) {
    if (!path || path[0] == '\0') {
        return 0;
    }
    Music m = LoadMusicStream(path);
    for (int i = 1; i < SHE_RL_MAX_HANDLES; ++i) {
        if (!g_music_used[i]) {
            g_music_used[i] = true;
            g_musics[i] = m;
            return (int64_t)i;
        }
    }
    UnloadMusicStream(m);
    return 0;
}
void she_rl_unload_music(int64_t handle) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_music_used[handle]) {
        UnloadMusicStream(g_musics[handle]);
        g_music_used[handle] = false;
    }
}
void she_rl_play_music(int64_t handle) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_music_used[handle]) {
        PlayMusicStream(g_musics[handle]);
    }
}
void she_rl_update_music(int64_t handle) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_music_used[handle]) {
        UpdateMusicStream(g_musics[handle]);
    }
}
void she_rl_stop_music(int64_t handle) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_music_used[handle]) {
        StopMusicStream(g_musics[handle]);
    }
}
void she_rl_pause_music(int64_t handle) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_music_used[handle]) {
        PauseMusicStream(g_musics[handle]);
    }
}
void she_rl_resume_music(int64_t handle) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_music_used[handle]) {
        ResumeMusicStream(g_musics[handle]);
    }
}
void she_rl_set_music_volume(int64_t handle, double vol) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_music_used[handle]) {
        SetMusicVolume(g_musics[handle], (float)vol);
    }
}

// --- 3D Camera, Cursor Lock & 3D Primitives ---
void she_rl_disable_cursor(void) {
    DisableCursor();
}
void she_rl_enable_cursor(void) {
    EnableCursor();
}
void she_rl_begin_mode_3d(double px, double py, double pz,
                          double tx, double ty, double tz,
                          double ux, double uy, double uz,
                          double fovy, int64_t projection) {
    Camera3D cam = {0};
    cam.position = (Vector3){(float)px, (float)py, (float)pz};
    cam.target = (Vector3){(float)tx, (float)ty, (float)tz};
    cam.up = (Vector3){(float)ux, (float)uy, (float)uz};
    cam.fovy = (float)fovy;
    cam.projection = (int)projection;
    BeginMode3D(cam);
}
void she_rl_end_mode_3d(void) {
    EndMode3D();
}
void she_rl_draw_line_3d(double x1, double y1, double z1,
                         double x2, double y2, double z2, int64_t rgba) {
    DrawLine3D((Vector3){(float)x1, (float)y1, (float)z1},
               (Vector3){(float)x2, (float)y2, (float)z2},
               unpack_color(rgba));
}
void she_rl_draw_plane(double cx, double cy, double cz,
                       double sx, double sz, int64_t rgba) {
    DrawPlane((Vector3){(float)cx, (float)cy, (float)cz},
              (Vector2){(float)sx, (float)sz},
              unpack_color(rgba));
}
void she_rl_draw_grid(int64_t slices, double spacing) {
    DrawGrid((int)slices, (float)spacing);
}
void she_rl_draw_cube(double x, double y, double z,
                      double w, double h, double l, int64_t rgba) {
    DrawCube((Vector3){(float)x, (float)y, (float)z},
             (float)w, (float)h, (float)l, unpack_color(rgba));
}
void she_rl_draw_cube_wires(double x, double y, double z,
                            double w, double h, double l, int64_t rgba) {
    DrawCubeWires((Vector3){(float)x, (float)y, (float)z},
                  (float)w, (float)h, (float)l, unpack_color(rgba));
}
void she_rl_draw_sphere(double x, double y, double z,
                        double radius, int64_t rgba) {
    DrawSphere((Vector3){(float)x, (float)y, (float)z},
               (float)radius, unpack_color(rgba));
}
void she_rl_draw_sphere_wires(double x, double y, double z,
                              double radius, int64_t rings, int64_t slices, int64_t rgba) {
    DrawSphereWires((Vector3){(float)x, (float)y, (float)z},
                    (float)radius, (int)rings, (int)slices, unpack_color(rgba));
}
void she_rl_draw_cylinder(double x, double y, double z,
                          double r_top, double r_bottom, double height,
                          int64_t slices, int64_t rgba) {
    DrawCylinder((Vector3){(float)x, (float)y, (float)z},
                 (float)r_top, (float)r_bottom, (float)height,
                 (int)slices, unpack_color(rgba));
}
void she_rl_draw_cylinder_wires(double x, double y, double z,
                                double r_top, double r_bottom, double height,
                                int64_t slices, int64_t rgba) {
    DrawCylinderWires((Vector3){(float)x, (float)y, (float)z},
                      (float)r_top, (float)r_bottom, (float)height,
                      (int)slices, unpack_color(rgba));
}

// --- Shaders, Procedural Textures & 3D Models ---
int64_t she_rl_load_shader_mem(const char *vs, const char *fs) {
    Shader s = LoadShaderFromMemory(vs, fs);
    for (int i = 1; i < SHE_RL_MAX_HANDLES; ++i) {
        if (!g_shader_used[i]) {
            g_shader_used[i] = true;
            g_shaders[i] = s;
            return (int64_t)i;
        }
    }
    UnloadShader(s);
    return 0;
}
void she_rl_unload_shader(int64_t handle) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_shader_used[handle]) {
        UnloadShader(g_shaders[handle]);
        g_shader_used[handle] = false;
    }
}
void she_rl_begin_shader_mode(int64_t handle) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_shader_used[handle]) {
        BeginShaderMode(g_shaders[handle]);
    }
}
void she_rl_end_shader_mode(void) {
    EndShaderMode();
}
void she_rl_set_shader_vec3(int64_t handle, const char *name, double x, double y, double z) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_shader_used[handle] && name) {
        int loc = GetShaderLocation(g_shaders[handle], name);
        if (loc >= 0) {
            float v[3] = {(float)x, (float)y, (float)z};
            SetShaderValue(g_shaders[handle], loc, v, SHADER_UNIFORM_VEC3);
        }
    }
}
void she_rl_set_shader_float(int64_t handle, const char *name, double val) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_shader_used[handle] && name) {
        int loc = GetShaderLocation(g_shaders[handle], name);
        if (loc >= 0) {
            float v = (float)val;
            SetShaderValue(g_shaders[handle], loc, &v, SHADER_UNIFORM_FLOAT);
        }
    }
}

static int64_t register_texture(Texture2D tex) {
    for (int i = 1; i < SHE_RL_MAX_HANDLES; ++i) {
        if (!g_texture_used[i]) {
            g_texture_used[i] = true;
            g_textures[i] = tex;
            return (int64_t)i;
        }
    }
    UnloadTexture(tex);
    return 0;
}

int64_t she_rl_gen_cyber_floor_tex(void) {
    const int sz = 256;
    Image img = GenImageColor(sz, sz, (Color){18, 23, 36, 255});
    // Subtle sub-grid every 64px
    for (int y = 0; y < sz; ++y) {
        for (int x = 0; x < sz; ++x) {
            bool outer = (x < 4 || y < 4 || x >= sz - 4 || y >= sz - 4);
            bool mid = ((x >= 126 && x <= 129) || (y >= 126 && y <= 129));
            if (outer) {
                ImageDrawPixel(&img, x, y, (Color){35, 215, 245, 255});
            } else if (mid) {
                ImageDrawPixel(&img, x, y, (Color){34, 62, 92, 255});
            } else if (((x / 32) + (y / 32)) % 2 == 0) {
                ImageDrawPixel(&img, x, y, (Color){22, 28, 44, 255});
            }
        }
    }
    Texture2D tex = LoadTextureFromImage(img);
    UnloadImage(img);
    GenTextureMipmaps(&tex);
    SetTextureFilter(tex, TEXTURE_FILTER_TRILINEAR);
    SetTextureWrap(tex, TEXTURE_WRAP_REPEAT);
    return register_texture(tex);
}

int64_t she_rl_gen_panel_tex(int64_t base_rgba, int64_t accent_rgba) {
    const int sz = 128;
    Color base = unpack_color(base_rgba);
    Color acc = unpack_color(accent_rgba);
    Color dark = (Color){(unsigned char)(base.r / 2), (unsigned char)(base.g / 2), (unsigned char)(base.b / 2), 255};
    Image img = GenImageColor(sz, sz, base);
    for (int y = 0; y < sz; ++y) {
        for (int x = 0; x < sz; ++x) {
            if (x < 4 || y < 4 || x >= sz - 4 || y >= sz - 4) {
                ImageDrawPixel(&img, x, y, dark);
            } else if (x == 6 || y == 6 || x == sz - 7 || y == sz - 7) {
                ImageDrawPixel(&img, x, y, acc);
            } else if ((y >= 58 && y <= 62) || (x >= 62 && x <= 65 && y > 16 && y < sz - 16)) {
                ImageDrawPixel(&img, x, y, dark);
            }
        }
    }
    Texture2D tex = LoadTextureFromImage(img);
    UnloadImage(img);
    GenTextureMipmaps(&tex);
    SetTextureFilter(tex, TEXTURE_FILTER_TRILINEAR);
    return register_texture(tex);
}

int64_t she_rl_gen_crate_tex(void) {
    const int sz = 128;
    Color base = (Color){108, 76, 52, 255};
    Color frame = (Color){54, 38, 26, 255};
    Color stripe = (Color){235, 168, 62, 255};
    Image img = GenImageColor(sz, sz, base);
    for (int y = 0; y < sz; ++y) {
        for (int x = 0; x < sz; ++x) {
            if (x < 10 || y < 10 || x >= sz - 10 || y >= sz - 10) {
                ImageDrawPixel(&img, x, y, (((x + y) / 12) % 2 == 0) ? stripe : frame);
            } else if (abs(x - y) < 4 || abs((sz - 1 - x) - y) < 4) {
                ImageDrawPixel(&img, x, y, frame);
            }
        }
    }
    Texture2D tex = LoadTextureFromImage(img);
    UnloadImage(img);
    GenTextureMipmaps(&tex);
    SetTextureFilter(tex, TEXTURE_FILTER_TRILINEAR);
    return register_texture(tex);
}

static int64_t register_model(Model m) {
    for (int i = 1; i < SHE_RL_MAX_HANDLES; ++i) {
        if (!g_model_used[i]) {
            g_model_used[i] = true;
            g_models[i] = m;
            return (int64_t)i;
        }
    }
    UnloadModel(m);
    return 0;
}

int64_t she_rl_gen_cube_model(double w, double h, double l) {
    return register_model(LoadModelFromMesh(GenMeshCube((float)w, (float)h, (float)l)));
}
int64_t she_rl_gen_plane_model(double w, double l, int64_t rx, int64_t rz) {
    Mesh mesh = GenMeshPlane((float)w, (float)l, 1, 1);
    if (mesh.texcoords) {
        for (int i = 0; i < mesh.vertexCount; ++i) {
            mesh.texcoords[i * 2] *= (float)rx;
            mesh.texcoords[i * 2 + 1] *= (float)rz;
        }
        UpdateMeshBuffer(mesh, 1, mesh.texcoords, mesh.vertexCount * 2 * (int)sizeof(float), 0);
    }
    return register_model(LoadModelFromMesh(mesh));
}
int64_t she_rl_gen_sphere_model(double r, int64_t rings, int64_t slices) {
    return register_model(LoadModelFromMesh(GenMeshSphere((float)r, (int)rings, (int)slices)));
}
void she_rl_set_model_texture(int64_t model_h, int64_t tex_h) {
    if (model_h > 0 && model_h < SHE_RL_MAX_HANDLES && g_model_used[model_h] &&
        tex_h > 0 && tex_h < SHE_RL_MAX_HANDLES && g_texture_used[tex_h]) {
        SetMaterialTexture(&g_models[model_h].materials[0], MATERIAL_MAP_DIFFUSE, g_textures[tex_h]);
    }
}
void she_rl_set_model_shader(int64_t model_h, int64_t shader_h) {
    if (model_h > 0 && model_h < SHE_RL_MAX_HANDLES && g_model_used[model_h] &&
        shader_h > 0 && shader_h < SHE_RL_MAX_HANDLES && g_shader_used[shader_h]) {
        g_models[model_h].materials[0].shader = g_shaders[shader_h];
    }
}
void she_rl_draw_model_ex(int64_t model_h,
                          double px, double py, double pz,
                          double ax, double ay, double az, double angle,
                          double sx, double sy, double sz, int64_t tint_rgba) {
    if (model_h > 0 && model_h < SHE_RL_MAX_HANDLES && g_model_used[model_h]) {
        DrawModelEx(g_models[model_h],
                    (Vector3){(float)px, (float)py, (float)pz},
                    (Vector3){(float)ax, (float)ay, (float)az},
                    (float)angle,
                    (Vector3){(float)sx, (float)sy, (float)sz},
                    unpack_color(tint_rgba));
    }
}
void she_rl_unload_model(int64_t model_h) {
    if (model_h > 0 && model_h < SHE_RL_MAX_HANDLES && g_model_used[model_h]) {
        UnloadModel(g_models[model_h]);
        g_model_used[model_h] = false;
    }
}

// ============================================================================
// Extended Raylib 6.2 API — Full Coverage
// ============================================================================

static RenderTexture2D g_render_textures[SHE_RL_MAX_HANDLES];
static bool g_render_texture_used[SHE_RL_MAX_HANDLES];

static int64_t pack_color(Color c) {
    return (int64_t)c.r | ((int64_t)c.g << 8) | ((int64_t)c.b << 16) | ((int64_t)c.a << 24);
}

// --- Window & Monitor ---
bool she_rl_is_window_ready(void) { return IsWindowReady(); }
bool she_rl_is_window_fullscreen(void) { return IsWindowFullscreen(); }
bool she_rl_is_window_hidden(void) { return IsWindowHidden(); }
bool she_rl_is_window_minimized(void) { return IsWindowMinimized(); }
bool she_rl_is_window_maximized(void) { return IsWindowMaximized(); }
bool she_rl_is_window_state(int64_t flag) { return IsWindowState((unsigned int)flag); }
void she_rl_set_window_state(int64_t flags) { SetWindowState((unsigned int)flags); }
void she_rl_clear_window_state(int64_t flags) { ClearWindowState((unsigned int)flags); }
void she_rl_toggle_borderless_windowed(void) { ToggleBorderlessWindowed(); }
void she_rl_maximize_window(void) { MaximizeWindow(); }
void she_rl_minimize_window(void) { MinimizeWindow(); }
void she_rl_restore_window(void) { RestoreWindow(); }
void she_rl_set_window_monitor(int64_t monitor) { SetWindowMonitor((int)monitor); }
void she_rl_set_window_max_size(int64_t w, int64_t h) { SetWindowMaxSize((int)w, (int)h); }
void she_rl_set_window_opacity(double opacity) { SetWindowOpacity((float)opacity); }
void she_rl_set_window_focused(void) { SetWindowFocused(); }
int64_t she_rl_get_monitor_count(void) { return (int64_t)GetMonitorCount(); }
int64_t she_rl_get_current_monitor(void) { return (int64_t)GetCurrentMonitor(); }
int64_t she_rl_get_monitor_width(int64_t monitor) { return (int64_t)GetMonitorWidth((int)monitor); }
int64_t she_rl_get_monitor_height(int64_t monitor) { return (int64_t)GetMonitorHeight((int)monitor); }
int64_t she_rl_get_monitor_refresh_rate(int64_t monitor) { return (int64_t)GetMonitorRefreshRate((int)monitor); }
const char *she_rl_get_monitor_name(int64_t monitor) {
    const char *s = GetMonitorName((int)monitor);
    return s ? s : "";
}
void she_rl_set_clipboard_text(const char *text) { SetClipboardText(text ? text : ""); }
const char *she_rl_get_clipboard_text(void) {
    const char *s = GetClipboardText();
    return s ? s : "";
}
void she_rl_enable_event_waiting(void) { EnableEventWaiting(); }
void she_rl_disable_event_waiting(void) { DisableEventWaiting(); }
void she_rl_take_screenshot(const char *file_name) {
    if (file_name && file_name[0]) TakeScreenshot(file_name);
}
void she_rl_open_url(const char *url) {
    if (url && url[0]) OpenURL(url);
}

// --- Cursor & Touch ---
bool she_rl_is_cursor_on_screen(void) { return IsCursorOnScreen(); }
void she_rl_set_mouse_offset(int64_t ox, int64_t oy) { SetMouseOffset((int)ox, (int)oy); }
void she_rl_set_mouse_scale(double sx, double sy) { SetMouseScale((float)sx, (float)sy); }
void she_rl_set_mouse_cursor(int64_t cursor) { SetMouseCursor((int)cursor); }
int64_t she_rl_get_touch_x(void) { return (int64_t)GetTouchX(); }
int64_t she_rl_get_touch_y(void) { return (int64_t)GetTouchY(); }
int64_t she_rl_get_touch_point_count(void) { return (int64_t)GetTouchPointCount(); }

// --- RenderTextures & Blend Modes ---
int64_t she_rl_load_render_texture(int64_t w, int64_t h) {
    RenderTexture2D rt = LoadRenderTexture((int)w, (int)h);
    for (int i = 1; i < SHE_RL_MAX_HANDLES; ++i) {
        if (!g_render_texture_used[i]) {
            g_render_texture_used[i] = true;
            g_render_textures[i] = rt;
            return (int64_t)i;
        }
    }
    UnloadRenderTexture(rt);
    return 0;
}
void she_rl_unload_render_texture(int64_t handle) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_render_texture_used[handle]) {
        UnloadRenderTexture(g_render_textures[handle]);
        g_render_texture_used[handle] = false;
    }
}
void she_rl_begin_texture_mode(int64_t handle) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_render_texture_used[handle]) {
        BeginTextureMode(g_render_textures[handle]);
    }
}
void she_rl_end_texture_mode(void) { EndTextureMode(); }
void she_rl_draw_render_texture(int64_t handle, double x, double y, int64_t tint) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_render_texture_used[handle]) {
        Texture2D t = g_render_textures[handle].texture;
        Rectangle src = {0.0f, 0.0f, (float)t.width, -(float)t.height};
        DrawTextureRec(t, src, (Vector2){(float)x, (float)y}, unpack_color(tint));
    }
}
void she_rl_draw_render_texture_pro(int64_t handle, double sx, double sy, double sw, double sh,
                                    double dx, double dy, double dw, double dh,
                                    double ox, double oy, double rot, int64_t tint) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_render_texture_used[handle]) {
        Texture2D t = g_render_textures[handle].texture;
        DrawTexturePro(t,
                       (Rectangle){(float)sx, (float)sy, (float)sw, (float)sh},
                       (Rectangle){(float)dx, (float)dy, (float)dw, (float)dh},
                       (Vector2){(float)ox, (float)oy}, (float)rot, unpack_color(tint));
    }
}
void she_rl_begin_blend_mode(int64_t mode) { BeginBlendMode((int)mode); }
void she_rl_end_blend_mode(void) { EndBlendMode(); }

// --- Extended 2D Shapes ---
void she_rl_draw_line_bezier(double x1, double y1, double x2, double y2, double thick, int64_t rgba) {
    DrawLineBezier((Vector2){(float)x1, (float)y1}, (Vector2){(float)x2, (float)y2},
                   (float)thick, unpack_color(rgba));
}
void she_rl_draw_circle_sector(double cx, double cy, double r, double start_ang, double end_ang,
                               int64_t segs, int64_t rgba) {
    DrawCircleSector((Vector2){(float)cx, (float)cy}, (float)r, (float)start_ang, (float)end_ang,
                     (int)segs, unpack_color(rgba));
}
void she_rl_draw_circle_sector_lines(double cx, double cy, double r, double start_ang, double end_ang,
                                     int64_t segs, int64_t rgba) {
    DrawCircleSectorLines((Vector2){(float)cx, (float)cy}, (float)r, (float)start_ang, (float)end_ang,
                          (int)segs, unpack_color(rgba));
}
void she_rl_draw_circle_gradient(int64_t cx, int64_t cy, double r, int64_t inner_rgba, int64_t outer_rgba) {
    DrawCircleGradient((Vector2){(float)cx, (float)cy}, (float)r, unpack_color(inner_rgba), unpack_color(outer_rgba));
}
void she_rl_draw_ellipse_lines(int64_t cx, int64_t cy, double rx, double ry, int64_t rgba) {
    DrawEllipseLines((int)cx, (int)cy, (float)rx, (float)ry, unpack_color(rgba));
}
void she_rl_draw_ring_lines(double cx, double cy, double inner_r, double outer_r, double start_ang,
                            double end_ang, int64_t segs, int64_t rgba) {
    DrawRingLines((Vector2){(float)cx, (float)cy}, (float)inner_r, (float)outer_r,
                  (float)start_ang, (float)end_ang, (int)segs, unpack_color(rgba));
}
void she_rl_draw_rectangle_gradient_v(int64_t x, int64_t y, int64_t w, int64_t h,
                                      int64_t top_rgba, int64_t bot_rgba) {
    DrawRectangleGradientV((int)x, (int)y, (int)w, (int)h, unpack_color(top_rgba), unpack_color(bot_rgba));
}
void she_rl_draw_rectangle_gradient_h(int64_t x, int64_t y, int64_t w, int64_t h,
                                      int64_t left_rgba, int64_t right_rgba) {
    DrawRectangleGradientH((int)x, (int)y, (int)w, (int)h, unpack_color(left_rgba), unpack_color(right_rgba));
}
void she_rl_draw_rectangle_gradient_ex(double x, double y, double w, double h,
                                       int64_t tl, int64_t bl, int64_t br, int64_t tr) {
    DrawRectangleGradientEx((Rectangle){(float)x, (float)y, (float)w, (float)h},
                            unpack_color(tl), unpack_color(bl), unpack_color(br), unpack_color(tr));
}
void she_rl_draw_rectangle_rounded_lines_ex(double x, double y, double w, double h,
                                            double roundness, int64_t segs, double thick, int64_t rgba) {
    DrawRectangleRoundedLinesEx((Rectangle){(float)x, (float)y, (float)w, (float)h},
                                (float)roundness, (int)segs, (float)thick, unpack_color(rgba));
}
void she_rl_draw_poly_lines(double cx, double cy, int64_t sides, double r, double rot, int64_t rgba) {
    DrawPolyLines((Vector2){(float)cx, (float)cy}, (int)sides, (float)r, (float)rot, unpack_color(rgba));
}
void she_rl_draw_poly_lines_ex(double cx, double cy, int64_t sides, double r, double rot, double thick, int64_t rgba) {
    DrawPolyLinesEx((Vector2){(float)cx, (float)cy}, (int)sides, (float)r, (float)rot,
                    (float)thick, unpack_color(rgba));
}

// --- 2D & 3D Collisions ---
bool she_rl_check_collision_circle_rec(double cx, double cy, double r, double rx, double ry, double rw, double rh) {
    return CheckCollisionCircleRec((Vector2){(float)cx, (float)cy}, (float)r,
                                   (Rectangle){(float)rx, (float)ry, (float)rw, (float)rh});
}
bool she_rl_check_collision_point_triangle(double px, double py,
                                           double x1, double y1, double x2, double y2, double x3, double y3) {
    return CheckCollisionPointTriangle((Vector2){(float)px, (float)py},
                                       (Vector2){(float)x1, (float)y1},
                                       (Vector2){(float)x2, (float)y2},
                                       (Vector2){(float)x3, (float)y3});
}
bool she_rl_check_collision_spheres(double x1, double y1, double z1, double r1,
                                    double x2, double y2, double z2, double r2) {
    return CheckCollisionSpheres((Vector3){(float)x1, (float)y1, (float)z1}, (float)r1,
                                 (Vector3){(float)x2, (float)y2, (float)z2}, (float)r2);
}
bool she_rl_check_collision_boxes(double minx1, double miny1, double minz1,
                                  double maxx1, double maxy1, double maxz1,
                                  double minx2, double miny2, double minz2,
                                  double maxx2, double maxy2, double maxz2) {
    BoundingBox b1 = {{(float)minx1, (float)miny1, (float)minz1}, {(float)maxx1, (float)maxy1, (float)maxz1}};
    BoundingBox b2 = {{(float)minx2, (float)miny2, (float)minz2}, {(float)maxx2, (float)maxy2, (float)maxz2}};
    return CheckCollisionBoxes(b1, b2);
}
bool she_rl_check_collision_box_sphere(double minx, double miny, double minz,
                                       double maxx, double maxy, double maxz,
                                       double cx, double cy, double cz, double r) {
    BoundingBox b = {{(float)minx, (float)miny, (float)minz}, {(float)maxx, (float)maxy, (float)maxz}};
    return CheckCollisionBoxSphere(b, (Vector3){(float)cx, (float)cy, (float)cz}, (float)r);
}

// --- Extended 3D Primitives & Models ---
void she_rl_draw_point_3d(double x, double y, double z, int64_t rgba) {
    DrawPoint3D((Vector3){(float)x, (float)y, (float)z}, unpack_color(rgba));
}
void she_rl_draw_circle_3d(double cx, double cy, double cz, double r,
                           double ax, double ay, double az, double ang, int64_t rgba) {
    DrawCircle3D((Vector3){(float)cx, (float)cy, (float)cz}, (float)r,
                 (Vector3){(float)ax, (float)ay, (float)az}, (float)ang, unpack_color(rgba));
}
void she_rl_draw_triangle_3d(double x1, double y1, double z1,
                             double x2, double y2, double z2,
                             double x3, double y3, double z3, int64_t rgba) {
    DrawTriangle3D((Vector3){(float)x1, (float)y1, (float)z1},
                   (Vector3){(float)x2, (float)y2, (float)z2},
                   (Vector3){(float)x3, (float)y3, (float)z3}, unpack_color(rgba));
}
void she_rl_draw_sphere_ex(double x, double y, double z, double r, int64_t rings, int64_t slices, int64_t rgba) {
    DrawSphereEx((Vector3){(float)x, (float)y, (float)z}, (float)r, (int)rings, (int)slices, unpack_color(rgba));
}
void she_rl_draw_cylinder_ex(double x1, double y1, double z1, double x2, double y2, double z2,
                             double r1, double r2, int64_t sides, int64_t rgba) {
    DrawCylinderEx((Vector3){(float)x1, (float)y1, (float)z1},
                   (Vector3){(float)x2, (float)y2, (float)z2},
                   (float)r1, (float)r2, (int)sides, unpack_color(rgba));
}
void she_rl_draw_capsule(double x1, double y1, double z1, double x2, double y2, double z2,
                         double r, int64_t slices, int64_t rings, int64_t rgba) {
    DrawCapsule((Vector3){(float)x1, (float)y1, (float)z1},
                (Vector3){(float)x2, (float)y2, (float)z2},
                (float)r, (int)slices, (int)rings, unpack_color(rgba));
}
void she_rl_draw_capsule_wires(double x1, double y1, double z1, double x2, double y2, double z2,
                               double r, int64_t slices, int64_t rings, int64_t rgba) {
    DrawCapsuleWires((Vector3){(float)x1, (float)y1, (float)z1},
                     (Vector3){(float)x2, (float)y2, (float)z2},
                     (float)r, (int)slices, (int)rings, unpack_color(rgba));
}
void she_rl_draw_bounding_box(double minx, double miny, double minz,
                              double maxx, double maxy, double maxz, int64_t rgba) {
    BoundingBox b = {{(float)minx, (float)miny, (float)minz}, {(float)maxx, (float)maxy, (float)maxz}};
    DrawBoundingBox(b, unpack_color(rgba));
}
int64_t she_rl_load_model(const char *path) {
    if (!path || !path[0]) return 0;
    return register_model(LoadModel(path));
}
void she_rl_draw_model(int64_t model_h, double x, double y, double z, double scale, int64_t tint) {
    if (model_h > 0 && model_h < SHE_RL_MAX_HANDLES && g_model_used[model_h]) {
        DrawModel(g_models[model_h], (Vector3){(float)x, (float)y, (float)z}, (float)scale, unpack_color(tint));
    }
}
void she_rl_draw_model_wires(int64_t model_h, double x, double y, double z, double scale, int64_t tint) {
    if (model_h > 0 && model_h < SHE_RL_MAX_HANDLES && g_model_used[model_h]) {
        DrawModelWires(g_models[model_h], (Vector3){(float)x, (float)y, (float)z}, (float)scale, unpack_color(tint));
    }
}
int64_t she_rl_gen_cylinder_model(double r, double h, int64_t slices) {
    return register_model(LoadModelFromMesh(GenMeshCylinder((float)r, (float)h, (int)slices)));
}
int64_t she_rl_gen_torus_model(double r, double size, int64_t rad_seg, int64_t sides) {
    return register_model(LoadModelFromMesh(GenMeshTorus((float)r, (float)size, (int)rad_seg, (int)sides)));
}
int64_t she_rl_gen_cone_model(double r, double h, int64_t slices) {
    return register_model(LoadModelFromMesh(GenMeshCone((float)r, (float)h, (int)slices)));
}

// --- Extended Audio, Input, Textures & Shaders ---
double she_rl_get_master_volume(void) { return (double)GetMasterVolume(); }
void she_rl_pause_sound(int64_t h) {
    if (h > 0 && h < SHE_RL_MAX_HANDLES && g_sound_used[h]) PauseSound(g_sounds[h]);
}
void she_rl_resume_sound(int64_t h) {
    if (h > 0 && h < SHE_RL_MAX_HANDLES && g_sound_used[h]) ResumeSound(g_sounds[h]);
}
void she_rl_set_sound_pitch(int64_t h, double pitch) {
    if (h > 0 && h < SHE_RL_MAX_HANDLES && g_sound_used[h]) SetSoundPitch(g_sounds[h], (float)pitch);
}
void she_rl_set_sound_pan(int64_t h, double pan) {
    if (h > 0 && h < SHE_RL_MAX_HANDLES && g_sound_used[h]) SetSoundPan(g_sounds[h], (float)pan);
}
bool she_rl_is_music_playing(int64_t h) {
    if (h > 0 && h < SHE_RL_MAX_HANDLES && g_music_used[h]) return IsMusicStreamPlaying(g_musics[h]);
    return false;
}
void she_rl_set_music_pitch(int64_t h, double pitch) {
    if (h > 0 && h < SHE_RL_MAX_HANDLES && g_music_used[h]) SetMusicPitch(g_musics[h], (float)pitch);
}
void she_rl_set_music_pan(int64_t h, double pan) {
    if (h > 0 && h < SHE_RL_MAX_HANDLES && g_music_used[h]) SetMusicPan(g_musics[h], (float)pan);
}
double she_rl_get_music_time_length(int64_t h) {
    if (h > 0 && h < SHE_RL_MAX_HANDLES && g_music_used[h]) return (double)GetMusicTimeLength(g_musics[h]);
    return 0.0;
}
double she_rl_get_music_time_played(int64_t h) {
    if (h > 0 && h < SHE_RL_MAX_HANDLES && g_music_used[h]) return (double)GetMusicTimePlayed(g_musics[h]);
    return 0.0;
}
void she_rl_seek_music(int64_t h, double pos) {
    if (h > 0 && h < SHE_RL_MAX_HANDLES && g_music_used[h]) SeekMusicStream(g_musics[h], (float)pos);
}

const char *she_rl_get_gamepad_name(int64_t gp) {
    const char *s = GetGamepadName((int)gp);
    return s ? s : "";
}
int64_t she_rl_get_gamepad_button_pressed(void) { return (int64_t)GetGamepadButtonPressed(); }
int64_t she_rl_get_gamepad_axis_count(int64_t gp) { return (int64_t)GetGamepadAxisCount((int)gp); }
bool she_rl_is_gamepad_button_released(int64_t gp, int64_t btn) { return IsGamepadButtonReleased((int)gp, (int)btn); }
bool she_rl_is_gamepad_button_up(int64_t gp, int64_t btn) { return IsGamepadButtonUp((int)gp, (int)btn); }

void she_rl_set_texture_filter(int64_t h, int64_t filter) {
    if (h > 0 && h < SHE_RL_MAX_HANDLES && g_texture_used[h]) SetTextureFilter(g_textures[h], (int)filter);
}
void she_rl_set_texture_wrap(int64_t h, int64_t wrap) {
    if (h > 0 && h < SHE_RL_MAX_HANDLES && g_texture_used[h]) SetTextureWrap(g_textures[h], (int)wrap);
}
void she_rl_gen_texture_mipmaps(int64_t h) {
    if (h > 0 && h < SHE_RL_MAX_HANDLES && g_texture_used[h]) GenTextureMipmaps(&g_textures[h]);
}
int64_t she_rl_load_shader(const char *vs_path, const char *fs_path) {
    const char *vs = (vs_path && vs_path[0]) ? vs_path : NULL;
    const char *fs = (fs_path && fs_path[0]) ? fs_path : NULL;
    Shader s = LoadShader(vs, fs);
    for (int i = 1; i < SHE_RL_MAX_HANDLES; ++i) {
        if (!g_shader_used[i]) {
            g_shader_used[i] = true;
            g_shaders[i] = s;
            return (int64_t)i;
        }
    }
    UnloadShader(s);
    return 0;
}
void she_rl_set_shader_int(int64_t handle, const char *name, int64_t val) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_shader_used[handle] && name) {
        int loc = GetShaderLocation(g_shaders[handle], name);
        if (loc >= 0) {
            int v = (int)val;
            SetShaderValue(g_shaders[handle], loc, &v, SHADER_UNIFORM_INT);
        }
    }
}
void she_rl_set_shader_vec2(int64_t handle, const char *name, double x, double y) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_shader_used[handle] && name) {
        int loc = GetShaderLocation(g_shaders[handle], name);
        if (loc >= 0) {
            float v[2] = {(float)x, (float)y};
            SetShaderValue(g_shaders[handle], loc, v, SHADER_UNIFORM_VEC2);
        }
    }
}
void she_rl_set_shader_vec4(int64_t handle, const char *name, double x, double y, double z, double w) {
    if (handle > 0 && handle < SHE_RL_MAX_HANDLES && g_shader_used[handle] && name) {
        int loc = GetShaderLocation(g_shaders[handle], name);
        if (loc >= 0) {
            float v[4] = {(float)x, (float)y, (float)z, (float)w};
            SetShaderValue(g_shaders[handle], loc, v, SHADER_UNIFORM_VEC4);
        }
    }
}

// --- Color Helpers ---
int64_t she_rl_fade(int64_t rgba, double alpha) { return pack_color(Fade(unpack_color(rgba), (float)alpha)); }
int64_t she_rl_color_alpha(int64_t rgba, double alpha) { return pack_color(ColorAlpha(unpack_color(rgba), (float)alpha)); }
int64_t she_rl_color_tint(int64_t rgba, int64_t tint) { return pack_color(ColorTint(unpack_color(rgba), unpack_color(tint))); }
int64_t she_rl_color_brightness(int64_t rgba, double factor) { return pack_color(ColorBrightness(unpack_color(rgba), (float)factor)); }
int64_t she_rl_color_contrast(int64_t rgba, double contrast) { return pack_color(ColorContrast(unpack_color(rgba), (float)contrast)); }
int64_t she_rl_color_from_hsv(double h, double s, double v) { return pack_color(ColorFromHSV((float)h, (float)s, (float)v)); }
int64_t she_rl_color_lerp(int64_t c1, int64_t c2, double factor) { return pack_color(ColorLerp(unpack_color(c1), unpack_color(c2), (float)factor)); }

// --- Platform & 3D Projection Helpers ---
typedef struct {
    void *fn_ptr;
    void *env_ptr;
} SheRlClosure0;

static SheRlClosure0 *g_rl_main_loop_cb = NULL;
static void she_rl_main_loop_trampoline(void) {
    if (g_rl_main_loop_cb && g_rl_main_loop_cb->fn_ptr) {
        ((void (*)(void *))g_rl_main_loop_cb->fn_ptr)(g_rl_main_loop_cb->env_ptr);
    }
}
void she_rl_run_loop(void *closure_ptr) {
    g_rl_main_loop_cb = (SheRlClosure0 *)closure_ptr;
#ifdef __EMSCRIPTEN__
    emscripten_set_main_loop(she_rl_main_loop_trampoline, 0, 1);
#else
    while (!WindowShouldClose()) {
        she_rl_main_loop_trampoline();
    }
#endif
}

bool she_rl_is_web(void) {
#ifdef __EMSCRIPTEN__
    return true;
#else
    return false;
#endif
}
double she_rl_world_to_screen_x(double wx, double wy, double wz,
                                double px, double py, double pz,
                                double tx, double ty, double tz,
                                double ux, double uy, double uz,
                                double fovy, int64_t projection) {
    Camera3D cam = {0};
    cam.position = (Vector3){(float)px, (float)py, (float)pz};
    cam.target = (Vector3){(float)tx, (float)ty, (float)tz};
    cam.up = (Vector3){(float)ux, (float)uy, (float)uz};
    cam.fovy = (float)fovy;
    cam.projection = (int)projection;
    return (double)GetWorldToScreen((Vector3){(float)wx, (float)wy, (float)wz}, cam).x;
}
double she_rl_world_to_screen_y(double wx, double wy, double wz,
                                double px, double py, double pz,
                                double tx, double ty, double tz,
                                double ux, double uy, double uz,
                                double fovy, int64_t projection) {
    Camera3D cam = {0};
    cam.position = (Vector3){(float)px, (float)py, (float)pz};
    cam.target = (Vector3){(float)tx, (float)ty, (float)tz};
    cam.up = (Vector3){(float)ux, (float)uy, (float)uz};
    cam.fovy = (float)fovy;
    cam.projection = (int)projection;
    return (double)GetWorldToScreen((Vector3){(float)wx, (float)wy, (float)wz}, cam).y;
}
