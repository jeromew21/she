# `std/imgui.she`

std/imgui.she - Dear ImGui immediate-mode GUI bindings for Raylib

Link with `std/she_imgui.cpp` and the Dear ImGui C++ sources in
`std/external/imgui-1.92.7/` (see `examples/imgui_demo/build.she`).

```she
import "std/raylib.she";
import "std/imgui.she";

Rl::init_window(1024, 640, "ImGui + Raylib");
ImGui::setup(true);
while !Rl::window_should_close() {
    Rl::begin_drawing();
    Rl::clear_background(Rl::color(18, 22, 30, 255));
    ImGui::begin_frame();
    if ImGui::begin("Inspector") {
        ImGui::text("Hello from she + Dear ImGui!");
    }
    ImGui::end();
    ImGui::end_frame();
    Rl::end_drawing();
}
ImGui::shutdown();
Rl::close_window();
```

```she
import "std/imgui.she";
```

## Types

### `ImGui` (Struct)

Namespace for Dear ImGui immediate-mode GUI functions.

```she
ImGui :: struct {}
```

_Defined at [`std/imgui.she:208`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L208)_

## Functions

### `ImGui::setup`

Initializes the Dear ImGui context and uploads the default font atlas to Raylib.

```she
fn ImGui::setup(dark_theme: Bool)
```

_Defined at [`std/imgui.she:211`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L211)_

### `ImGui::shutdown`

Destroys the Dear ImGui context and frees the font atlas texture.

```she
fn ImGui::shutdown()
```

_Defined at [`std/imgui.she:214`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L214)_

### `ImGui::begin_frame`

Starts a new Dear ImGui frame (call inside `Rl::begin_drawing()`).

```she
fn ImGui::begin_frame()
```

_Defined at [`std/imgui.she:217`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L217)_

### `ImGui::end_frame`

Finalizes and renders the Dear ImGui draw lists via Raylib `rlgl`.

```she
fn ImGui::end_frame()
```

_Defined at [`std/imgui.she:220`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L220)_

### `ImGui::set_dark_theme`

Switches Dear ImGui to the built-in dark theme.

```she
fn ImGui::set_dark_theme()
```

_Defined at [`std/imgui.she:223`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L223)_

### `ImGui::set_light_theme`

Switches Dear ImGui to the built-in light theme.

```she
fn ImGui::set_light_theme()
```

_Defined at [`std/imgui.she:226`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L226)_

### `ImGui::set_classic_theme`

Switches Dear ImGui to the built-in classic theme.

```she
fn ImGui::set_classic_theme()
```

_Defined at [`std/imgui.she:229`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L229)_

### `ImGui::want_capture_mouse`

Returns `true` when Dear ImGui wants to consume mouse input.

```she
fn ImGui::want_capture_mouse() Bool
```

_Defined at [`std/imgui.she:232`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L232)_

### `ImGui::want_capture_keyboard`

Returns `true` when Dear ImGui wants to consume keyboard input.

```she
fn ImGui::want_capture_keyboard() Bool
```

_Defined at [`std/imgui.she:235`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L235)_

### `ImGui::set_next_window_pos`

Sets the position of the next window.

```she
fn ImGui::set_next_window_pos(x: Double, y: Double, first_use_only: Bool)
```

_Defined at [`std/imgui.she:238`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L238)_

### `ImGui::set_next_window_size`

Sets the size of the next window.

```she
fn ImGui::set_next_window_size(w: Double, h: Double, first_use_only: Bool)
```

_Defined at [`std/imgui.she:243`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L243)_

### `ImGui::begin`

Begins a window with the given title. Always pair with `ImGui::end()`.

```she
fn ImGui::begin(title: String) Bool
```

_Defined at [`std/imgui.she:248`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L248)_

### `ImGui::end`

Ends the current window.

```she
fn ImGui::end()
```

_Defined at [`std/imgui.she:251`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L251)_

### `ImGui::text`

Renders plain text.

```she
fn ImGui::text(text: String)
```

_Defined at [`std/imgui.she:254`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L254)_

### `ImGui::text_colored`

Renders colored text (`r`, `g`, `b`, `a` in `0.0..1.0`).

