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
- `RL_BLEND_ALPHA: const = 0;` ([L406](https://github.com/jeromew21/she/blob/main/std/raylib.she#L406))
- `RL_BLEND_ADDITIVE: const = 1;` ([L407](https://github.com/jeromew21/she/blob/main/std/raylib.she#L407))
- `RL_BLEND_MULTIPLIED: const = 2;` ([L408](https://github.com/jeromew21/she/blob/main/std/raylib.she#L408))
- `RL_BLEND_ADD_COLORS: const = 3;` ([L409](https://github.com/jeromew21/she/blob/main/std/raylib.she#L409))
- `RL_BLEND_SUBTRACT_COLORS: const = 4;` ([L410](https://github.com/jeromew21/she/blob/main/std/raylib.she#L410))
- `RL_BLEND_ALPHA_PREMULTIPLY: const = 5;` ([L411](https://github.com/jeromew21/she/blob/main/std/raylib.she#L411))
- `RL_TEXTURE_FILTER_POINT: const = 0;` ([L413](https://github.com/jeromew21/she/blob/main/std/raylib.she#L413))
- `RL_TEXTURE_FILTER_BILINEAR: const = 1;` ([L414](https://github.com/jeromew21/she/blob/main/std/raylib.she#L414))
- `RL_TEXTURE_FILTER_TRILINEAR: const = 2;` ([L415](https://github.com/jeromew21/she/blob/main/std/raylib.she#L415))
- `RL_TEXTURE_FILTER_ANISOTROPIC_4X: const = 3;` ([L416](https://github.com/jeromew21/she/blob/main/std/raylib.she#L416))
- `RL_TEXTURE_FILTER_ANISOTROPIC_8X: const = 4;` ([L417](https://github.com/jeromew21/she/blob/main/std/raylib.she#L417))
- `RL_TEXTURE_FILTER_ANISOTROPIC_16X: const = 5;` ([L418](https://github.com/jeromew21/she/blob/main/std/raylib.she#L418))
- `RL_TEXTURE_WRAP_REPEAT: const = 0;` ([L420](https://github.com/jeromew21/she/blob/main/std/raylib.she#L420))
- `RL_TEXTURE_WRAP_CLAMP: const = 1;` ([L421](https://github.com/jeromew21/she/blob/main/std/raylib.she#L421))
- `RL_TEXTURE_WRAP_MIRROR_REPEAT: const = 2;` ([L422](https://github.com/jeromew21/she/blob/main/std/raylib.she#L422))
- `RL_TEXTURE_WRAP_MIRROR_CLAMP: const = 3;` ([L423](https://github.com/jeromew21/she/blob/main/std/raylib.she#L423))
- `RL_MOUSE_CURSOR_DEFAULT: const = 0;` ([L425](https://github.com/jeromew21/she/blob/main/std/raylib.she#L425))
- `RL_MOUSE_CURSOR_ARROW: const = 1;` ([L426](https://github.com/jeromew21/she/blob/main/std/raylib.she#L426))
- `RL_MOUSE_CURSOR_IBEAM: const = 2;` ([L427](https://github.com/jeromew21/she/blob/main/std/raylib.she#L427))
- `RL_MOUSE_CURSOR_CROSSHAIR: const = 3;` ([L428](https://github.com/jeromew21/she/blob/main/std/raylib.she#L428))
- `RL_MOUSE_CURSOR_POINTING_HAND: const = 4;` ([L429](https://github.com/jeromew21/she/blob/main/std/raylib.she#L429))
- `RL_MOUSE_CURSOR_RESIZE_EW: const = 5;` ([L430](https://github.com/jeromew21/she/blob/main/std/raylib.she#L430))
- `RL_MOUSE_CURSOR_RESIZE_NS: const = 6;` ([L431](https://github.com/jeromew21/she/blob/main/std/raylib.she#L431))
- `RL_MOUSE_CURSOR_RESIZE_NWSE: const = 7;` ([L432](https://github.com/jeromew21/she/blob/main/std/raylib.she#L432))
- `RL_MOUSE_CURSOR_RESIZE_NESW: const = 8;` ([L433](https://github.com/jeromew21/she/blob/main/std/raylib.she#L433))
- `RL_MOUSE_CURSOR_RESIZE_ALL: const = 9;` ([L434](https://github.com/jeromew21/she/blob/main/std/raylib.she#L434))
- `RL_MOUSE_CURSOR_NOT_ALLOWED: const = 10;` ([L435](https://github.com/jeromew21/she/blob/main/std/raylib.she#L435))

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

### `Rl::is_window_ready`

```she
fn Rl::is_window_ready() Bool
```

_Defined at [`std/raylib.she:553`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L553)_

### `Rl::is_window_fullscreen`

```she
fn Rl::is_window_fullscreen() Bool
```

_Defined at [`std/raylib.she:554`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L554)_

### `Rl::is_window_hidden`

```she
fn Rl::is_window_hidden() Bool
```

_Defined at [`std/raylib.she:555`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L555)_

### `Rl::is_window_minimized`

```she
fn Rl::is_window_minimized() Bool
```

_Defined at [`std/raylib.she:556`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L556)_

### `Rl::is_window_maximized`

```she
fn Rl::is_window_maximized() Bool
```

_Defined at [`std/raylib.she:557`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L557)_

### `Rl::is_window_state`

```she
fn Rl::is_window_state(flag: Int) Bool
```

_Defined at [`std/raylib.she:558`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L558)_

### `Rl::set_window_state`

```she
fn Rl::set_window_state(flags: Int)
```

_Defined at [`std/raylib.she:559`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L559)_

### `Rl::clear_window_state`

```she
fn Rl::clear_window_state(flags: Int)
```

_Defined at [`std/raylib.she:560`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L560)_

### `Rl::toggle_borderless_windowed`

```she
fn Rl::toggle_borderless_windowed()
```

_Defined at [`std/raylib.she:561`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L561)_

### `Rl::maximize_window`

```she
fn Rl::maximize_window()
```

_Defined at [`std/raylib.she:562`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L562)_

### `Rl::minimize_window`

```she
fn Rl::minimize_window()
```

_Defined at [`std/raylib.she:563`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L563)_

### `Rl::restore_window`

```she
fn Rl::restore_window()
```

_Defined at [`std/raylib.she:564`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L564)_

### `Rl::set_window_monitor`

```she
fn Rl::set_window_monitor(monitor: Int)
```

_Defined at [`std/raylib.she:565`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L565)_

### `Rl::set_window_max_size`

```she
fn Rl::set_window_max_size(w: Int, h: Int)
```

_Defined at [`std/raylib.she:566`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L566)_

### `Rl::set_window_opacity`

```she
fn Rl::set_window_opacity(opacity: Double)
```

_Defined at [`std/raylib.she:567`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L567)_

### `Rl::set_window_focused`

```she
fn Rl::set_window_focused()
```

_Defined at [`std/raylib.she:568`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L568)_

### `Rl::get_monitor_count`

```she
fn Rl::get_monitor_count() Int
```

_Defined at [`std/raylib.she:569`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L569)_

### `Rl::get_current_monitor`

```she
fn Rl::get_current_monitor() Int
```

_Defined at [`std/raylib.she:570`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L570)_

### `Rl::get_monitor_width`

```she
fn Rl::get_monitor_width(monitor: Int) Int
```

_Defined at [`std/raylib.she:571`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L571)_

### `Rl::get_monitor_height`

```she
fn Rl::get_monitor_height(monitor: Int) Int
```

_Defined at [`std/raylib.she:572`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L572)_

### `Rl::get_monitor_refresh_rate`

```she
fn Rl::get_monitor_refresh_rate(monitor: Int) Int
```

_Defined at [`std/raylib.she:573`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L573)_

### `Rl::get_monitor_name`

```she
fn Rl::get_monitor_name(monitor: Int) String
```

_Defined at [`std/raylib.she:574`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L574)_

### `Rl::set_clipboard_text`

```she
fn Rl::set_clipboard_text(text: String)
```

_Defined at [`std/raylib.she:575`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L575)_

### `Rl::get_clipboard_text`

```she
fn Rl::get_clipboard_text() String
```

_Defined at [`std/raylib.she:576`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L576)_

### `Rl::enable_event_waiting`

```she
fn Rl::enable_event_waiting()
```

_Defined at [`std/raylib.she:577`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L577)_

### `Rl::disable_event_waiting`

```she
fn Rl::disable_event_waiting()
```

_Defined at [`std/raylib.she:578`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L578)_

### `Rl::take_screenshot`

```she
fn Rl::take_screenshot(file_name: String)
```

_Defined at [`std/raylib.she:579`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L579)_

### `Rl::open_url`

```she
fn Rl::open_url(url: String)
```

_Defined at [`std/raylib.she:580`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L580)_

### `Rl::is_cursor_on_screen`

```she
fn Rl::is_cursor_on_screen() Bool
```

_Defined at [`std/raylib.she:583`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L583)_

### `Rl::set_mouse_offset`

```she
fn Rl::set_mouse_offset(ox: Int, oy: Int)
```

_Defined at [`std/raylib.she:584`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L584)_

### `Rl::set_mouse_scale`

```she
fn Rl::set_mouse_scale(sx: Double, sy: Double)
```

_Defined at [`std/raylib.she:585`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L585)_

### `Rl::set_mouse_cursor`

```she
fn Rl::set_mouse_cursor(cursor: Int)
```

_Defined at [`std/raylib.she:586`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L586)_

### `Rl::get_touch_x`

```she
fn Rl::get_touch_x() Int
```

_Defined at [`std/raylib.she:587`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L587)_

### `Rl::get_touch_y`

```she
fn Rl::get_touch_y() Int
```

_Defined at [`std/raylib.she:588`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L588)_

### `Rl::get_touch_point_count`

```she
fn Rl::get_touch_point_count() Int
```

_Defined at [`std/raylib.she:589`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L589)_

### `Rl::load_render_texture`

```she
fn Rl::load_render_texture(w: Int, h: Int) Int
```

_Defined at [`std/raylib.she:592`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L592)_

### `Rl::unload_render_texture`

```she
fn Rl::unload_render_texture(handle: Int)
```

_Defined at [`std/raylib.she:593`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L593)_

### `Rl::begin_texture_mode`

```she
fn Rl::begin_texture_mode(handle: Int)
```

_Defined at [`std/raylib.she:594`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L594)_

### `Rl::end_texture_mode`

```she
fn Rl::end_texture_mode()
```

_Defined at [`std/raylib.she:595`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L595)_

### `Rl::draw_render_texture`

```she
fn Rl::draw_render_texture(handle: Int, x: Double, y: Double, tint: Int)
```

_Defined at [`std/raylib.she:596`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L596)_

### `Rl::draw_render_texture_pro`

```she
fn Rl::draw_render_texture_pro(handle: Int, sx: Double, sy: Double, sw: Double, sh: Double, dx: Double, dy: Double, dw: Double, dh: Double, ox: Double, oy: Double, rot: Double, tint: Int)
```

_Defined at [`std/raylib.she:597`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L597)_

### `Rl::begin_blend_mode`

```she
fn Rl::begin_blend_mode(mode: Int)
```

_Defined at [`std/raylib.she:600`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L600)_

### `Rl::end_blend_mode`

```she
fn Rl::end_blend_mode()
```

_Defined at [`std/raylib.she:601`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L601)_

### `Rl::draw_line_bezier`

```she
fn Rl::draw_line_bezier(x1: Double, y1: Double, x2: Double, y2: Double, thick: Double, rgba: Int)
```

_Defined at [`std/raylib.she:604`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L604)_

### `Rl::draw_circle_sector`

```she
fn Rl::draw_circle_sector(cx: Double, cy: Double, r: Double, start_ang: Double, end_ang: Double, segs: Int, rgba: Int)
```

_Defined at [`std/raylib.she:605`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L605)_

### `Rl::draw_circle_sector_lines`

```she
fn Rl::draw_circle_sector_lines(cx: Double, cy: Double, r: Double, start_ang: Double, end_ang: Double, segs: Int, rgba: Int)
```

_Defined at [`std/raylib.she:606`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L606)_

### `Rl::draw_circle_gradient`

```she
fn Rl::draw_circle_gradient(cx: Int, cy: Int, r: Double, inner_rgba: Int, outer_rgba: Int)
```

_Defined at [`std/raylib.she:607`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L607)_

### `Rl::draw_ellipse_lines`

```she
fn Rl::draw_ellipse_lines(cx: Int, cy: Int, rx: Double, ry: Double, rgba: Int)
```

_Defined at [`std/raylib.she:608`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L608)_

### `Rl::draw_ring_lines`

```she
fn Rl::draw_ring_lines(cx: Double, cy: Double, inner_r: Double, outer_r: Double, start_ang: Double, end_ang: Double, segs: Int, rgba: Int)
```

_Defined at [`std/raylib.she:609`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L609)_

### `Rl::draw_rectangle_gradient_v`

```she
fn Rl::draw_rectangle_gradient_v(x: Int, y: Int, w: Int, h: Int, top_rgba: Int, bot_rgba: Int)
```

_Defined at [`std/raylib.she:610`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L610)_

### `Rl::draw_rectangle_gradient_h`

```she
fn Rl::draw_rectangle_gradient_h(x: Int, y: Int, w: Int, h: Int, left_rgba: Int, right_rgba: Int)
```

_Defined at [`std/raylib.she:611`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L611)_

### `Rl::draw_rectangle_gradient_ex`

```she
fn Rl::draw_rectangle_gradient_ex(x: Double, y: Double, w: Double, h: Double, tl: Int, bl: Int, br: Int, tr: Int)
```

_Defined at [`std/raylib.she:612`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L612)_

### `Rl::draw_rectangle_rounded_lines_ex`

```she
fn Rl::draw_rectangle_rounded_lines_ex(x: Double, y: Double, w: Double, h: Double, roundness: Double, segs: Int, thick: Double, rgba: Int)
```

_Defined at [`std/raylib.she:613`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L613)_

### `Rl::draw_poly_lines`

```she
fn Rl::draw_poly_lines(cx: Double, cy: Double, sides: Int, r: Double, rot: Double, rgba: Int)
```

_Defined at [`std/raylib.she:614`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L614)_

### `Rl::draw_poly_lines_ex`

```she
fn Rl::draw_poly_lines_ex(cx: Double, cy: Double, sides: Int, r: Double, rot: Double, thick: Double, rgba: Int)
```

_Defined at [`std/raylib.she:615`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L615)_

### `Rl::check_collision_circle_rec`

```she
fn Rl::check_collision_circle_rec(cx: Double, cy: Double, r: Double, rx: Double, ry: Double, rw: Double, rh: Double) Bool
```

_Defined at [`std/raylib.she:618`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L618)_

### `Rl::check_collision_point_triangle`

```she
fn Rl::check_collision_point_triangle(px: Double, py: Double, x1: Double, y1: Double, x2: Double, y2: Double, x3: Double, y3: Double) Bool
```

_Defined at [`std/raylib.she:619`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L619)_

### `Rl::check_collision_spheres`

```she
fn Rl::check_collision_spheres(x1: Double, y1: Double, z1: Double, r1: Double, x2: Double, y2: Double, z2: Double, r2: Double) Bool
```

_Defined at [`std/raylib.she:620`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L620)_

### `Rl::check_collision_boxes`

```she
fn Rl::check_collision_boxes(minx1: Double, miny1: Double, minz1: Double, maxx1: Double, maxy1: Double, maxz1: Double, minx2: Double, miny2: Double, minz2: Double, maxx2: Double, maxy2: Double, maxz2: Double) Bool
```

_Defined at [`std/raylib.she:621`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L621)_

### `Rl::check_collision_box_sphere`

```she
fn Rl::check_collision_box_sphere(minx: Double, miny: Double, minz: Double, maxx: Double, maxy: Double, maxz: Double, cx: Double, cy: Double, cz: Double, r: Double) Bool
```

_Defined at [`std/raylib.she:624`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L624)_

### `Rl::draw_point_3d`

```she
fn Rl::draw_point_3d(x: Double, y: Double, z: Double, rgba: Int)
```

_Defined at [`std/raylib.she:629`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L629)_

### `Rl::draw_circle_3d`

```she
fn Rl::draw_circle_3d(cx: Double, cy: Double, cz: Double, r: Double, ax: Double, ay: Double, az: Double, ang: Double, rgba: Int)
```

_Defined at [`std/raylib.she:630`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L630)_

### `Rl::draw_triangle_3d`

```she
fn Rl::draw_triangle_3d(x1: Double, y1: Double, z1: Double, x2: Double, y2: Double, z2: Double, x3: Double, y3: Double, z3: Double, rgba: Int)
```

_Defined at [`std/raylib.she:631`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L631)_

### `Rl::draw_sphere_ex`

```she
fn Rl::draw_sphere_ex(x: Double, y: Double, z: Double, r: Double, rings: Int, slices: Int, rgba: Int)
```

_Defined at [`std/raylib.she:632`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L632)_

### `Rl::draw_cylinder_ex`

```she
fn Rl::draw_cylinder_ex(x1: Double, y1: Double, z1: Double, x2: Double, y2: Double, z2: Double, r1: Double, r2: Double, sides: Int, rgba: Int)
```

_Defined at [`std/raylib.she:633`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L633)_

### `Rl::draw_capsule`

```she
fn Rl::draw_capsule(x1: Double, y1: Double, z1: Double, x2: Double, y2: Double, z2: Double, r: Double, slices: Int, rings: Int, rgba: Int)
```

_Defined at [`std/raylib.she:634`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L634)_

### `Rl::draw_capsule_wires`

```she
fn Rl::draw_capsule_wires(x1: Double, y1: Double, z1: Double, x2: Double, y2: Double, z2: Double, r: Double, slices: Int, rings: Int, rgba: Int)
```

_Defined at [`std/raylib.she:635`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L635)_

### `Rl::draw_bounding_box`

```she
fn Rl::draw_bounding_box(minx: Double, miny: Double, minz: Double, maxx: Double, maxy: Double, maxz: Double, rgba: Int)
```

_Defined at [`std/raylib.she:636`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L636)_

### `Rl::load_model`

```she
fn Rl::load_model(path: String) Int
```

_Defined at [`std/raylib.she:637`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L637)_

### `Rl::draw_model`

```she
fn Rl::draw_model(model_h: Int, x: Double, y: Double, z: Double, scale: Double, tint: Int)
```

_Defined at [`std/raylib.she:638`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L638)_

### `Rl::draw_model_wires`

```she
fn Rl::draw_model_wires(model_h: Int, x: Double, y: Double, z: Double, scale: Double, tint: Int)
```

_Defined at [`std/raylib.she:639`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L639)_

### `Rl::gen_cylinder_model`

```she
fn Rl::gen_cylinder_model(r: Double, h: Double, slices: Int) Int
```

_Defined at [`std/raylib.she:640`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L640)_

### `Rl::gen_torus_model`

```she
fn Rl::gen_torus_model(r: Double, size: Double, rad_seg: Int, sides: Int) Int
```

_Defined at [`std/raylib.she:641`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L641)_

### `Rl::gen_cone_model`

```she
fn Rl::gen_cone_model(r: Double, h: Double, slices: Int) Int
```

_Defined at [`std/raylib.she:642`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L642)_

### `Rl::get_master_volume`

```she
fn Rl::get_master_volume() Double
```

_Defined at [`std/raylib.she:645`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L645)_

### `Rl::pause_sound`

```she
fn Rl::pause_sound(h: Int)
```

_Defined at [`std/raylib.she:646`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L646)_

### `Rl::resume_sound`

```she
fn Rl::resume_sound(h: Int)
```

_Defined at [`std/raylib.she:647`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L647)_

### `Rl::set_sound_pitch`

```she
fn Rl::set_sound_pitch(h: Int, pitch: Double)
```

_Defined at [`std/raylib.she:648`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L648)_

### `Rl::set_sound_pan`

```she
fn Rl::set_sound_pan(h: Int, pan: Double)
```

_Defined at [`std/raylib.she:649`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L649)_

### `Rl::is_music_playing`

```she
fn Rl::is_music_playing(h: Int) Bool
```

_Defined at [`std/raylib.she:650`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L650)_

### `Rl::set_music_pitch`

```she
fn Rl::set_music_pitch(h: Int, pitch: Double)
```

_Defined at [`std/raylib.she:651`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L651)_

### `Rl::set_music_pan`

```she
fn Rl::set_music_pan(h: Int, pan: Double)
```

_Defined at [`std/raylib.she:652`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L652)_

### `Rl::get_music_time_length`

```she
fn Rl::get_music_time_length(h: Int) Double
```

_Defined at [`std/raylib.she:653`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L653)_

### `Rl::get_music_time_played`

```she
fn Rl::get_music_time_played(h: Int) Double
```

_Defined at [`std/raylib.she:654`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L654)_

### `Rl::seek_music`

```she
fn Rl::seek_music(h: Int, pos: Double)
```

_Defined at [`std/raylib.she:655`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L655)_

### `Rl::get_gamepad_name`

```she
fn Rl::get_gamepad_name(gp: Int) String
```

_Defined at [`std/raylib.she:657`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L657)_

### `Rl::get_gamepad_button_pressed`

```she
fn Rl::get_gamepad_button_pressed() Int
```

_Defined at [`std/raylib.she:658`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L658)_

### `Rl::get_gamepad_axis_count`

```she
fn Rl::get_gamepad_axis_count(gp: Int) Int
```

_Defined at [`std/raylib.she:659`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L659)_

### `Rl::is_gamepad_button_released`

```she
fn Rl::is_gamepad_button_released(gp: Int, btn: Int) Bool
```

_Defined at [`std/raylib.she:660`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L660)_

### `Rl::is_gamepad_button_up`

```she
fn Rl::is_gamepad_button_up(gp: Int, btn: Int) Bool
```

_Defined at [`std/raylib.she:661`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L661)_

### `Rl::set_texture_filter`

```she
fn Rl::set_texture_filter(h: Int, filter: Int)
```

_Defined at [`std/raylib.she:663`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L663)_

### `Rl::set_texture_wrap`

```she
fn Rl::set_texture_wrap(h: Int, wrap: Int)
```

_Defined at [`std/raylib.she:664`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L664)_

### `Rl::gen_texture_mipmaps`

```she
fn Rl::gen_texture_mipmaps(h: Int)
```

_Defined at [`std/raylib.she:665`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L665)_

### `Rl::load_shader`

```she
fn Rl::load_shader(vs_path: String, fs_path: String) Int
```

_Defined at [`std/raylib.she:666`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L666)_

### `Rl::set_shader_int`

```she
fn Rl::set_shader_int(handle: Int, name: String, val: Int)
```

_Defined at [`std/raylib.she:667`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L667)_

### `Rl::set_shader_vec2`

```she
fn Rl::set_shader_vec2(handle: Int, name: String, x: Double, y: Double)
```

_Defined at [`std/raylib.she:668`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L668)_

### `Rl::set_shader_vec4`

```she
fn Rl::set_shader_vec4(handle: Int, name: String, x: Double, y: Double, z: Double, w: Double)
```

_Defined at [`std/raylib.she:669`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L669)_

### `Rl::fade`

```she
fn Rl::fade(rgba: Int, alpha: Double) Int
```

_Defined at [`std/raylib.she:672`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L672)_

### `Rl::color_alpha`

```she
fn Rl::color_alpha(rgba: Int, alpha: Double) Int
```

_Defined at [`std/raylib.she:673`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L673)_

### `Rl::color_tint`

```she
fn Rl::color_tint(rgba: Int, tint: Int) Int
```

_Defined at [`std/raylib.she:674`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L674)_

### `Rl::color_brightness`

```she
fn Rl::color_brightness(rgba: Int, factor: Double) Int
```

_Defined at [`std/raylib.she:675`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L675)_

### `Rl::color_contrast`

```she
fn Rl::color_contrast(rgba: Int, contrast: Double) Int
```

_Defined at [`std/raylib.she:676`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L676)_

### `Rl::color_from_hsv`

```she
fn Rl::color_from_hsv(h: Double, s: Double, v: Double) Int
```

_Defined at [`std/raylib.she:677`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L677)_

### `Rl::color_lerp`

```she
fn Rl::color_lerp(c1: Int, c2: Int, factor: Double) Int
```

_Defined at [`std/raylib.she:678`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L678)_

### `Rl::run_loop`

```she
fn Rl::run_loop(body: fn())
```

_Defined at [`std/raylib.she:686`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L686)_

### `Rl::is_web`

```she
fn Rl::is_web() Bool
```

_Defined at [`std/raylib.she:687`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L687)_

### `Rl::load_shader_platform`

```she
fn Rl::load_shader_platform(vs_desktop: String, fs_desktop: String, vs_web: String, fs_web: String) Int
```

_Defined at [`std/raylib.she:688`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L688)_

### `Rl::world_to_screen_x`

```she
fn Rl::world_to_screen_x(wx: Double, wy: Double, wz: Double, px: Double, py: Double, pz: Double, tx: Double, ty: Double, tz: Double, ux: Double, uy: Double, uz: Double, fovy: Double, projection: Int) Double
```

_Defined at [`std/raylib.she:694`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L694)_

### `Rl::world_to_screen_y`

```she
fn Rl::world_to_screen_y(wx: Double, wy: Double, wz: Double, px: Double, py: Double, pz: Double, tx: Double, ty: Double, tz: Double, ux: Double, uy: Double, uz: Double, fovy: Double, projection: Int) Double
```

_Defined at [`std/raylib.she:697`](https://github.com/jeromew21/she/blob/main/std/raylib.she#L697)_
