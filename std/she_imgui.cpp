// std/she_imgui.cpp — Dear ImGui + Raylib backend and C ABI bridge for she
// Compile with:
//   -Istd/external/imgui-1.92.7 -I<raylib_include>
//   std/she_imgui.cpp std/external/imgui-1.92.7/imgui.cpp
//   std/external/imgui-1.92.7/imgui_draw.cpp std/external/imgui-1.92.7/imgui_tables.cpp
//   std/external/imgui-1.92.7/imgui_widgets.cpp std/external/imgui-1.92.7/imgui_demo.cpp
//   -lstdc++ (or -lc++ on macOS)

#include "imgui.h"
#include <raylib.h>
#include <rlgl.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

static Texture2D g_imgui_font_tex = { 0 };
static bool g_imgui_initialized = false;

static void she_imgui_reload_fonts(void) {
    ImGuiIO &io = ImGui::GetIO();
    unsigned char *pixels = nullptr;
    int width = 0, height = 0;
    io.Fonts->GetTexDataAsRGBA32(&pixels, &width, &height);
    if (g_imgui_font_tex.id != 0) {
        UnloadTexture(g_imgui_font_tex);
    }
    Image img = { 0 };
    img.data = pixels;
    img.width = width;
    img.height = height;
    img.mipmaps = 1;
    img.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
    g_imgui_font_tex = LoadTextureFromImage(img);
    io.Fonts->SetTexID((ImTextureID)(uintptr_t)g_imgui_font_tex.id);
}

static ImGuiKey raylib_key_to_imgui(int key) {
    switch (key) {
        case KEY_TAB: return ImGuiKey_Tab;
        case KEY_LEFT: return ImGuiKey_LeftArrow;
        case KEY_RIGHT: return ImGuiKey_RightArrow;
        case KEY_UP: return ImGuiKey_UpArrow;
        case KEY_DOWN: return ImGuiKey_DownArrow;
        case KEY_PAGE_UP: return ImGuiKey_PageUp;
        case KEY_PAGE_DOWN: return ImGuiKey_PageDown;
        case KEY_HOME: return ImGuiKey_Home;
        case KEY_END: return ImGuiKey_End;
        case KEY_INSERT: return ImGuiKey_Insert;
        case KEY_DELETE: return ImGuiKey_Delete;
        case KEY_BACKSPACE: return ImGuiKey_Backspace;
        case KEY_SPACE: return ImGuiKey_Space;
        case KEY_ENTER: return ImGuiKey_Enter;
        case KEY_ESCAPE: return ImGuiKey_Escape;
        case KEY_LEFT_CONTROL: return ImGuiKey_LeftCtrl;
        case KEY_LEFT_SHIFT: return ImGuiKey_LeftShift;
        case KEY_LEFT_ALT: return ImGuiKey_LeftAlt;
        case KEY_LEFT_SUPER: return ImGuiKey_LeftSuper;
        case KEY_RIGHT_CONTROL: return ImGuiKey_RightCtrl;
        case KEY_RIGHT_SHIFT: return ImGuiKey_RightShift;
        case KEY_RIGHT_ALT: return ImGuiKey_RightAlt;
        case KEY_RIGHT_SUPER: return ImGuiKey_RightSuper;
        case KEY_A: return ImGuiKey_A;
        case KEY_C: return ImGuiKey_C;
        case KEY_V: return ImGuiKey_V;
        case KEY_X: return ImGuiKey_X;
        case KEY_Y: return ImGuiKey_Y;
        case KEY_Z: return ImGuiKey_Z;
        default: return ImGuiKey_None;
    }
}