```she
fn ImGui::text_colored(r: Double, g: Double, b: Double, a: Double, text: String)
```

_Defined at [`std/imgui.she:257`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L257)_

### `ImGui::button`

Renders a clickable button; returns `true` on the frame it is pressed.

```she
fn ImGui::button(label: String) Bool
```

_Defined at [`std/imgui.she:262`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L262)_

### `ImGui::button_sized`

Renders a sized clickable button (`w`, `h` in pixels; `0.0` for auto).

```she
fn ImGui::button_sized(label: String, w: Double, h: Double) Bool
```

_Defined at [`std/imgui.she:265`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L265)_

### `ImGui::checkbox`

Renders a checkbox and returns the updated `Bool` value.

```she
fn ImGui::checkbox(label: String, value: Bool) Bool
```

_Defined at [`std/imgui.she:270`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L270)_

### `ImGui::slider_float`

Renders a floating-point slider and returns the updated `Double` value.

```she
fn ImGui::slider_float(label: String, value: Double, min_v: Double, max_v: Double) Double
```

_Defined at [`std/imgui.she:275`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L275)_

### `ImGui::slider_int`

Renders an integer slider and returns the updated `Int` value.

```she
fn ImGui::slider_int(label: String, value: Int, min_v: Int, max_v: Int) Int
```

_Defined at [`std/imgui.she:280`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L280)_

### `ImGui::input_text`

Renders a single-line text input and returns the updated `String`.

```she
fn ImGui::input_text(label: String, value: String, max_len: Int) String
```

_Defined at [`std/imgui.she:285`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L285)_

### `ImGui::same_line`

Places the next widget on the same horizontal line as the previous widget.

```she
fn ImGui::same_line()
```

_Defined at [`std/imgui.she:290`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L290)_

### `ImGui::separator`

Draws a horizontal separator line.

```she
fn ImGui::separator()
```

_Defined at [`std/imgui.she:293`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L293)_

### `ImGui::spacing`

Adds vertical spacing.

```she
fn ImGui::spacing()
```

_Defined at [`std/imgui.she:296`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L296)_

### `ImGui::collapsing_header`

Renders a collapsing section header; returns `true` when expanded.

```she
fn ImGui::collapsing_header(label: String) Bool
```

_Defined at [`std/imgui.she:299`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L299)_

### `ImGui::tree_node`

Begins a tree node; if it returns `true`, call `ImGui::tree_pop()` after its children.

```she
fn ImGui::tree_node(label: String) Bool
```

_Defined at [`std/imgui.she:302`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L302)_

### `ImGui::tree_pop`

Ends an expanded `ImGui::tree_node`.

```she
fn ImGui::tree_pop()
```

_Defined at [`std/imgui.she:305`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L305)_

### `ImGui::progress_bar`

Renders a progress bar (`fraction` in `0.0..1.0`, pass `""` for default percentage overlay).

```she
fn ImGui::progress_bar(fraction: Double, overlay: String)
```

_Defined at [`std/imgui.she:308`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L308)_

### `ImGui::begin_menu_bar`

Begins a window menu bar; pair with `ImGui::end_menu_bar()` if `true`.

```she
fn ImGui::begin_menu_bar() Bool
```

_Defined at [`std/imgui.she:313`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L313)_

### `ImGui::end_menu_bar`

Ends a window menu bar.

```she
fn ImGui::end_menu_bar()
```

_Defined at [`std/imgui.she:315`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L315)_

### `ImGui::begin_main_menu_bar`

Begins the top-of-screen main menu bar; pair with `ImGui::end_main_menu_bar()` if `true`.

```she
fn ImGui::begin_main_menu_bar() Bool
```

_Defined at [`std/imgui.she:317`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L317)_

### `ImGui::end_main_menu_bar`

Ends the main menu bar.

```she
fn ImGui::end_main_menu_bar()
```

_Defined at [`std/imgui.she:319`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L319)_

### `ImGui::begin_menu`

Begins a dropdown menu; pair with `ImGui::end_menu()` if `true`.

```she
fn ImGui::begin_menu(label: String) Bool
```

_Defined at [`std/imgui.she:321`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L321)_

