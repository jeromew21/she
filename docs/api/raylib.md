# `std/raylib.she`

std/raylib.she - Raylib graphics, 3D, audio, and input bindings (link with `std/she_raylib.c` and `-lraylib`)

```she
import "std/raylib.she";
```

## Constants

- `RL_FLAG_WINDOW_RESIZABLE: const = 4;` ([L154](https://github.com/jeromew21/she/blob/main/std/raylib.she#L154))
- `RL_FLAG_MSAA_4X_HINT: const = 32;` ([L155](https://github.com/jeromew21/she/blob/main/std/raylib.she#L155))
- `RL_FLAG_VSYNC_HINT: const = 64;` ([L156](https://github.com/jeromew21/she/blob/main/std/raylib.she#L156))
- `RL_FLAG_WINDOW_HIGHDPI: const = 8192;` ([L157](https://github.com/jeromew21/she/blob/main/std/raylib.she#L157))
- `RL_CAMERA_PERSPECTIVE: const = 0;` ([L159](https://github.com/jeromew21/she/blob/main/std/raylib.she#L159))
- `RL_CAMERA_ORTHOGRAPHIC: const = 1;` ([L160](https://github.com/jeromew21/she/blob/main/std/raylib.she#L160))
- `RL_MOUSE_LEFT: const = 0;` ([L162](https://github.com/jeromew21/she/blob/main/std/raylib.she#L162))
- `RL_MOUSE_RIGHT: const = 1;` ([L163](https://github.com/jeromew21/she/blob/main/std/raylib.she#L163))
- `RL_MOUSE_MIDDLE: const = 2;` ([L164](https://github.com/jeromew21/she/blob/main/std/raylib.she#L164))
- `RL_KEY_SPACE: const = 32;` ([L166](https://github.com/jeromew21/she/blob/main/std/raylib.she#L166))
- `RL_KEY_ESCAPE: const = 256;` ([L167](https://github.com/jeromew21/she/blob/main/std/raylib.she#L167))
- `RL_KEY_ENTER: const = 257;` ([L168](https://github.com/jeromew21/she/blob/main/std/raylib.she#L168))
- `RL_KEY_TAB: const = 258;` ([L169](https://github.com/jeromew21/she/blob/main/std/raylib.she#L169))
- `RL_KEY_BACKSPACE: const = 259;` ([L170](https://github.com/jeromew21/she/blob/main/std/raylib.she#L170))
- `RL_KEY_RIGHT: const = 262;` ([L171](https://github.com/jeromew21/she/blob/main/std/raylib.she#L171))
- `RL_KEY_LEFT: const = 263;` ([L172](https://github.com/jeromew21/she/blob/main/std/raylib.she#L172))
- `RL_KEY_DOWN: const = 264;` ([L173](https://github.com/jeromew21/she/blob/main/std/raylib.she#L173))
- `RL_KEY_UP: const = 265;` ([L174](https://github.com/jeromew21/she/blob/main/std/raylib.she#L174))
- `RL_KEY_LEFT_SHIFT: const = 340;` ([L175](https://github.com/jeromew21/she/blob/main/std/raylib.she#L175))
- `RL_KEY_LEFT_CONTROL: const = 341;` ([L176](https://github.com/jeromew21/she/blob/main/std/raylib.she#L176))
- `RL_KEY_LEFT_ALT: const = 342;` ([L177](https://github.com/jeromew21/she/blob/main/std/raylib.she#L177))
- `RL_KEY_LEFT_SUPER: const = 343;` ([L178](https://github.com/jeromew21/she/blob/main/std/raylib.she#L178))
- `RL_WHITE: const = 4294967295;` ([L184](https://github.com/jeromew21/she/blob/main/std/raylib.she#L184))
- `RL_BLACK: const = 4278190080;` ([L185](https://github.com/jeromew21/she/blob/main/std/raylib.she#L185))
- `RL_RED: const = 4278190310;` ([L186](https://github.com/jeromew21/she/blob/main/std/raylib.she#L186))
- `RL_GREEN: const = 4281460736;` ([L187](https://github.com/jeromew21/she/blob/main/std/raylib.she#L187))
- `RL_BLUE: const = 4294009088;` ([L188](https://github.com/jeromew21/she/blob/main/std/raylib.she#L188))
- `RL_YELLOW: const = 4278254077;` ([L189](https://github.com/jeromew21/she/blob/main/std/raylib.she#L189))
- `RL_GRAY: const = 4286743170;` ([L190](https://github.com/jeromew21/she/blob/main/std/raylib.she#L190))
- `RL_DARKGRAY: const = 4283453520;` ([L191](https://github.com/jeromew21/she/blob/main/std/raylib.she#L191))
- `RL_LIGHTGRAY: const = 4291348680;` ([L192](https://github.com/jeromew21/she/blob/main/std/raylib.she#L192))

## Functions

### `Rl::rgba`

```she
fn Rl::rgba(r: Int, g: Int, b: Int, a: Int) Int
```

_Defined at [`std/raylib.she:181`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L181)_

### `Rl::set_config_flags`

```she
fn Rl::set_config_flags(flags: Int)
```

_Defined at [`std/raylib.she:195`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L195)_

### `Rl::init_window`

```she
fn Rl::init_window(w: Int, h: Int, title: String)
```

_Defined at [`std/raylib.she:196`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L196)_

### `Rl::close_window`

```she
fn Rl::close_window()
```

_Defined at [`std/raylib.she:197`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L197)_

### `Rl::window_should_close`

```she
fn Rl::window_should_close() Bool
```

_Defined at [`std/raylib.she:198`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L198)_

### `Rl::set_window_title`

```she
fn Rl::set_window_title(title: String)
```

_Defined at [`std/raylib.she:199`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L199)_

### `Rl::set_window_size`

```she
fn Rl::set_window_size(w: Int, h: Int)
```

_Defined at [`std/raylib.she:200`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L200)_

### `Rl::set_window_min_size`

```she
fn Rl::set_window_min_size(w: Int, h: Int)
```

_Defined at [`std/raylib.she:201`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L201)_

### `Rl::set_virtual_size`

```she
fn Rl::set_virtual_size(w: Int, h: Int)
```

_Defined at [`std/raylib.she:202`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L202)_

### `Rl::set_window_position`

```she
fn Rl::set_window_position(x: Int, y: Int)
```

_Defined at [`std/raylib.she:203`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L203)_

### `Rl::set_exit_key`

```she
fn Rl::set_exit_key(key: Int)
```

_Defined at [`std/raylib.she:204`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L204)_

### `Rl::set_target_fps`

```she
fn Rl::set_target_fps(fps: Int)
```

_Defined at [`std/raylib.she:205`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L205)_

### `Rl::screen_width`

```she
fn Rl::screen_width() Int
```

_Defined at [`std/raylib.she:206`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L206)_

### `Rl::screen_height`

```she
fn Rl::screen_height() Int
```

_Defined at [`std/raylib.she:207`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L207)_

### `Rl::render_width`

```she
fn Rl::render_width() Int
```

_Defined at [`std/raylib.she:208`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L208)_

### `Rl::render_height`

```she
fn Rl::render_height() Int
```

_Defined at [`std/raylib.she:209`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L209)_

### `Rl::is_window_resized`

```she
fn Rl::is_window_resized() Bool
```

_Defined at [`std/raylib.she:210`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L210)_

### `Rl::is_window_focused`

```she
fn Rl::is_window_focused() Bool
```

_Defined at [`std/raylib.she:211`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L211)_

### `Rl::toggle_fullscreen`

```she
fn Rl::toggle_fullscreen()
```

_Defined at [`std/raylib.she:212`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L212)_

### `Rl::frame_time`

```she
fn Rl::frame_time() Double
```

_Defined at [`std/raylib.she:213`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L213)_

### `Rl::time`

```she
fn Rl::time() Double
```

_Defined at [`std/raylib.she:214`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L214)_

### `Rl::fps`

```she
fn Rl::fps() Int
```

_Defined at [`std/raylib.she:215`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L215)_

### `Rl::dpi_scale_pct`

```she
fn Rl::dpi_scale_pct() Int
```

_Defined at [`std/raylib.she:216`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L216)_

### `Rl::hide_cursor`

```she
fn Rl::hide_cursor()
```

_Defined at [`std/raylib.she:217`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L217)_

### `Rl::show_cursor`

```she
fn Rl::show_cursor()
```

_Defined at [`std/raylib.she:218`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L218)_

### `Rl::is_cursor_hidden`

```she
fn Rl::is_cursor_hidden() Bool
```

_Defined at [`std/raylib.she:219`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L219)_

### `Rl::begin_drawing`

```she
fn Rl::begin_drawing()
```

_Defined at [`std/raylib.she:222`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L222)_

### `Rl::end_drawing`

```she
fn Rl::end_drawing()
```

_Defined at [`std/raylib.she:223`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L223)_

### `Rl::clear_background`

```she
fn Rl::clear_background(rgba: Int)
```

_Defined at [`std/raylib.she:224`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L224)_

### `Rl::begin_scissor`

```she
fn Rl::begin_scissor(x: Int, y: Int, w: Int, h: Int)
```

_Defined at [`std/raylib.she:225`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L225)_

### `Rl::end_scissor`

```she
fn Rl::end_scissor()
```

_Defined at [`std/raylib.she:226`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L226)_

### `Rl::begin_mode_2d`

```she
fn Rl::begin_mode_2d(ox: Double, oy: Double, tx: Double, ty: Double, rot: Double, zoom: Double)
```

_Defined at [`std/raylib.she:227`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L227)_

### `Rl::end_mode_2d`

```she
fn Rl::end_mode_2d()
```

_Defined at [`std/raylib.she:230`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L230)_

### `Rl::draw_pixel`

```she
fn Rl::draw_pixel(x: Int, y: Int, rgba: Int)
```

_Defined at [`std/raylib.she:233`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L233)_

### `Rl::draw_line`

```she
fn Rl::draw_line(x1: Int, y1: Int, x2: Int, y2: Int, rgba: Int)
```

_Defined at [`std/raylib.she:234`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L234)_

### `Rl::draw_line_ex`

```she
fn Rl::draw_line_ex(x1: Double, y1: Double, x2: Double, y2: Double, thick: Double, rgba: Int)
```

_Defined at [`std/raylib.she:235`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L235)_

### `Rl::draw_circle`

```she
fn Rl::draw_circle(cx: Int, cy: Int, radius: Double, rgba: Int)
```

_Defined at [`std/raylib.she:238`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L238)_

### `Rl::draw_circle_v`

```she
fn Rl::draw_circle_v(cx: Double, cy: Double, radius: Double, rgba: Int)
```

_Defined at [`std/raylib.she:239`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L239)_

### `Rl::draw_circle_lines`

```she
fn Rl::draw_circle_lines(cx: Int, cy: Int, radius: Double, rgba: Int)
```

_Defined at [`std/raylib.she:240`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L240)_

### `Rl::draw_ellipse`

```she
fn Rl::draw_ellipse(cx: Int, cy: Int, rx: Double, ry: Double, rgba: Int)
```

_Defined at [`std/raylib.she:241`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L241)_

### `Rl::draw_ring`

```she
fn Rl::draw_ring(cx: Double, cy: Double, inner_r: Double, outer_r: Double, start_a: Double, end_a: Double, segs: Int, rgba: Int)
```

_Defined at [`std/raylib.she:242`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L242)_

### `Rl::draw_rect`

```she
fn Rl::draw_rect(x: Int, y: Int, w: Int, h: Int, rgba: Int)
```

_Defined at [`std/raylib.she:245`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L245)_

### `Rl::draw_rect_lines`

```she
fn Rl::draw_rect_lines(x: Int, y: Int, w: Int, h: Int, rgba: Int)
```

_Defined at [`std/raylib.she:246`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L246)_

### `Rl::draw_rect_rounded`

```she
fn Rl::draw_rect_rounded(x: Double, y: Double, w: Double, h: Double, roundness: Double, segs: Int, rgba: Int)
```

_Defined at [`std/raylib.she:247`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L247)_

### `Rl::draw_rect_rounded_lines`

```she
fn Rl::draw_rect_rounded_lines(x: Double, y: Double, w: Double, h: Double, roundness: Double, segs: Int, rgba: Int)
```

_Defined at [`std/raylib.she:250`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L250)_

### `Rl::draw_triangle`

```she
fn Rl::draw_triangle(x1: Double, y1: Double, x2: Double, y2: Double, x3: Double, y3: Double, rgba: Int)
```

_Defined at [`std/raylib.she:253`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L253)_

### `Rl::draw_triangle_lines`

```she
fn Rl::draw_triangle_lines(x1: Double, y1: Double, x2: Double, y2: Double, x3: Double, y3: Double, rgba: Int)
```

_Defined at [`std/raylib.she:256`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L256)_

### `Rl::draw_poly`

```she
fn Rl::draw_poly(cx: Double, cy: Double, sides: Int, radius: Double, rot: Double, rgba: Int)
```

_Defined at [`std/raylib.she:259`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L259)_

### `Rl::check_collision_recs`

```she
fn Rl::check_collision_recs(x1: Double, y1: Double, w1: Double, h1: Double, x2: Double, y2: Double, w2: Double, h2: Double) Bool
```

_Defined at [`std/raylib.she:262`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L262)_

### `Rl::check_collision_circles`

```she
fn Rl::check_collision_circles(x1: Double, y1: Double, r1: Double, x2: Double, y2: Double, r2: Double) Bool
```

_Defined at [`std/raylib.she:265`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L265)_

### `Rl::check_collision_point_rec`

```she
fn Rl::check_collision_point_rec(px: Double, py: Double, x: Double, y: Double, w: Double, h: Double) Bool
```

_Defined at [`std/raylib.she:268`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L268)_

### `Rl::check_collision_point_circle`

```she
fn Rl::check_collision_point_circle(px: Double, py: Double, cx: Double, cy: Double, r: Double) Bool
```

_Defined at [`std/raylib.she:271`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L271)_

### `Rl::load_font`

```she
fn Rl::load_font(path: String, size: Int) Int
```

_Defined at [`std/raylib.she:276`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L276)_

### `Rl::unload_font`

```she
fn Rl::unload_font(handle: Int)
```

_Defined at [`std/raylib.she:277`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L277)_

### `Rl::draw_text_ex`

```she
fn Rl::draw_text_ex(handle: Int, text: String, x: Int, y: Int, size: Int, spacing: Int, rgba: Int)
```

_Defined at [`std/raylib.she:278`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L278)_

### `Rl::measure_text_ex`

```she
fn Rl::measure_text_ex(handle: Int, text: String, size: Int, spacing: Int) Int
```

_Defined at [`std/raylib.she:281`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L281)_

### `Rl::draw_text`

```she
fn Rl::draw_text(text: String, x: Int, y: Int, size: Int, rgba: Int)
```

_Defined at [`std/raylib.she:284`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L284)_

### `Rl::measure_text`

```she
fn Rl::measure_text(text: String, size: Int) Int
```

_Defined at [`std/raylib.she:285`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L285)_

### `Rl::load_texture`

```she
fn Rl::load_texture(path: String) Int
```

_Defined at [`std/raylib.she:288`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L288)_

### `Rl::unload_texture`

```she
fn Rl::unload_texture(handle: Int)
```

_Defined at [`std/raylib.she:289`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L289)_

### `Rl::texture_width`

```she
fn Rl::texture_width(handle: Int) Int
```

_Defined at [`std/raylib.she:290`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L290)_

### `Rl::texture_height`

```she
fn Rl::texture_height(handle: Int) Int
```

_Defined at [`std/raylib.she:291`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L291)_

### `Rl::draw_texture`

```she
fn Rl::draw_texture(handle: Int, x: Int, y: Int, tint: Int)
```

_Defined at [`std/raylib.she:292`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L292)_

### `Rl::draw_texture_pro`

```she
fn Rl::draw_texture_pro(handle: Int, sx: Double, sy: Double, sw: Double, sh: Double, dx: Double, dy: Double, dw: Double, dh: Double, ox: Double, oy: Double, rot: Double, tint: Int)
```

_Defined at [`std/raylib.she:293`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L293)_

### `Rl::is_key_pressed`

```she
fn Rl::is_key_pressed(key: Int) Bool
```

_Defined at [`std/raylib.she:298`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L298)_

### `Rl::is_key_pressed_repeat`

```she
fn Rl::is_key_pressed_repeat(key: Int) Bool
```

_Defined at [`std/raylib.she:299`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L299)_

### `Rl::is_key_down`

```she
fn Rl::is_key_down(key: Int) Bool
```

_Defined at [`std/raylib.she:300`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L300)_

### `Rl::is_key_released`

```she
fn Rl::is_key_released(key: Int) Bool
```

_Defined at [`std/raylib.she:301`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L301)_

### `Rl::is_key_up`

```she
fn Rl::is_key_up(key: Int) Bool
```

_Defined at [`std/raylib.she:302`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L302)_

### `Rl::get_key_pressed`

```she
fn Rl::get_key_pressed() Int
```

_Defined at [`std/raylib.she:303`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L303)_

### `Rl::get_char_pressed`

```she
fn Rl::get_char_pressed() Int
```

_Defined at [`std/raylib.she:304`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L304)_

### `Rl::mouse_x`

```she
fn Rl::mouse_x() Int
```

_Defined at [`std/raylib.she:305`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L305)_

### `Rl::mouse_y`

```she
fn Rl::mouse_y() Int
```

_Defined at [`std/raylib.she:306`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L306)_

### `Rl::mouse_delta_x`

```she
fn Rl::mouse_delta_x() Double
```

_Defined at [`std/raylib.she:307`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L307)_

### `Rl::mouse_delta_y`

```she
fn Rl::mouse_delta_y() Double
```

_Defined at [`std/raylib.she:308`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L308)_

### `Rl::set_mouse_position`

```she
fn Rl::set_mouse_position(x: Int, y: Int)
```

_Defined at [`std/raylib.she:309`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L309)_

### `Rl::is_mouse_button_pressed`

```she
fn Rl::is_mouse_button_pressed(btn: Int) Bool
```

_Defined at [`std/raylib.she:310`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L310)_

### `Rl::is_mouse_button_down`

```she
fn Rl::is_mouse_button_down(btn: Int) Bool
```

_Defined at [`std/raylib.she:311`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L311)_

### `Rl::is_mouse_button_released`

```she
fn Rl::is_mouse_button_released(btn: Int) Bool
```

_Defined at [`std/raylib.she:312`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L312)_

### `Rl::is_mouse_button_up`

```she
fn Rl::is_mouse_button_up(btn: Int) Bool
```

_Defined at [`std/raylib.she:313`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L313)_

### `Rl::mouse_wheel`

```she
fn Rl::mouse_wheel() Int
```

_Defined at [`std/raylib.she:314`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L314)_

### `Rl::mouse_wheel_move`

```she
fn Rl::mouse_wheel_move() Double
```

_Defined at [`std/raylib.she:315`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L315)_

### `Rl::mouse_wheel_x`

```she
fn Rl::mouse_wheel_x() Double
```

_Defined at [`std/raylib.she:316`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L316)_

### `Rl::mouse_wheel_y`

```she
fn Rl::mouse_wheel_y() Double
```

_Defined at [`std/raylib.she:317`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L317)_

### `Rl::pinch_delta`

```she
fn Rl::pinch_delta() Double
```

_Defined at [`std/raylib.she:318`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L318)_

### `Rl::is_gamepad_available`

```she
fn Rl::is_gamepad_available(gp: Int) Bool
```

_Defined at [`std/raylib.she:319`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L319)_

### `Rl::is_gamepad_button_pressed`

```she
fn Rl::is_gamepad_button_pressed(gp: Int, btn: Int) Bool
```

_Defined at [`std/raylib.she:320`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L320)_

### `Rl::is_gamepad_button_down`

```she
fn Rl::is_gamepad_button_down(gp: Int, btn: Int) Bool
```

_Defined at [`std/raylib.she:321`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L321)_

### `Rl::gamepad_axis`

```she
fn Rl::gamepad_axis(gp: Int, axis: Int) Double
```

_Defined at [`std/raylib.she:322`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L322)_

### `Rl::set_clipboard`

```she
fn Rl::set_clipboard(text: String)
```

_Defined at [`std/raylib.she:323`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L323)_

### `Rl::get_clipboard`

```she
fn Rl::get_clipboard() String
```

_Defined at [`std/raylib.she:324`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L324)_

### `Rl::init_audio`

```she
fn Rl::init_audio()
```

_Defined at [`std/raylib.she:327`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L327)_

### `Rl::close_audio`

```she
fn Rl::close_audio()
```

_Defined at [`std/raylib.she:328`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L328)_

### `Rl::is_audio_ready`

```she
fn Rl::is_audio_ready() Bool
```

_Defined at [`std/raylib.she:329`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L329)_

### `Rl::set_master_volume`

```she
fn Rl::set_master_volume(vol: Double)
```

_Defined at [`std/raylib.she:330`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L330)_

### `Rl::load_sound`

```she
fn Rl::load_sound(path: String) Int
```

_Defined at [`std/raylib.she:331`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L331)_

### `Rl::unload_sound`

```she
fn Rl::unload_sound(handle: Int)
```

_Defined at [`std/raylib.she:332`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L332)_

### `Rl::play_sound`

```she
fn Rl::play_sound(handle: Int)
```

_Defined at [`std/raylib.she:333`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L333)_

### `Rl::stop_sound`

```she
fn Rl::stop_sound(handle: Int)
```

_Defined at [`std/raylib.she:334`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L334)_

### `Rl::set_sound_volume`

```she
fn Rl::set_sound_volume(handle: Int, vol: Double)
```

_Defined at [`std/raylib.she:335`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L335)_

### `Rl::is_sound_playing`

```she
fn Rl::is_sound_playing(handle: Int) Bool
```

_Defined at [`std/raylib.she:336`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L336)_

### `Rl::load_music`

```she
fn Rl::load_music(path: String) Int
```

_Defined at [`std/raylib.she:337`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L337)_

### `Rl::unload_music`

```she
fn Rl::unload_music(handle: Int)
```

_Defined at [`std/raylib.she:338`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L338)_

### `Rl::play_music`

```she
fn Rl::play_music(handle: Int)
```

_Defined at [`std/raylib.she:339`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L339)_

### `Rl::update_music`

```she
fn Rl::update_music(handle: Int)
```

_Defined at [`std/raylib.she:340`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L340)_

### `Rl::stop_music`

```she
fn Rl::stop_music(handle: Int)
```

_Defined at [`std/raylib.she:341`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L341)_

### `Rl::pause_music`

```she
fn Rl::pause_music(handle: Int)
```

_Defined at [`std/raylib.she:342`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L342)_

### `Rl::resume_music`

```she
fn Rl::resume_music(handle: Int)
```

_Defined at [`std/raylib.she:343`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L343)_

### `Rl::set_music_volume`

```she
fn Rl::set_music_volume(handle: Int, vol: Double)
```

_Defined at [`std/raylib.she:344`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L344)_

### `Rl::disable_cursor`

```she
fn Rl::disable_cursor()
```

_Defined at [`std/raylib.she:347`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L347)_

### `Rl::enable_cursor`

```she
fn Rl::enable_cursor()
```

_Defined at [`std/raylib.she:348`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L348)_

### `Rl::begin_mode_3d`

```she
fn Rl::begin_mode_3d(px: Double, py: Double, pz: Double, tx: Double, ty: Double, tz: Double, ux: Double, uy: Double, uz: Double, fovy: Double, projection: Int)
```

_Defined at [`std/raylib.she:349`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L349)_

### `Rl::end_mode_3d`

```she
fn Rl::end_mode_3d()
```

_Defined at [`std/raylib.she:352`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L352)_

### `Rl::draw_line_3d`

```she
fn Rl::draw_line_3d(x1: Double, y1: Double, z1: Double, x2: Double, y2: Double, z2: Double, rgba: Int)
```

_Defined at [`std/raylib.she:353`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L353)_

### `Rl::draw_plane`

```she
fn Rl::draw_plane(cx: Double, cy: Double, cz: Double, sx: Double, sz: Double, rgba: Int)
```

_Defined at [`std/raylib.she:356`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L356)_

### `Rl::draw_grid`

```she
fn Rl::draw_grid(slices: Int, spacing: Double)
```

_Defined at [`std/raylib.she:359`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L359)_

### `Rl::draw_cube`

```she
fn Rl::draw_cube(x: Double, y: Double, z: Double, w: Double, h: Double, l: Double, rgba: Int)
```

_Defined at [`std/raylib.she:362`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L362)_

### `Rl::draw_cube_wires`

```she
fn Rl::draw_cube_wires(x: Double, y: Double, z: Double, w: Double, h: Double, l: Double, rgba: Int)
```

_Defined at [`std/raylib.she:365`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L365)_

### `Rl::draw_sphere`

```she
fn Rl::draw_sphere(x: Double, y: Double, z: Double, radius: Double, rgba: Int)
```

_Defined at [`std/raylib.she:368`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L368)_

### `Rl::draw_sphere_wires`

```she
fn Rl::draw_sphere_wires(x: Double, y: Double, z: Double, radius: Double, rings: Int, slices: Int, rgba: Int)
```

_Defined at [`std/raylib.she:371`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L371)_

### `Rl::draw_cylinder`

```she
fn Rl::draw_cylinder(x: Double, y: Double, z: Double, r_top: Double, r_bottom: Double, height: Double, slices: Int, rgba: Int)
```

_Defined at [`std/raylib.she:374`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L374)_

### `Rl::draw_cylinder_wires`

```she
fn Rl::draw_cylinder_wires(x: Double, y: Double, z: Double, r_top: Double, r_bottom: Double, height: Double, slices: Int, rgba: Int)
```

_Defined at [`std/raylib.she:377`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L377)_

### `Rl::load_shader_mem`

```she
fn Rl::load_shader_mem(vs: String, fs: String) Int
```

_Defined at [`std/raylib.she:382`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L382)_

### `Rl::unload_shader`

```she
fn Rl::unload_shader(handle: Int)
```

_Defined at [`std/raylib.she:383`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L383)_

### `Rl::begin_shader_mode`

```she
fn Rl::begin_shader_mode(handle: Int)
```

_Defined at [`std/raylib.she:384`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L384)_

### `Rl::end_shader_mode`

```she
fn Rl::end_shader_mode()
```

_Defined at [`std/raylib.she:385`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L385)_

### `Rl::set_shader_vec3`

```she
fn Rl::set_shader_vec3(handle: Int, name: String, x: Double, y: Double, z: Double)
```

_Defined at [`std/raylib.she:386`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L386)_

### `Rl::set_shader_float`

```she
fn Rl::set_shader_float(handle: Int, name: String, val: Double)
```

_Defined at [`std/raylib.she:387`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L387)_

### `Rl::gen_cyber_floor_tex`

```she
fn Rl::gen_cyber_floor_tex() Int
```

_Defined at [`std/raylib.she:388`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L388)_

### `Rl::gen_panel_tex`

```she
fn Rl::gen_panel_tex(base_rgba: Int, accent_rgba: Int) Int
```

_Defined at [`std/raylib.she:389`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L389)_

### `Rl::gen_crate_tex`

```she
fn Rl::gen_crate_tex() Int
```

_Defined at [`std/raylib.she:390`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L390)_

### `Rl::gen_cube_model`

```she
fn Rl::gen_cube_model(w: Double, h: Double, l: Double) Int
```

_Defined at [`std/raylib.she:391`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L391)_

### `Rl::gen_plane_model`

```she
fn Rl::gen_plane_model(w: Double, l: Double, rx: Int, rz: Int) Int
```

_Defined at [`std/raylib.she:392`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L392)_

### `Rl::gen_sphere_model`

```she
fn Rl::gen_sphere_model(r: Double, rings: Int, slices: Int) Int
```

_Defined at [`std/raylib.she:393`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L393)_

### `Rl::set_model_texture`

```she
fn Rl::set_model_texture(model_h: Int, tex_h: Int)
```

_Defined at [`std/raylib.she:394`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L394)_

### `Rl::set_model_shader`

```she
fn Rl::set_model_shader(model_h: Int, shader_h: Int)
```

_Defined at [`std/raylib.she:395`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L395)_

### `Rl::draw_model_ex`

```she
fn Rl::draw_model_ex(model_h: Int, px: Double, py: Double, pz: Double, ax: Double, ay: Double, az: Double, angle: Double, sx: Double, sy: Double, sz: Double, tint_rgba: Int)
```

_Defined at [`std/raylib.she:396`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L396)_

### `Rl::unload_model`

```she
fn Rl::unload_model(model_h: Int)
```

_Defined at [`std/raylib.she:399`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L399)_