static void she_imgui_render_draw_data(ImDrawData *draw_data) {
    if (!draw_data || draw_data->CmdListsCount == 0) return;

    rlDrawRenderBatchActive();
    rlDisableBackfaceCulling();

    ImVec2 clip_off = draw_data->DisplayPos;
    ImVec2 clip_scale = draw_data->FramebufferScale;
    int fb_w = (int)(draw_data->DisplaySize.x * clip_scale.x);
    int fb_h = (int)(draw_data->DisplaySize.y * clip_scale.y);
    if (fb_w <= 0 || fb_h <= 0) return;

    for (int n = 0; n < draw_data->CmdListsCount; n++) {
        const ImDrawList *cmd_list = draw_data->CmdLists[n];
        const ImDrawVert *vtx_buf = cmd_list->VtxBuffer.Data;
        const ImDrawIdx *idx_buf = cmd_list->IdxBuffer.Data;

        for (int cmd_i = 0; cmd_i < cmd_list->CmdBuffer.Size; cmd_i++) {
            const ImDrawCmd *pcmd = &cmd_list->CmdBuffer[cmd_i];
            if (pcmd->UserCallback) {
                pcmd->UserCallback(cmd_list, pcmd);
                continue;
            }

            ImVec2 clip_min((pcmd->ClipRect.x - clip_off.x) * clip_scale.x,
                            (pcmd->ClipRect.y - clip_off.y) * clip_scale.y);
            ImVec2 clip_max((pcmd->ClipRect.z - clip_off.x) * clip_scale.x,
                            (pcmd->ClipRect.w - clip_off.y) * clip_scale.y);
            if (clip_max.x <= clip_min.x || clip_max.y <= clip_min.y) continue;

            BeginScissorMode(
                (int)(clip_min.x / clip_scale.x),
                (int)(clip_min.y / clip_scale.y),
                (int)((clip_max.x - clip_min.x) / clip_scale.x),
                (int)((clip_max.y - clip_min.y) / clip_scale.y)
            );

            unsigned int tex_id = (unsigned int)(uintptr_t)pcmd->GetTexID();
            rlSetTexture(tex_id);
            rlBegin(RL_TRIANGLES);
            for (unsigned int i = 0; i < pcmd->ElemCount; i += 3) {
                if (rlCheckRenderBatchLimit(3)) {
                    rlEnd();
                    rlSetTexture(tex_id);
                    rlBegin(RL_TRIANGLES);
                }
                for (int k = 0; k < 3; k++) {
                    const ImDrawVert &v = vtx_buf[idx_buf[pcmd->IdxOffset + i + k] + pcmd->VtxOffset];
                    unsigned char r = (v.col >> 0) & 0xFF;
                    unsigned char g = (v.col >> 8) & 0xFF;
                    unsigned char b = (v.col >> 16) & 0xFF;
                    unsigned char a = (v.col >> 24) & 0xFF;
                    rlColor4ub(r, g, b, a);
                    rlTexCoord2f(v.uv.x, v.uv.y);
                    rlVertex2f(v.pos.x, v.pos.y);
                }
            }
            rlEnd();
            rlSetTexture(0);
            EndScissorMode();
        }
    }
    rlEnableBackfaceCulling();
}

static const char *cstr_of(const char *s) {
    return s ? s : "";
}

static char g_input_buf[4096];