### `ImGui::end_menu`

Ends a dropdown menu.

```she
fn ImGui::end_menu()
```

_Defined at [`std/imgui.she:323`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L323)_

### `ImGui::menu_item`

Renders a menu item; returns `true` when clicked.

```she
fn ImGui::menu_item(label: String, shortcut: String) Bool
```

_Defined at [`std/imgui.she:325`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L325)_

### `ImGui::show_demo_window`

Shows the official Dear ImGui demo window.

```she
fn ImGui::show_demo_window()
```

_Defined at [`std/imgui.she:330`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L330)_

### `ImGui::show_metrics_window`

Shows the Dear ImGui metrics/debugger window.

```she
fn ImGui::show_metrics_window()
```

_Defined at [`std/imgui.she:332`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L332)_

### `ImGui::show_about_window`

Shows the Dear ImGui about window.

```she
fn ImGui::show_about_window()
```

_Defined at [`std/imgui.she:334`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L334)_

### `ImGui::show_style_editor`

Shows the interactive Dear ImGui style editor.

```she
fn ImGui::show_style_editor()
```

_Defined at [`std/imgui.she:336`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L336)_

### `ImGui::framerate`

```she
fn ImGui::framerate() Double
```

_Defined at [`std/imgui.she:339`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L339)_

### `ImGui::delta_time`

```she
fn ImGui::delta_time() Double
```

_Defined at [`std/imgui.she:340`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L340)_

### `ImGui::set_font_global_scale`

```she
fn ImGui::set_font_global_scale(scale: Double)
```

_Defined at [`std/imgui.she:341`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L341)_

### `ImGui::begin_flags`

```she
fn ImGui::begin_flags(title: String, flags: Int) Bool
```

_Defined at [`std/imgui.she:344`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L344)_

### `ImGui::begin_child`

```she
fn ImGui::begin_child(id: String, w: Double, h: Double, child_flags: Int, window_flags: Int) Bool
```

_Defined at [`std/imgui.she:345`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L345)_

### `ImGui::end_child`

```she
fn ImGui::end_child()
```

_Defined at [`std/imgui.she:348`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L348)_

### `ImGui::set_next_window_bg_alpha`

```she
fn ImGui::set_next_window_bg_alpha(alpha: Double)
```

_Defined at [`std/imgui.she:349`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L349)_

### `ImGui::set_next_window_collapsed`

```she
fn ImGui::set_next_window_collapsed(collapsed: Bool, first_use_only: Bool)
```

_Defined at [`std/imgui.she:350`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L350)_

### `ImGui::set_next_window_focus`

```she
fn ImGui::set_next_window_focus()
```

_Defined at [`std/imgui.she:353`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L353)_

### `ImGui::is_window_appearing`

```she
fn ImGui::is_window_appearing() Bool
```

_Defined at [`std/imgui.she:354`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L354)_

### `ImGui::is_window_collapsed`

```she
fn ImGui::is_window_collapsed() Bool
```

_Defined at [`std/imgui.she:355`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L355)_

### `ImGui::is_window_focused`

```she
fn ImGui::is_window_focused(flags: Int) Bool
```

_Defined at [`std/imgui.she:356`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L356)_

### `ImGui::is_window_hovered`

```she
fn ImGui::is_window_hovered(flags: Int) Bool
```

_Defined at [`std/imgui.she:357`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L357)_

### `ImGui::window_pos_x`

```she
fn ImGui::window_pos_x() Double
```

_Defined at [`std/imgui.she:358`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L358)_

### `ImGui::window_pos_y`

```she
fn ImGui::window_pos_y() Double
```

_Defined at [`std/imgui.she:359`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L359)_

### `ImGui::window_width`

```she
fn ImGui::window_width() Double
```

_Defined at [`std/imgui.she:360`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L360)_

### `ImGui::window_height`

```she
fn ImGui::window_height() Double
```

_Defined at [`std/imgui.she:361`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L361)_

### `ImGui::content_region_avail_x`

```she
fn ImGui::content_region_avail_x() Double
```

_Defined at [`std/imgui.she:362`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L362)_

### `ImGui::content_region_avail_y`