extern "C" {

void she_imgui_setup(bool dark_theme) {
    if (g_imgui_initialized) return;
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    if (dark_theme) {
        ImGui::StyleColorsDark();
    } else {
        ImGui::StyleColorsLight();
    }
    she_imgui_reload_fonts();
    g_imgui_initialized = true;
}

void she_imgui_shutdown(void) {
    if (!g_imgui_initialized) return;
    if (g_imgui_font_tex.id != 0) {
        UnloadTexture(g_imgui_font_tex);
        g_imgui_font_tex.id = 0;
    }
    ImGui::DestroyContext();
    g_imgui_initialized = false;
}

void she_imgui_begin_frame(void) {
    if (!g_imgui_initialized) return;
    ImGuiIO &io = ImGui::GetIO();
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();
    int rw = GetRenderWidth();
    int rh = GetRenderHeight();
    io.DisplaySize = ImVec2((float)sw, (float)sh);
    io.DisplayFramebufferScale = ImVec2(
        sw > 0 ? (float)rw / (float)sw : 1.0f,
        sh > 0 ? (float)rh / (float)sh : 1.0f
    );
    float dt = GetFrameTime();
    io.DeltaTime = dt > 0.0f ? dt : (1.0f / 60.0f);

    Vector2 mp = GetMousePosition();
    io.AddMousePosEvent(mp.x, mp.y);
    io.AddMouseButtonEvent(0, IsMouseButtonDown(MOUSE_BUTTON_LEFT));
    io.AddMouseButtonEvent(1, IsMouseButtonDown(MOUSE_BUTTON_RIGHT));
    io.AddMouseButtonEvent(2, IsMouseButtonDown(MOUSE_BUTTON_MIDDLE));
    Vector2 wheel = GetMouseWheelMoveV();
    if (wheel.x != 0.0f || wheel.y != 0.0f) {
        io.AddMouseWheelEvent(wheel.x, wheel.y);
    }

    io.AddKeyEvent(ImGuiMod_Ctrl, IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL));
    io.AddKeyEvent(ImGuiMod_Shift, IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT));
    io.AddKeyEvent(ImGuiMod_Alt, IsKeyDown(KEY_LEFT_ALT) || IsKeyDown(KEY_RIGHT_ALT));
    io.AddKeyEvent(ImGuiMod_Super, IsKeyDown(KEY_LEFT_SUPER) || IsKeyDown(KEY_RIGHT_SUPER));

    static const int tracked_keys[] = {
        KEY_TAB, KEY_LEFT, KEY_RIGHT, KEY_UP, KEY_DOWN, KEY_PAGE_UP, KEY_PAGE_DOWN,
        KEY_HOME, KEY_END, KEY_INSERT, KEY_DELETE, KEY_BACKSPACE, KEY_SPACE,
        KEY_ENTER, KEY_ESCAPE, KEY_A, KEY_C, KEY_V, KEY_X, KEY_Y, KEY_Z
    };
    for (size_t i = 0; i < sizeof(tracked_keys) / sizeof(tracked_keys[0]); ++i) {
        int k = tracked_keys[i];
        ImGuiKey ik = raylib_key_to_imgui(k);
        if (ik != ImGuiKey_None) {
            io.AddKeyEvent(ik, IsKeyDown(k));
        }
    }

    int ch = GetCharPressed();
    while (ch > 0) {
        io.AddInputCharacter((unsigned int)ch);
        ch = GetCharPressed();
    }

    ImGui::NewFrame();
}

void she_imgui_end_frame(void) {
    if (!g_imgui_initialized) return;
    ImGui::Render();
    she_imgui_render_draw_data(ImGui::GetDrawData());
}

void she_imgui_set_dark_theme(void) { ImGui::StyleColorsDark(); }
void she_imgui_set_light_theme(void) { ImGui::StyleColorsLight(); }
void she_imgui_set_classic_theme(void) { ImGui::StyleColorsClassic(); }

bool she_imgui_want_capture_mouse(void) {
    return g_imgui_initialized && ImGui::GetIO().WantCaptureMouse;
}
bool she_imgui_want_capture_keyboard(void) {
    return g_imgui_initialized && ImGui::GetIO().WantCaptureKeyboard;
}

void she_imgui_set_next_window_pos(double x, double y, bool first_use_only) {
    ImGui::SetNextWindowPos(ImVec2((float)x, (float)y),
        first_use_only ? ImGuiCond_FirstUseEver : ImGuiCond_Always);
}

void she_imgui_set_next_window_size(double w, double h, bool first_use_only) {
    ImGui::SetNextWindowSize(ImVec2((float)w, (float)h),
        first_use_only ? ImGuiCond_FirstUseEver : ImGuiCond_Always);
}

bool she_imgui_begin(const char *title) {
    return ImGui::Begin(cstr_of(title));
}

void she_imgui_end(void) {
    ImGui::End();
}

void she_imgui_text(const char *text) {
    ImGui::TextUnformatted(cstr_of(text));
}

void she_imgui_text_colored(double r, double g, double b, double a, const char *text) {
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4((float)r, (float)g, (float)b, (float)a));
    ImGui::TextUnformatted(cstr_of(text));
    ImGui::PopStyleColor();
}

bool she_imgui_button(const char *label, double w, double h) {
    return ImGui::Button(cstr_of(label), ImVec2((float)w, (float)h));
}

bool she_imgui_checkbox(const char *label, bool value) {
    bool v = value;
    ImGui::Checkbox(cstr_of(label), &v);
    return v;
}

double she_imgui_slider_float(const char *label, double value, double min_v, double max_v) {
    float v = (float)value;
    ImGui::SliderFloat(cstr_of(label), &v, (float)min_v, (float)max_v);
    return (double)v;
}

int64_t she_imgui_slider_int(const char *label, int64_t value, int64_t min_v, int64_t max_v) {
    int v = (int)value;
    ImGui::SliderInt(cstr_of(label), &v, (int)min_v, (int)max_v);
    return (int64_t)v;
}

const char *she_imgui_input_text(const char *label, const char *value, int64_t max_len) {
    size_t cap = (max_len > 16 ? (size_t)max_len : 256) + 1;
    if (cap > sizeof(g_input_buf)) cap = sizeof(g_input_buf);
    const char *src = cstr_of(value);
    size_t slen = strlen(src);
    if (slen >= cap) slen = cap - 1;
    memcpy(g_input_buf, src, slen);
    g_input_buf[slen] = '\0';
    ImGui::InputText(cstr_of(label), g_input_buf, cap);
    return g_input_buf;
}

void she_imgui_same_line(void) { ImGui::SameLine(); }
void she_imgui_separator(void) { ImGui::Separator(); }
void she_imgui_spacing(void) { ImGui::Spacing(); }

bool she_imgui_collapsing_header(const char *label) {
    return ImGui::CollapsingHeader(cstr_of(label));
}

bool she_imgui_tree_node(const char *label) {
    return ImGui::TreeNode(cstr_of(label));
}

void she_imgui_tree_pop(void) { ImGui::TreePop(); }

void she_imgui_progress_bar(double fraction, double w, double h, const char *overlay) {
    const char *ov = (overlay && overlay[0] != '\0') ? overlay : nullptr;
    ImGui::ProgressBar((float)fraction, ImVec2((float)w, (float)h), ov);
}

bool she_imgui_begin_menu_bar(void) { return ImGui::BeginMenuBar(); }
void she_imgui_end_menu_bar(void) { ImGui::EndMenuBar(); }
bool she_imgui_begin_main_menu_bar(void) { return ImGui::BeginMainMenuBar(); }
void she_imgui_end_main_menu_bar(void) { ImGui::EndMainMenuBar(); }
bool she_imgui_begin_menu(const char *label) { return ImGui::BeginMenu(cstr_of(label)); }
void she_imgui_end_menu(void) { ImGui::EndMenu(); }
bool she_imgui_menu_item(const char *label, const char *shortcut) {
    const char *sc = (shortcut && shortcut[0] != '\0') ? shortcut : nullptr;
    return ImGui::MenuItem(cstr_of(label), sc);
}

void she_imgui_show_demo_window(void) {
    ImGui::ShowDemoWindow(nullptr);
}

void she_imgui_show_metrics_window(void) {
    ImGui::ShowMetricsWindow(nullptr);
}

void she_imgui_show_about_window(void) {
    ImGui::ShowAboutWindow(nullptr);
}

void she_imgui_show_style_editor(void) {
    ImGui::ShowStyleEditor(nullptr);
}

// --- IO & Metrics ---
double she_imgui_framerate(void) { return g_imgui_initialized ? (double)ImGui::GetIO().Framerate : 0.0; }
double she_imgui_delta_time(void) { return g_imgui_initialized ? (double)ImGui::GetIO().DeltaTime : 0.0; }
void she_imgui_set_font_global_scale(double scale) {
    if (g_imgui_initialized) ImGui::GetIO().FontGlobalScale = (float)scale;
}

// --- Windows & Child Windows ---
bool she_imgui_begin_flags(const char *title, int64_t flags) {
    return ImGui::Begin(cstr_of(title), nullptr, (ImGuiWindowFlags)flags);
}
bool she_imgui_begin_child(const char *id, double w, double h, int64_t child_flags, int64_t window_flags) {
    return ImGui::BeginChild(cstr_of(id), ImVec2((float)w, (float)h), (ImGuiChildFlags)child_flags, (ImGuiWindowFlags)window_flags);
}
void she_imgui_end_child(void) { ImGui::EndChild(); }
void she_imgui_set_next_window_bg_alpha(double alpha) { ImGui::SetNextWindowBgAlpha((float)alpha); }
void she_imgui_set_next_window_collapsed(bool collapsed, bool first_use_only) {
    ImGui::SetNextWindowCollapsed(collapsed, first_use_only ? ImGuiCond_FirstUseEver : ImGuiCond_Always);
}
void she_imgui_set_next_window_focus(void) { ImGui::SetNextWindowFocus(); }
bool she_imgui_is_window_appearing(void) { return ImGui::IsWindowAppearing(); }
bool she_imgui_is_window_collapsed(void) { return ImGui::IsWindowCollapsed(); }
bool she_imgui_is_window_focused(int64_t flags) { return ImGui::IsWindowFocused((ImGuiFocusedFlags)flags); }
bool she_imgui_is_window_hovered(int64_t flags) { return ImGui::IsWindowHovered((ImGuiHoveredFlags)flags); }
double she_imgui_window_pos_x(void) { return (double)ImGui::GetWindowPos().x; }
double she_imgui_window_pos_y(void) { return (double)ImGui::GetWindowPos().y; }
double she_imgui_window_width(void) { return (double)ImGui::GetWindowWidth(); }
double she_imgui_window_height(void) { return (double)ImGui::GetWindowHeight(); }
double she_imgui_content_region_avail_x(void) { return (double)ImGui::GetContentRegionAvail().x; }
double she_imgui_content_region_avail_y(void) { return (double)ImGui::GetContentRegionAvail().y; }