```she
fn ImGui::content_region_avail_y() Double
```

_Defined at [`std/imgui.she:363`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L363)_

### `ImGui::same_line_ex`

```she
fn ImGui::same_line_ex(offset_x: Double, spacing: Double)
```

_Defined at [`std/imgui.she:366`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L366)_

### `ImGui::new_line`

```she
fn ImGui::new_line()
```

_Defined at [`std/imgui.she:367`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L367)_

### `ImGui::separator_text`

```she
fn ImGui::separator_text(label: String)
```

_Defined at [`std/imgui.she:368`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L368)_

### `ImGui::dummy`

```she
fn ImGui::dummy(w: Double, h: Double)
```

_Defined at [`std/imgui.she:369`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L369)_

### `ImGui::indent`

```she
fn ImGui::indent(w: Double)
```

_Defined at [`std/imgui.she:370`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L370)_

### `ImGui::unindent`

```she
fn ImGui::unindent(w: Double)
```

_Defined at [`std/imgui.she:371`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L371)_

### `ImGui::begin_group`

```she
fn ImGui::begin_group()
```

_Defined at [`std/imgui.she:372`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L372)_

### `ImGui::end_group`

```she
fn ImGui::end_group()
```

_Defined at [`std/imgui.she:373`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L373)_

### `ImGui::cursor_pos_x`

```she
fn ImGui::cursor_pos_x() Double
```

_Defined at [`std/imgui.she:374`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L374)_

### `ImGui::cursor_pos_y`

```she
fn ImGui::cursor_pos_y() Double
```

_Defined at [`std/imgui.she:375`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L375)_

### `ImGui::set_cursor_pos`

```she
fn ImGui::set_cursor_pos(x: Double, y: Double)
```

_Defined at [`std/imgui.she:376`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L376)_

### `ImGui::align_text_to_frame_padding`

```she
fn ImGui::align_text_to_frame_padding()
```

_Defined at [`std/imgui.she:377`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L377)_

### `ImGui::push_id_str`

```she
fn ImGui::push_id_str(id: String)
```

_Defined at [`std/imgui.she:380`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L380)_

### `ImGui::push_id_int`

```she
fn ImGui::push_id_int(id: Int)
```

_Defined at [`std/imgui.she:381`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L381)_

### `ImGui::pop_id`

```she
fn ImGui::pop_id()
```

_Defined at [`std/imgui.she:382`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L382)_

### `ImGui::push_item_width`

```she
fn ImGui::push_item_width(w: Double)
```

_Defined at [`std/imgui.she:383`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L383)_

### `ImGui::pop_item_width`

```she
fn ImGui::pop_item_width()
```

_Defined at [`std/imgui.she:384`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L384)_

### `ImGui::set_next_item_width`

```she
fn ImGui::set_next_item_width(w: Double)
```

_Defined at [`std/imgui.she:385`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L385)_

### `ImGui::push_text_wrap_pos`

```she
fn ImGui::push_text_wrap_pos(x: Double)
```

_Defined at [`std/imgui.she:386`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L386)_

### `ImGui::pop_text_wrap_pos`

```she
fn ImGui::pop_text_wrap_pos()
```

_Defined at [`std/imgui.she:387`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L387)_

### `ImGui::push_style_color`

```she
fn ImGui::push_style_color(idx: Int, r: Double, g: Double, b: Double, a: Double)
```

_Defined at [`std/imgui.she:388`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L388)_

### `ImGui::pop_style_color`

```she
fn ImGui::pop_style_color(count: Int)
```

_Defined at [`std/imgui.she:391`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L391)_

### `ImGui::push_style_var_float`

```she
fn ImGui::push_style_var_float(idx: Int, val: Double)
```

_Defined at [`std/imgui.she:392`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L392)_

### `ImGui::push_style_var_vec2`

```she
fn ImGui::push_style_var_vec2(idx: Int, x: Double, y: Double)
```

_Defined at [`std/imgui.she:393`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L393)_

### `ImGui::pop_style_var`

```she
fn ImGui::pop_style_var(count: Int)
```

_Defined at [`std/imgui.she:394`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L394)_