// --- Cursor, Layout & Grouping ---
void she_imgui_same_line_ex(double offset_x, double spacing) { ImGui::SameLine((float)offset_x, (float)spacing); }
void she_imgui_new_line(void) { ImGui::NewLine(); }
void she_imgui_separator_text(const char *label) { ImGui::SeparatorText(cstr_of(label)); }
void she_imgui_dummy(double w, double h) { ImGui::Dummy(ImVec2((float)w, (float)h)); }
void she_imgui_indent(double w) { ImGui::Indent((float)w); }
void she_imgui_unindent(double w) { ImGui::Unindent((float)w); }
void she_imgui_begin_group(void) { ImGui::BeginGroup(); }
void she_imgui_end_group(void) { ImGui::EndGroup(); }
double she_imgui_cursor_pos_x(void) { return (double)ImGui::GetCursorPosX(); }
double she_imgui_cursor_pos_y(void) { return (double)ImGui::GetCursorPosY(); }
void she_imgui_set_cursor_pos(double x, double y) { ImGui::SetCursorPos(ImVec2((float)x, (float)y)); }
void she_imgui_align_text_to_frame_padding(void) { ImGui::AlignTextToFramePadding(); }

// --- ID Stack & Style ---
void she_imgui_push_id_str(const char *id) { ImGui::PushID(cstr_of(id)); }
void she_imgui_push_id_int(int64_t id) { ImGui::PushID((int)id); }
void she_imgui_pop_id(void) { ImGui::PopID(); }
void she_imgui_push_item_width(double w) { ImGui::PushItemWidth((float)w); }
void she_imgui_pop_item_width(void) { ImGui::PopItemWidth(); }
void she_imgui_set_next_item_width(double w) { ImGui::SetNextItemWidth((float)w); }
void she_imgui_push_text_wrap_pos(double x) { ImGui::PushTextWrapPos((float)x); }
void she_imgui_pop_text_wrap_pos(void) { ImGui::PopTextWrapPos(); }
void she_imgui_push_style_color(int64_t idx, double r, double g, double b, double a) {
    ImGui::PushStyleColor((ImGuiCol)idx, ImVec4((float)r, (float)g, (float)b, (float)a));
}
void she_imgui_pop_style_color(int64_t count) { ImGui::PopStyleColor((int)count); }
void she_imgui_push_style_var_float(int64_t idx, double val) { ImGui::PushStyleVar((ImGuiStyleVar)idx, (float)val); }
void she_imgui_push_style_var_vec2(int64_t idx, double x, double y) { ImGui::PushStyleVar((ImGuiStyleVar)idx, ImVec2((float)x, (float)y)); }
void she_imgui_pop_style_var(int64_t count) { ImGui::PopStyleVar((int)count); }
void she_imgui_begin_disabled(bool disabled) { ImGui::BeginDisabled(disabled); }
void she_imgui_end_disabled(void) { ImGui::EndDisabled(); }

// --- Text & Display ---
void she_imgui_text_disabled(const char *text) { ImGui::TextDisabled("%s", cstr_of(text)); }
void she_imgui_text_wrapped(const char *text) { ImGui::TextWrapped("%s", cstr_of(text)); }
void she_imgui_label_text(const char *label, const char *text) { ImGui::LabelText(cstr_of(label), "%s", cstr_of(text)); }
void she_imgui_bullet(void) { ImGui::Bullet(); }
void she_imgui_bullet_text(const char *text) { ImGui::BulletText("%s", cstr_of(text)); }

// --- Buttons, Radios & Selectables ---
bool she_imgui_small_button(const char *label) { return ImGui::SmallButton(cstr_of(label)); }
bool she_imgui_invisible_button(const char *id, double w, double h) {
    return ImGui::InvisibleButton(cstr_of(id), ImVec2((float)w, (float)h));
}
bool she_imgui_arrow_button(const char *id, int64_t dir) {
    return ImGui::ArrowButton(cstr_of(id), (ImGuiDir)dir);
}
bool she_imgui_radio_button(const char *label, bool active) { return ImGui::RadioButton(cstr_of(label), active); }
bool she_imgui_selectable(const char *label, bool selected, int64_t flags, double w, double h) {
    return ImGui::Selectable(cstr_of(label), selected, (ImGuiSelectableFlags)flags, ImVec2((float)w, (float)h));
}

// --- Sliders & Drags ---
double she_imgui_slider_angle(const char *label, double rad, double deg_min, double deg_max) {
    float v = (float)rad;
    ImGui::SliderAngle(cstr_of(label), &v, (float)deg_min, (float)deg_max);
    return (double)v;
}
double she_imgui_vslider_float(const char *label, double w, double h, double val, double min_v, double max_v) {
    float v = (float)val;
    ImGui::VSliderFloat(cstr_of(label), ImVec2((float)w, (float)h), &v, (float)min_v, (float)max_v);
    return (double)v;
}
double she_imgui_drag_float(const char *label, double val, double speed, double min_v, double max_v) {
    float v = (float)val;
    ImGui::DragFloat(cstr_of(label), &v, (float)speed, (float)min_v, (float)max_v);
    return (double)v;
}
int64_t she_imgui_drag_int(const char *label, int64_t val, double speed, int64_t min_v, int64_t max_v) {
    int v = (int)val;
    ImGui::DragInt(cstr_of(label), &v, (float)speed, (int)min_v, (int)max_v);
    return (int64_t)v;
}

// --- Inputs ---
const char *she_imgui_input_text_with_hint(const char *label, const char *hint, const char *value, int64_t max_len, int64_t flags) {
    size_t cap = (max_len > 16 ? (size_t)max_len : 256) + 1;
    if (cap > sizeof(g_input_buf)) cap = sizeof(g_input_buf);
    const char *src = cstr_of(value);
    size_t slen = strlen(src);
    if (slen >= cap) slen = cap - 1;
    memcpy(g_input_buf, src, slen);
    g_input_buf[slen] = '\0';
    ImGui::InputTextWithHint(cstr_of(label), cstr_of(hint), g_input_buf, cap, (ImGuiInputTextFlags)flags);
    return g_input_buf;
}
const char *she_imgui_input_text_multiline(const char *label, const char *value, int64_t max_len, double w, double h, int64_t flags) {
    size_t cap = (max_len > 16 ? (size_t)max_len : 1024) + 1;
    if (cap > sizeof(g_input_buf)) cap = sizeof(g_input_buf);
    const char *src = cstr_of(value);
    size_t slen = strlen(src);
    if (slen >= cap) slen = cap - 1;
    memcpy(g_input_buf, src, slen);
    g_input_buf[slen] = '\0';
    ImGui::InputTextMultiline(cstr_of(label), g_input_buf, cap, ImVec2((float)w, (float)h), (ImGuiInputTextFlags)flags);
    return g_input_buf;
}
int64_t she_imgui_input_int(const char *label, int64_t val, int64_t step, int64_t step_fast) {
    int v = (int)val;
    ImGui::InputInt(cstr_of(label), &v, (int)step, (int)step_fast);
    return (int64_t)v;
}
double she_imgui_input_double(const char *label, double val, double step, double step_fast) {
    double v = val;
    ImGui::InputDouble(cstr_of(label), &v, step, step_fast);
    return v;
}