### `ImGui::begin_disabled`

```she
fn ImGui::begin_disabled(disabled: Bool)
```

_Defined at [`std/imgui.she:395`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L395)_

### `ImGui::end_disabled`

```she
fn ImGui::end_disabled()
```

_Defined at [`std/imgui.she:396`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L396)_

### `ImGui::text_disabled`

```she
fn ImGui::text_disabled(text: String)
```

_Defined at [`std/imgui.she:399`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L399)_

### `ImGui::text_wrapped`

```she
fn ImGui::text_wrapped(text: String)
```

_Defined at [`std/imgui.she:400`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L400)_

### `ImGui::label_text`

```she
fn ImGui::label_text(label: String, text: String)
```

_Defined at [`std/imgui.she:401`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L401)_

### `ImGui::bullet`

```she
fn ImGui::bullet()
```

_Defined at [`std/imgui.she:402`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L402)_

### `ImGui::bullet_text`

```she
fn ImGui::bullet_text(text: String)
```

_Defined at [`std/imgui.she:403`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L403)_

### `ImGui::small_button`

```she
fn ImGui::small_button(label: String) Bool
```

_Defined at [`std/imgui.she:406`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L406)_

### `ImGui::invisible_button`

```she
fn ImGui::invisible_button(id: String, w: Double, h: Double) Bool
```

_Defined at [`std/imgui.she:407`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L407)_

### `ImGui::arrow_button`

```she
fn ImGui::arrow_button(id: String, dir: Int) Bool
```

_Defined at [`std/imgui.she:408`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L408)_

### `ImGui::radio_button`

```she
fn ImGui::radio_button(label: String, active: Bool) Bool
```

_Defined at [`std/imgui.she:409`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L409)_

### `ImGui::selectable`

```she
fn ImGui::selectable(label: String, selected: Bool, flags: Int, w: Double, h: Double) Bool
```

_Defined at [`std/imgui.she:410`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L410)_

### `ImGui::slider_angle`

```she
fn ImGui::slider_angle(label: String, rad: Double, deg_min: Double, deg_max: Double) Double
```

_Defined at [`std/imgui.she:415`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L415)_

### `ImGui::vslider_float`

```she
fn ImGui::vslider_float(label: String, w: Double, h: Double, val: Double, min_v: Double, max_v: Double) Double
```

_Defined at [`std/imgui.she:418`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L418)_

### `ImGui::drag_float`

```she
fn ImGui::drag_float(label: String, val: Double, speed: Double, min_v: Double, max_v: Double) Double
```

_Defined at [`std/imgui.she:421`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L421)_

### `ImGui::drag_int`

```she
fn ImGui::drag_int(label: String, val: Int, speed: Double, min_v: Int, max_v: Int) Int
```

_Defined at [`std/imgui.she:424`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L424)_

### `ImGui::input_text_with_hint`

```she
fn ImGui::input_text_with_hint(label: String, hint: String, value: String, max_len: Int, flags: Int) String
```

_Defined at [`std/imgui.she:429`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L429)_

### `ImGui::input_text_multiline`

```she
fn ImGui::input_text_multiline(label: String, value: String, max_len: Int, w: Double, h: Double, flags: Int) String
```

_Defined at [`std/imgui.she:432`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L432)_

### `ImGui::input_int`

```she
fn ImGui::input_int(label: String, val: Int, step: Int, step_fast: Int) Int
```

_Defined at [`std/imgui.she:435`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L435)_

### `ImGui::input_double`

```she
fn ImGui::input_double(label: String, val: Double, step: Double, step_fast: Double) Double
```

_Defined at [`std/imgui.she:438`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L438)_

### `ImGui::color_edit3`

```she
fn ImGui::color_edit3(label: String, rgba: Int) Int
```

_Defined at [`std/imgui.she:443`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L443)_

### `ImGui::color_edit4`

```she
fn ImGui::color_edit4(label: String, rgba: Int) Int
```

_Defined at [`std/imgui.she:444`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L444)_

### `ImGui::color_picker3`

```she
fn ImGui::color_picker3(label: String, rgba: Int) Int
```

_Defined at [`std/imgui.she:445`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L445)_