// --- Color Editors & Pickers (packed 0xRRGGBBAA matching Rl::rgba) ---
static void unpack_rgba_f(int64_t rgba, float out[4]) {
    out[0] = (float)((rgba >> 24) & 0xFF) / 255.0f;
    out[1] = (float)((rgba >> 16) & 0xFF) / 255.0f;
    out[2] = (float)((rgba >> 8) & 0xFF) / 255.0f;
    out[3] = (float)(rgba & 0xFF) / 255.0f;
}
static int64_t pack_rgba_f(const float c[4]) {
    int64_t r = (int64_t)(fminf(fmaxf(c[0], 0.0f), 1.0f) * 255.0f + 0.5f);
    int64_t g = (int64_t)(fminf(fmaxf(c[1], 0.0f), 1.0f) * 255.0f + 0.5f);
    int64_t b = (int64_t)(fminf(fmaxf(c[2], 0.0f), 1.0f) * 255.0f + 0.5f);
    int64_t a = (int64_t)(fminf(fmaxf(c[3], 0.0f), 1.0f) * 255.0f + 0.5f);
    return (r << 24) | (g << 16) | (b << 8) | a;
}
int64_t she_imgui_color_edit3(const char *label, int64_t rgba) {
    float c[4]; unpack_rgba_f(rgba, c);
    ImGui::ColorEdit3(cstr_of(label), c);
    return pack_rgba_f(c);
}
int64_t she_imgui_color_edit4(const char *label, int64_t rgba) {
    float c[4]; unpack_rgba_f(rgba, c);
    ImGui::ColorEdit4(cstr_of(label), c);
    return pack_rgba_f(c);
}
int64_t she_imgui_color_picker3(const char *label, int64_t rgba) {
    float c[4]; unpack_rgba_f(rgba, c);
    ImGui::ColorPicker3(cstr_of(label), c);
    return pack_rgba_f(c);
}
int64_t she_imgui_color_picker4(const char *label, int64_t rgba) {
    float c[4]; unpack_rgba_f(rgba, c);
    ImGui::ColorPicker4(cstr_of(label), c);
    return pack_rgba_f(c);
}
bool she_imgui_color_button(const char *desc_id, int64_t rgba, double w, double h) {
    float c[4]; unpack_rgba_f(rgba, c);
    return ImGui::ColorButton(cstr_of(desc_id), ImVec4(c[0], c[1], c[2], c[3]), 0, ImVec2((float)w, (float)h));
}

// --- Combos & ListBoxes ---
bool she_imgui_begin_combo(const char *label, const char *preview, int64_t flags) {
    return ImGui::BeginCombo(cstr_of(label), cstr_of(preview), (ImGuiComboFlags)flags);
}
void she_imgui_end_combo(void) { ImGui::EndCombo(); }
bool she_imgui_begin_list_box(const char *label, double w, double h) {
    return ImGui::BeginListBox(cstr_of(label), ImVec2((float)w, (float)h));
}
void she_imgui_end_list_box(void) { ImGui::EndListBox(); }

// --- Trees ---
bool she_imgui_tree_node_ex(const char *label, int64_t flags) {
    return ImGui::TreeNodeEx(cstr_of(label), (ImGuiTreeNodeFlags)flags);
}
void she_imgui_tree_push(const char *str_id) { ImGui::TreePush(cstr_of(str_id)); }
void she_imgui_set_next_item_open(bool is_open, bool first_use_only) {
    ImGui::SetNextItemOpen(is_open, first_use_only ? ImGuiCond_FirstUseEver : ImGuiCond_Always);
}

// --- Tooltips, Popups & Modals ---
bool she_imgui_begin_tooltip(void) { return ImGui::BeginTooltip(); }
void she_imgui_end_tooltip(void) { ImGui::EndTooltip(); }
void she_imgui_set_tooltip(const char *text) { ImGui::SetTooltip("%s", cstr_of(text)); }
bool she_imgui_begin_item_tooltip(void) { return ImGui::BeginItemTooltip(); }
void she_imgui_open_popup(const char *str_id) { ImGui::OpenPopup(cstr_of(str_id)); }
bool she_imgui_begin_popup(const char *str_id, int64_t flags) {
    return ImGui::BeginPopup(cstr_of(str_id), (ImGuiWindowFlags)flags);
}
bool she_imgui_begin_popup_modal(const char *name, int64_t flags) {
    return ImGui::BeginPopupModal(cstr_of(name), nullptr, (ImGuiWindowFlags)flags);
}
bool she_imgui_begin_popup_context_item(const char *str_id) {
    const char *id = (str_id && str_id[0] != '\0') ? str_id : nullptr;
    return ImGui::BeginPopupContextItem(id);
}
bool she_imgui_begin_popup_context_window(const char *str_id) {
    const char *id = (str_id && str_id[0] != '\0') ? str_id : nullptr;
    return ImGui::BeginPopupContextWindow(id);
}
void she_imgui_end_popup(void) { ImGui::EndPopup(); }
void she_imgui_close_current_popup(void) { ImGui::CloseCurrentPopup(); }
bool she_imgui_is_popup_open(const char *str_id) { return ImGui::IsPopupOpen(cstr_of(str_id)); }

// --- Tables ---
bool she_imgui_begin_table(const char *str_id, int64_t columns, int64_t flags, double outer_w, double outer_h) {
    return ImGui::BeginTable(cstr_of(str_id), (int)columns, (ImGuiTableFlags)flags, ImVec2((float)outer_w, (float)outer_h));
}
void she_imgui_end_table(void) { ImGui::EndTable(); }
void she_imgui_table_next_row(int64_t row_flags, double min_row_height) {
    ImGui::TableNextRow((ImGuiTableRowFlags)row_flags, (float)min_row_height);
}
bool she_imgui_table_next_column(void) { return ImGui::TableNextColumn(); }
bool she_imgui_table_set_column_index(int64_t column_n) { return ImGui::TableSetColumnIndex((int)column_n); }
void she_imgui_table_setup_column(const char *label, int64_t flags, double init_width) {
    ImGui::TableSetupColumn(cstr_of(label), (ImGuiTableColumnFlags)flags, (float)init_width);
}
void she_imgui_table_headers_row(void) { ImGui::TableHeadersRow(); }
void she_imgui_table_header(const char *label) { ImGui::TableHeader(cstr_of(label)); }

// --- Tabs ---
bool she_imgui_begin_tab_bar(const char *str_id, int64_t flags) {
    return ImGui::BeginTabBar(cstr_of(str_id), (ImGuiTabBarFlags)flags);
}
void she_imgui_end_tab_bar(void) { ImGui::EndTabBar(); }
bool she_imgui_begin_tab_item(const char *label, int64_t flags) {
    return ImGui::BeginTabItem(cstr_of(label), nullptr, (ImGuiTabItemFlags)flags);
}
void she_imgui_end_tab_item(void) { ImGui::EndTabItem(); }
bool she_imgui_tab_item_button(const char *label, int64_t flags) {
    return ImGui::TabItemButton(cstr_of(label), (ImGuiTabItemFlags)flags);
}
void she_imgui_set_tab_item_closed(const char *tab_label) { ImGui::SetTabItemClosed(cstr_of(tab_label)); }

// --- Item / Widget Queries ---
bool she_imgui_is_item_hovered(int64_t flags) { return ImGui::IsItemHovered((ImGuiHoveredFlags)flags); }
bool she_imgui_is_item_active(void) { return ImGui::IsItemActive(); }
bool she_imgui_is_item_focused(void) { return ImGui::IsItemFocused(); }
bool she_imgui_is_item_clicked(int64_t mouse_btn) { return ImGui::IsItemClicked((ImGuiMouseButton)mouse_btn); }
bool she_imgui_is_item_edited(void) { return ImGui::IsItemEdited(); }
bool she_imgui_is_item_activated(void) { return ImGui::IsItemActivated(); }
bool she_imgui_is_item_deactivated(void) { return ImGui::IsItemDeactivated(); }
bool she_imgui_is_item_deactivated_after_edit(void) { return ImGui::IsItemDeactivatedAfterEdit(); }
bool she_imgui_is_any_item_hovered(void) { return ImGui::IsAnyItemHovered(); }
bool she_imgui_is_any_item_active(void) { return ImGui::IsAnyItemActive(); }
void she_imgui_set_item_default_focus(void) { ImGui::SetItemDefaultFocus(); }
void she_imgui_set_keyboard_focus_here(int64_t offset) { ImGui::SetKeyboardFocusHere((int)offset); }

// --- Clipboard ---
const char *she_imgui_get_clipboard_text(void) {
    const char *s = ImGui::GetClipboardText();
    return s ? s : "";
}
void she_imgui_set_clipboard_text(const char *text) { ImGui::SetClipboardText(cstr_of(text)); }

} // extern "C"