### `ImGui::color_picker4`

```she
fn ImGui::color_picker4(label: String, rgba: Int) Int
```

_Defined at [`std/imgui.she:446`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L446)_

### `ImGui::color_button`

```she
fn ImGui::color_button(desc_id: String, rgba: Int, w: Double, h: Double) Bool
```

_Defined at [`std/imgui.she:447`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L447)_

### `ImGui::begin_combo`

```she
fn ImGui::begin_combo(label: String, preview: String, flags: Int) Bool
```

_Defined at [`std/imgui.she:452`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L452)_

### `ImGui::end_combo`

```she
fn ImGui::end_combo()
```

_Defined at [`std/imgui.she:455`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L455)_

### `ImGui::begin_list_box`

```she
fn ImGui::begin_list_box(label: String, w: Double, h: Double) Bool
```

_Defined at [`std/imgui.she:456`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L456)_

### `ImGui::end_list_box`

```she
fn ImGui::end_list_box()
```

_Defined at [`std/imgui.she:459`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L459)_

### `ImGui::tree_node_ex`

```she
fn ImGui::tree_node_ex(label: String, flags: Int) Bool
```

_Defined at [`std/imgui.she:462`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L462)_

### `ImGui::tree_push`

```she
fn ImGui::tree_push(str_id: String)
```

_Defined at [`std/imgui.she:463`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L463)_

### `ImGui::set_next_item_open`

```she
fn ImGui::set_next_item_open(is_open: Bool, first_use_only: Bool)
```

_Defined at [`std/imgui.she:464`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L464)_

### `ImGui::begin_tooltip`

```she
fn ImGui::begin_tooltip() Bool
```

_Defined at [`std/imgui.she:469`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L469)_

### `ImGui::end_tooltip`

```she
fn ImGui::end_tooltip()
```

_Defined at [`std/imgui.she:470`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L470)_

### `ImGui::set_tooltip`

```she
fn ImGui::set_tooltip(text: String)
```

_Defined at [`std/imgui.she:471`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L471)_

### `ImGui::begin_item_tooltip`

```she
fn ImGui::begin_item_tooltip() Bool
```

_Defined at [`std/imgui.she:472`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L472)_

### `ImGui::open_popup`

```she
fn ImGui::open_popup(str_id: String)
```

_Defined at [`std/imgui.she:473`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L473)_

### `ImGui::begin_popup`

```she
fn ImGui::begin_popup(str_id: String, flags: Int) Bool
```

_Defined at [`std/imgui.she:474`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L474)_

### `ImGui::begin_popup_modal`

```she
fn ImGui::begin_popup_modal(name: String, flags: Int) Bool
```

_Defined at [`std/imgui.she:475`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L475)_

### `ImGui::begin_popup_context_item`

```she
fn ImGui::begin_popup_context_item(str_id: String) Bool
```

_Defined at [`std/imgui.she:476`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L476)_

### `ImGui::begin_popup_context_window`

```she
fn ImGui::begin_popup_context_window(str_id: String) Bool
```

_Defined at [`std/imgui.she:477`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L477)_

### `ImGui::end_popup`

```she
fn ImGui::end_popup()
```

_Defined at [`std/imgui.she:478`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L478)_

### `ImGui::close_current_popup`

```she
fn ImGui::close_current_popup()
```

_Defined at [`std/imgui.she:479`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L479)_

### `ImGui::is_popup_open`

```she
fn ImGui::is_popup_open(str_id: String) Bool
```

_Defined at [`std/imgui.she:480`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L480)_

### `ImGui::begin_table`

```she
fn ImGui::begin_table(str_id: String, columns: Int, flags: Int, outer_w: Double, outer_h: Double) Bool
```

_Defined at [`std/imgui.she:483`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L483)_

### `ImGui::end_table`

```she
fn ImGui::end_table()
```

_Defined at [`std/imgui.she:486`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L486)_

### `ImGui::table_next_row`

```she
fn ImGui::table_next_row(row_flags: Int, min_row_height: Double)
```

_Defined at [`std/imgui.she:487`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L487)_

### `ImGui::table_next_column`

```she
fn ImGui::table_next_column() Bool
```

_Defined at [`std/imgui.she:490`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L490)_

### `ImGui::table_set_column_index`

```she
fn ImGui::table_set_column_index(column_n: Int) Bool
```

_Defined at [`std/imgui.she:491`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L491)_

### `ImGui::table_setup_column`

```she
fn ImGui::table_setup_column(label: String, flags: Int, init_width: Double)
```

_Defined at [`std/imgui.she:492`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L492)_

### `ImGui::table_headers_row`

```she
fn ImGui::table_headers_row()
```

_Defined at [`std/imgui.she:495`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L495)_

### `ImGui::table_header`

```she
fn ImGui::table_header(label: String)
```

_Defined at [`std/imgui.she:496`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L496)_

### `ImGui::begin_tab_bar`

```she
fn ImGui::begin_tab_bar(str_id: String, flags: Int) Bool
```

_Defined at [`std/imgui.she:499`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L499)_

### `ImGui::end_tab_bar`

```she
fn ImGui::end_tab_bar()
```

_Defined at [`std/imgui.she:500`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L500)_

### `ImGui::begin_tab_item`

```she
fn ImGui::begin_tab_item(label: String, flags: Int) Bool
```

_Defined at [`std/imgui.she:501`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L501)_

### `ImGui::end_tab_item`

```she
fn ImGui::end_tab_item()
```

_Defined at [`std/imgui.she:502`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L502)_

### `ImGui::tab_item_button`

```she
fn ImGui::tab_item_button(label: String, flags: Int) Bool
```

_Defined at [`std/imgui.she:503`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L503)_

### `ImGui::set_tab_item_closed`

```she
fn ImGui::set_tab_item_closed(tab_label: String)
```

_Defined at [`std/imgui.she:504`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L504)_

### `ImGui::is_item_hovered`

```she
fn ImGui::is_item_hovered(flags: Int) Bool
```

_Defined at [`std/imgui.she:507`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L507)_

### `ImGui::is_item_active`

```she
fn ImGui::is_item_active() Bool
```

_Defined at [`std/imgui.she:508`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L508)_

### `ImGui::is_item_focused`

```she
fn ImGui::is_item_focused() Bool
```

_Defined at [`std/imgui.she:509`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L509)_

### `ImGui::is_item_clicked`

```she
fn ImGui::is_item_clicked(mouse_btn: Int) Bool
```

_Defined at [`std/imgui.she:510`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L510)_

### `ImGui::is_item_edited`

```she
fn ImGui::is_item_edited() Bool
```

_Defined at [`std/imgui.she:511`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L511)_

### `ImGui::is_item_activated`

```she
fn ImGui::is_item_activated() Bool
```

_Defined at [`std/imgui.she:512`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L512)_

### `ImGui::is_item_deactivated`

```she
fn ImGui::is_item_deactivated() Bool
```

_Defined at [`std/imgui.she:513`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L513)_

### `ImGui::is_item_deactivated_after_edit`

```she
fn ImGui::is_item_deactivated_after_edit() Bool
```

_Defined at [`std/imgui.she:514`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L514)_

### `ImGui::is_any_item_hovered`

```she
fn ImGui::is_any_item_hovered() Bool
```

_Defined at [`std/imgui.she:515`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L515)_

### `ImGui::is_any_item_active`

```she
fn ImGui::is_any_item_active() Bool
```

_Defined at [`std/imgui.she:516`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L516)_

### `ImGui::set_item_default_focus`

```she
fn ImGui::set_item_default_focus()
```

_Defined at [`std/imgui.she:517`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L517)_

### `ImGui::set_keyboard_focus_here`

```she
fn ImGui::set_keyboard_focus_here(offset: Int)
```

_Defined at [`std/imgui.she:518`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L518)_

### `ImGui::get_clipboard_text`

```she
fn ImGui::get_clipboard_text() String
```

_Defined at [`std/imgui.she:521`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L521)_

### `ImGui::set_clipboard_text`

```she
fn ImGui::set_clipboard_text(text: String)
```

_Defined at [`std/imgui.she:522`](https://github.com/jeromew21/she/blob/main/std/imgui.she#L522)_
