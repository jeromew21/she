# `std/raylib.she`

std/raylib.she - Raylib graphics, 3D, audio, and input bindings (link with `examples/she_raylib.c` and `-lraylib`)

```she
import "std/raylib.she";
```

## Constants

- `RL_FLAG_WINDOW_RESIZABLE: const = 4;` ([L147](../../std/raylib.she#L147))
- `RL_FLAG_MSAA_4X_HINT: const = 32;` ([L148](../../std/raylib.she#L148))
- `RL_FLAG_VSYNC_HINT: const = 64;` ([L149](../../std/raylib.she#L149))
- `RL_FLAG_WINDOW_HIGHDPI: const = 8192;` ([L150](../../std/raylib.she#L150))
- `RL_CAMERA_PERSPECTIVE: const = 0;` ([L152](../../std/raylib.she#L152))
- `RL_CAMERA_ORTHOGRAPHIC: const = 1;` ([L153](../../std/raylib.she#L153))
- `RL_MOUSE_LEFT: const = 0;` ([L155](../../std/raylib.she#L155))
- `RL_MOUSE_RIGHT: const = 1;` ([L156](../../std/raylib.she#L156))
- `RL_MOUSE_MIDDLE: const = 2;` ([L157](../../std/raylib.she#L157))
- `RL_KEY_SPACE: const = 32;` ([L159](../../std/raylib.she#L159))
- `RL_KEY_ESCAPE: const = 256;` ([L160](../../std/raylib.she#L160))
- `RL_KEY_ENTER: const = 257;` ([L161](../../std/raylib.she#L161))
- `RL_KEY_TAB: const = 258;` ([L162](../../std/raylib.she#L162))
- `RL_KEY_BACKSPACE: const = 259;` ([L163](../../std/raylib.she#L163))
- `RL_KEY_RIGHT: const = 262;` ([L164](../../std/raylib.she#L164))
- `RL_KEY_LEFT: const = 263;` ([L165](../../std/raylib.she#L165))
- `RL_KEY_DOWN: const = 264;` ([L166](../../std/raylib.she#L166))
- `RL_KEY_UP: const = 265;` ([L167](../../std/raylib.she#L167))
- `RL_KEY_LEFT_SHIFT: const = 340;` ([L168](../../std/raylib.she#L168))
- `RL_KEY_LEFT_CONTROL: const = 341;` ([L169](../../std/raylib.she#L169))
- `RL_KEY_LEFT_ALT: const = 342;` ([L170](../../std/raylib.she#L170))
- `RL_KEY_LEFT_SUPER: const = 343;` ([L171](../../std/raylib.she#L171))
- `RL_WHITE: const = 4294967295;` ([L177](../../std/raylib.she#L177))
- `RL_BLACK: const = 4278190080;` ([L178](../../std/raylib.she#L178))
- `RL_RED: const = 4278190310;` ([L179](../../std/raylib.she#L179))
- `RL_GREEN: const = 4281460736;` ([L180](../../std/raylib.she#L180))
- `RL_BLUE: const = 4294009088;` ([L181](../../std/raylib.she#L181))
- `RL_YELLOW: const = 4278254077;` ([L182](../../std/raylib.she#L182))
- `RL_GRAY: const = 4286743170;` ([L183](../../std/raylib.she#L183))
- `RL_DARKGRAY: const = 4283453520;` ([L184](../../std/raylib.she#L184))
- `RL_LIGHTGRAY: const = 4291348680;` ([L185](../../std/raylib.she#L185))

## Functions

### `Rl::rgba`

```she
fn Rl::rgba(r: Int, g: Int, b: Int, a: Int) Int
```

_Defined at [`std/raylib.she:174`](../../std/raylib.she#L174)_

### `Rl::set_config_flags`

```she
fn Rl::set_config_flags(flags: Int)
```

_Defined at [`std/raylib.she:188`](../../std/raylib.she#L188)_

### `Rl::init_window`

```she
fn Rl::init_window(w: Int, h: Int, title: String)
```

_Defined at [`std/raylib.she:189`](../../std/raylib.she#L189)_

### `Rl::close_window`

```she
fn Rl::close_window()
```

_Defined at [`std/raylib.she:190`](../../std/raylib.she#L190)_

### `Rl::window_should_close`

```she
fn Rl::window_should_close() Bool
```

_Defined at [`std/raylib.she:191`](../../std/raylib.she#L191)_

### `Rl::set_window_title`

```she
fn Rl::set_window_title(title: String)
```

_Defined at [`std/raylib.she:192`](../../std/raylib.she#L192)_

### `Rl::set_window_size`

```she
fn Rl::set_window_size(w: Int, h: Int)
```

_Defined at [`std/raylib.she:193`](../../std/raylib.she#L193)_

### `Rl::set_window_position`

```she
fn Rl::set_window_position(x: Int, y: Int)
```

_Defined at [`std/raylib.she:194`](../../std/raylib.she#L194)_

### `Rl::set_exit_key`

```she
fn Rl::set_exit_key(key: Int)
```

_Defined at [`std/raylib.she:195`](../../std/raylib.she#L195)_

### `Rl::set_target_fps`

```she
fn Rl::set_target_fps(fps: Int)
```

_Defined at [`std/raylib.she:196`](../../std/raylib.she#L196)_

### `Rl::screen_width`

```she
fn Rl::screen_width() Int
```

_Defined at [`std/raylib.she:197`](../../std/raylib.she#L197)_

### `Rl::screen_height`

```she
fn Rl::screen_height() Int
```

_Defined at [`std/raylib.she:198`](../../std/raylib.she#L198)_

### `Rl::render_width`

```she
fn Rl::render_width() Int
```

_Defined at [`std/raylib.she:199`](../../std/raylib.she#L199)_

### `Rl::render_height`

```she
fn Rl::render_height() Int
```

_Defined at [`std/raylib.she:200`](../../std/raylib.she#L200)_

### `Rl::is_window_resized`

```she
fn Rl::is_window_resized() Bool
```

_Defined at [`std/raylib.she:201`](../../std/raylib.she#L201)_

### `Rl::is_window_focused`

```she
fn Rl::is_window_focused() Bool
```

_Defined at [`std/raylib.she:202`](../../std/raylib.she#L202)_

### `Rl::toggle_fullscreen`

```she
fn Rl::toggle_fullscreen()
```

_Defined at [`std/raylib.she:203`](../../std/raylib.she#L203)_

### `Rl::frame_time`

```she
fn Rl::frame_time() Double
```

_Defined at [`std/raylib.she:204`](../../std/raylib.she#L204)_

### `Rl::time`

```she
fn Rl::time() Double
```

_Defined at [`std/raylib.she:205`](../../std/raylib.she#L205)_

### `Rl::fps`

```she
fn Rl::fps() Int
```

_Defined at [`std/raylib.she:206`](../../std/raylib.she#L206)_

### `Rl::dpi_scale_pct`

```she
fn Rl::dpi_scale_pct() Int
```

_Defined at [`std/raylib.she:207`](../../std/raylib.she#L207)_

### `Rl::hide_cursor`

```she
fn Rl::hide_cursor()
```

_Defined at [`std/raylib.she:208`](../../std/raylib.she#L208)_

### `Rl::show_cursor`

```she
fn Rl::show_cursor()
```

_Defined at [`std/raylib.she:209`](../../std/raylib.she#L209)_

### `Rl::is_cursor_hidden`

```she
fn Rl::is_cursor_hidden() Bool
```

_Defined at [`std/raylib.she:210`](../../std/raylib.she#L210)_

### `Rl::begin_drawing`

```she
fn Rl::begin_drawing()
```

_Defined at [`std/raylib.she:213`](../../std/raylib.she#L213)_

### `Rl::end_drawing`

```she
fn Rl::end_drawing()
```

_Defined at [`std/raylib.she:214`](../../std/raylib.she#L214)_

### `Rl::clear_background`

```she
fn Rl::clear_background(rgba: Int)
```

_Defined at [`std/raylib.she:215`](../../std/raylib.she#L215)_

### `Rl::begin_scissor`

```she
fn Rl::begin_scissor(x: Int, y: Int, w: Int, h: Int)
```

_Defined at [`std/raylib.she:216`](../../std/raylib.she#L216)_

### `Rl::end_scissor`

```she
fn Rl::end_scissor()
```

_Defined at [`std/raylib.she:217`](../../std/raylib.she#L217)_

### `Rl::begin_mode_2d`

```she
fn Rl::begin_mode_2d(ox: Double, oy: Double, tx: Double, ty: Double, rot: Double, zoom: Double)
```

_Defined at [`std/raylib.she:218`](../../std/raylib.she#L218)_

### `Rl::end_mode_2d`

```she
fn Rl::end_mode_2d()
```

_Defined at [`std/raylib.she:221`](../../std/raylib.she#L221)_

### `Rl::draw_pixel`

```she
fn Rl::draw_pixel(x: Int, y: Int, rgba: Int)
```

_Defined at [`std/raylib.she:224`](../../std/raylib.she#L224)_

### `Rl::draw_line`

```she
fn Rl::draw_line(x1: Int, y1: Int, x2: Int, y2: Int, rgba: Int)
```

_Defined at [`std/raylib.she:225`](../../std/raylib.she#L225)_

### `Rl::draw_line_ex`

```she
fn Rl::draw_line_ex(x1: Double, y1: Double, x2: Double, y2: Double, thick: Double, rgba: Int)
```

_Defined at [`std/raylib.she:226`](../../std/raylib.she#L226)_

### `Rl::draw_circle`

```she
fn Rl::draw_circle(cx: Int, cy: Int, radius: Double, rgba: Int)
```

_Defined at [`std/raylib.she:229`](../../std/raylib.she#L229)_

### `Rl::draw_circle_lines`

```she
fn Rl::draw_circle_lines(cx: Int, cy: Int, radius: Double, rgba: Int)
```

_Defined at [`std/raylib.she:230`](../../std/raylib.she#L230)_

### `Rl::draw_ring`

```she
fn Rl::draw_ring(cx: Double, cy: Double, inner_r: Double, outer_r: Double, start_a: Double, end_a: Double, segs: Int, rgba: Int)
```

_Defined at [`std/raylib.she:231`](../../std/raylib.she#L231)_

### `Rl::draw_rect`

```she
fn Rl::draw_rect(x: Int, y: Int, w: Int, h: Int, rgba: Int)
```

_Defined at [`std/raylib.she:234`](../../std/raylib.she#L234)_

### `Rl::draw_rect_lines`

```she
fn Rl::draw_rect_lines(x: Int, y: Int, w: Int, h: Int, rgba: Int)
```

_Defined at [`std/raylib.she:235`](../../std/raylib.she#L235)_

### `Rl::draw_rect_rounded`

```she
fn Rl::draw_rect_rounded(x: Double, y: Double, w: Double, h: Double, roundness: Double, segs: Int, rgba: Int)
```

_Defined at [`std/raylib.she:236`](../../std/raylib.she#L236)_

### `Rl::draw_rect_rounded_lines`

```she
fn Rl::draw_rect_rounded_lines(x: Double, y: Double, w: Double, h: Double, roundness: Double, segs: Int, rgba: Int)
```

_Defined at [`std/raylib.she:239`](../../std/raylib.she#L239)_

### `Rl::draw_triangle`

```she
fn Rl::draw_triangle(x1: Double, y1: Double, x2: Double, y2: Double, x3: Double, y3: Double, rgba: Int)
```

_Defined at [`std/raylib.she:242`](../../std/raylib.she#L242)_

### `Rl::draw_triangle_lines`

```she
fn Rl::draw_triangle_lines(x1: Double, y1: Double, x2: Double, y2: Double, x3: Double, y3: Double, rgba: Int)
```

_Defined at [`std/raylib.she:245`](../../std/raylib.she#L245)_

### `Rl::draw_poly`

```she
fn Rl::draw_poly(cx: Double, cy: Double, sides: Int, radius: Double, rot: Double, rgba: Int)
```

_Defined at [`std/raylib.she:248`](../../std/raylib.she#L248)_

### `Rl::check_collision_recs`

```she
fn Rl::check_collision_recs(x1: Double, y1: Double, w1: Double, h1: Double, x2: Double, y2: Double, w2: Double, h2: Double) Bool
```

_Defined at [`std/raylib.she:251`](../../std/raylib.she#L251)_

### `Rl::check_collision_circles`

```she
fn Rl::check_collision_circles(x1: Double, y1: Double, r1: Double, x2: Double, y2: Double, r2: Double) Bool
```

_Defined at [`std/raylib.she:254`](../../std/raylib.she#L254)_

### `Rl::check_collision_point_rec`

```she
fn Rl::check_collision_point_rec(px: Double, py: Double, x: Double, y: Double, w: Double, h: Double) Bool
```

_Defined at [`std/raylib.she:257`](../../std/raylib.she#L257)_

### `Rl::check_collision_point_circle`

```she
fn Rl::check_collision_point_circle(px: Double, py: Double, cx: Double, cy: Double, r: Double) Bool
```

_Defined at [`std/raylib.she:260`](../../std/raylib.she#L260)_

### `Rl::load_font`

```she
fn Rl::load_font(path: String, size: Int) Int
```

_Defined at [`std/raylib.she:265`](../../std/raylib.she#L265)_

### `Rl::unload_font`

```she
fn Rl::unload_font(handle: Int)
```

_Defined at [`std/raylib.she:266`](../../std/raylib.she#L266)_

### `Rl::draw_text_ex`

```she
fn Rl::draw_text_ex(handle: Int, text: String, x: Int, y: Int, size: Int, spacing: Int, rgba: Int)
```

_Defined at [`std/raylib.she:267`](../../std/raylib.she#L267)_

### `Rl::measure_text_ex`

```she
fn Rl::measure_text_ex(handle: Int, text: String, size: Int, spacing: Int) Int
```

_Defined at [`std/raylib.she:270`](../../std/raylib.she#L270)_

### `Rl::draw_text`

```she
fn Rl::draw_text(text: String, x: Int, y: Int, size: Int, rgba: Int)
```

_Defined at [`std/raylib.she:273`](../../std/raylib.she#L273)_

### `Rl::measure_text`

```she
fn Rl::measure_text(text: String, size: Int) Int
```

_Defined at [`std/raylib.she:274`](../../std/raylib.she#L274)_

### `Rl::load_texture`

```she
fn Rl::load_texture(path: String) Int
```

_Defined at [`std/raylib.she:277`](../../std/raylib.she#L277)_

### `Rl::unload_texture`

```she
fn Rl::unload_texture(handle: Int)
```

_Defined at [`std/raylib.she:278`](../../std/raylib.she#L278)_

### `Rl::texture_width`

```she
fn Rl::texture_width(handle: Int) Int
```

_Defined at [`std/raylib.she:279`](../../std/raylib.she#L279)_

### `Rl::texture_height`

```she
fn Rl::texture_height(handle: Int) Int
```

_Defined at [`std/raylib.she:280`](../../std/raylib.she#L280)_

### `Rl::draw_texture`

```she
fn Rl::draw_texture(handle: Int, x: Int, y: Int, tint: Int)
```

_Defined at [`std/raylib.she:281`](../../std/raylib.she#L281)_

### `Rl::draw_texture_pro`

```she
fn Rl::draw_texture_pro(handle: Int, sx: Double, sy: Double, sw: Double, sh: Double, dx: Double, dy: Double, dw: Double, dh: Double, ox: Double, oy: Double, rot: Double, tint: Int)
```

_Defined at [`std/raylib.she:282`](../../std/raylib.she#L282)_

### `Rl::is_key_pressed`

```she
fn Rl::is_key_pressed(key: Int) Bool
```

_Defined at [`std/raylib.she:287`](../../std/raylib.she#L287)_

### `Rl::is_key_pressed_repeat`

```she
fn Rl::is_key_pressed_repeat(key: Int) Bool
```

_Defined at [`std/raylib.she:288`](../../std/raylib.she#L288)_

### `Rl::is_key_down`

```she
fn Rl::is_key_down(key: Int) Bool
```

_Defined at [`std/raylib.she:289`](../../std/raylib.she#L289)_

### `Rl::is_key_released`

```she
fn Rl::is_key_released(key: Int) Bool
```

_Defined at [`std/raylib.she:290`](../../std/raylib.she#L290)_

### `Rl::is_key_up`

```she
fn Rl::is_key_up(key: Int) Bool
```

_Defined at [`std/raylib.she:291`](../../std/raylib.she#L291)_

### `Rl::get_key_pressed`

```she
fn Rl::get_key_pressed() Int
```

_Defined at [`std/raylib.she:292`](../../std/raylib.she#L292)_

### `Rl::get_char_pressed`

```she
fn Rl::get_char_pressed() Int
```

_Defined at [`std/raylib.she:293`](../../std/raylib.she#L293)_

### `Rl::mouse_x`

```she
fn Rl::mouse_x() Int
```

_Defined at [`std/raylib.she:294`](../../std/raylib.she#L294)_

### `Rl::mouse_y`

```she
fn Rl::mouse_y() Int
```

_Defined at [`std/raylib.she:295`](../../std/raylib.she#L295)_

### `Rl::mouse_delta_x`

```she
fn Rl::mouse_delta_x() Double
```

_Defined at [`std/raylib.she:296`](../../std/raylib.she#L296)_

### `Rl::mouse_delta_y`

```she
fn Rl::mouse_delta_y() Double
```

_Defined at [`std/raylib.she:297`](../../std/raylib.she#L297)_

### `Rl::set_mouse_position`

```she
fn Rl::set_mouse_position(x: Int, y: Int)
```

_Defined at [`std/raylib.she:298`](../../std/raylib.she#L298)_

### `Rl::is_mouse_button_pressed`

```she
fn Rl::is_mouse_button_pressed(btn: Int) Bool
```

_Defined at [`std/raylib.she:299`](../../std/raylib.she#L299)_

### `Rl::is_mouse_button_down`

```she
fn Rl::is_mouse_button_down(btn: Int) Bool
```

_Defined at [`std/raylib.she:300`](../../std/raylib.she#L300)_

### `Rl::is_mouse_button_released`

```she
fn Rl::is_mouse_button_released(btn: Int) Bool
```

_Defined at [`std/raylib.she:301`](../../std/raylib.she#L301)_

### `Rl::is_mouse_button_up`

```she
fn Rl::is_mouse_button_up(btn: Int) Bool
```

_Defined at [`std/raylib.she:302`](../../std/raylib.she#L302)_

### `Rl::mouse_wheel`

```she
fn Rl::mouse_wheel() Int
```

_Defined at [`std/raylib.she:303`](../../std/raylib.she#L303)_

### `Rl::mouse_wheel_move`

```she
fn Rl::mouse_wheel_move() Double
```

_Defined at [`std/raylib.she:304`](../../std/raylib.she#L304)_

### `Rl::is_gamepad_available`

```she
fn Rl::is_gamepad_available(gp: Int) Bool
```

_Defined at [`std/raylib.she:305`](../../std/raylib.she#L305)_

### `Rl::is_gamepad_button_pressed`

```she
fn Rl::is_gamepad_button_pressed(gp: Int, btn: Int) Bool
```

_Defined at [`std/raylib.she:306`](../../std/raylib.she#L306)_

### `Rl::is_gamepad_button_down`

```she
fn Rl::is_gamepad_button_down(gp: Int, btn: Int) Bool
```

_Defined at [`std/raylib.she:307`](../../std/raylib.she#L307)_

### `Rl::gamepad_axis`

```she
fn Rl::gamepad_axis(gp: Int, axis: Int) Double
```

_Defined at [`std/raylib.she:308`](../../std/raylib.she#L308)_

### `Rl::set_clipboard`

```she
fn Rl::set_clipboard(text: String)
```

_Defined at [`std/raylib.she:309`](../../std/raylib.she#L309)_

### `Rl::get_clipboard`

```she
fn Rl::get_clipboard() String
```

_Defined at [`std/raylib.she:310`](../../std/raylib.she#L310)_

### `Rl::init_audio`

```she
fn Rl::init_audio()
```

_Defined at [`std/raylib.she:313`](../../std/raylib.she#L313)_

### `Rl::close_audio`

```she
fn Rl::close_audio()
```

_Defined at [`std/raylib.she:314`](../../std/raylib.she#L314)_

### `Rl::is_audio_ready`

```she
fn Rl::is_audio_ready() Bool
```

_Defined at [`std/raylib.she:315`](../../std/raylib.she#L315)_

### `Rl::set_master_volume`

```she
fn Rl::set_master_volume(vol: Double)
```

_Defined at [`std/raylib.she:316`](../../std/raylib.she#L316)_

### `Rl::load_sound`

```she
fn Rl::load_sound(path: String) Int
```

_Defined at [`std/raylib.she:317`](../../std/raylib.she#L317)_

### `Rl::unload_sound`

```she
fn Rl::unload_sound(handle: Int)
```

_Defined at [`std/raylib.she:318`](../../std/raylib.she#L318)_

### `Rl::play_sound`

```she
fn Rl::play_sound(handle: Int)
```

_Defined at [`std/raylib.she:319`](../../std/raylib.she#L319)_

### `Rl::stop_sound`

```she
fn Rl::stop_sound(handle: Int)
```

_Defined at [`std/raylib.she:320`](../../std/raylib.she#L320)_

### `Rl::set_sound_volume`

```she
fn Rl::set_sound_volume(handle: Int, vol: Double)
```

_Defined at [`std/raylib.she:321`](../../std/raylib.she#L321)_

### `Rl::is_sound_playing`

```she
fn Rl::is_sound_playing(handle: Int) Bool
```

_Defined at [`std/raylib.she:322`](../../std/raylib.she#L322)_

### `Rl::load_music`

```she
fn Rl::load_music(path: String) Int
```

_Defined at [`std/raylib.she:323`](../../std/raylib.she#L323)_

### `Rl::unload_music`

```she
fn Rl::unload_music(handle: Int)
```

_Defined at [`std/raylib.she:324`](../../std/raylib.she#L324)_

### `Rl::play_music`

```she
fn Rl::play_music(handle: Int)
```

_Defined at [`std/raylib.she:325`](../../std/raylib.she#L325)_

### `Rl::update_music`

```she
fn Rl::update_music(handle: Int)
```

_Defined at [`std/raylib.she:326`](../../std/raylib.she#L326)_

### `Rl::stop_music`

```she
fn Rl::stop_music(handle: Int)
```

_Defined at [`std/raylib.she:327`](../../std/raylib.she#L327)_

### `Rl::pause_music`

```she
fn Rl::pause_music(handle: Int)
```

_Defined at [`std/raylib.she:328`](../../std/raylib.she#L328)_

### `Rl::resume_music`

```she
fn Rl::resume_music(handle: Int)
```

_Defined at [`std/raylib.she:329`](../../std/raylib.she#L329)_

### `Rl::set_music_volume`

```she
fn Rl::set_music_volume(handle: Int, vol: Double)
```

_Defined at [`std/raylib.she:330`](../../std/raylib.she#L330)_

### `Rl::disable_cursor`

```she
fn Rl::disable_cursor()
```

_Defined at [`std/raylib.she:333`](../../std/raylib.she#L333)_

### `Rl::enable_cursor`

```she
fn Rl::enable_cursor()
```

_Defined at [`std/raylib.she:334`](../../std/raylib.she#L334)_

### `Rl::begin_mode_3d`

```she
fn Rl::begin_mode_3d(px: Double, py: Double, pz: Double, tx: Double, ty: Double, tz: Double, ux: Double, uy: Double, uz: Double, fovy: Double, projection: Int)
```

_Defined at [`std/raylib.she:335`](../../std/raylib.she#L335)_

### `Rl::end_mode_3d`

```she
fn Rl::end_mode_3d()
```

_Defined at [`std/raylib.she:338`](../../std/raylib.she#L338)_

### `Rl::draw_line_3d`

```she
fn Rl::draw_line_3d(x1: Double, y1: Double, z1: Double, x2: Double, y2: Double, z2: Double, rgba: Int)
```

_Defined at [`std/raylib.she:339`](../../std/raylib.she#L339)_

### `Rl::draw_plane`

```she
fn Rl::draw_plane(cx: Double, cy: Double, cz: Double, sx: Double, sz: Double, rgba: Int)
```

_Defined at [`std/raylib.she:342`](../../std/raylib.she#L342)_

### `Rl::draw_grid`

```she
fn Rl::draw_grid(slices: Int, spacing: Double)
```

_Defined at [`std/raylib.she:345`](../../std/raylib.she#L345)_

### `Rl::draw_cube`

```she
fn Rl::draw_cube(x: Double, y: Double, z: Double, w: Double, h: Double, l: Double, rgba: Int)
```

_Defined at [`std/raylib.she:348`](../../std/raylib.she#L348)_

### `Rl::draw_cube_wires`

```she
fn Rl::draw_cube_wires(x: Double, y: Double, z: Double, w: Double, h: Double, l: Double, rgba: Int)
```

_Defined at [`std/raylib.she:351`](../../std/raylib.she#L351)_

### `Rl::draw_sphere`

```she
fn Rl::draw_sphere(x: Double, y: Double, z: Double, radius: Double, rgba: Int)
```

_Defined at [`std/raylib.she:354`](../../std/raylib.she#L354)_

### `Rl::draw_sphere_wires`

```she
fn Rl::draw_sphere_wires(x: Double, y: Double, z: Double, radius: Double, rings: Int, slices: Int, rgba: Int)
```

_Defined at [`std/raylib.she:357`](../../std/raylib.she#L357)_

### `Rl::draw_cylinder`

```she
fn Rl::draw_cylinder(x: Double, y: Double, z: Double, r_top: Double, r_bottom: Double, height: Double, slices: Int, rgba: Int)
```

_Defined at [`std/raylib.she:360`](../../std/raylib.she#L360)_

### `Rl::draw_cylinder_wires`

```she
fn Rl::draw_cylinder_wires(x: Double, y: Double, z: Double, r_top: Double, r_bottom: Double, height: Double, slices: Int, rgba: Int)
```

_Defined at [`std/raylib.she:363`](../../std/raylib.she#L363)_

### `Rl::load_shader_mem`

```she
fn Rl::load_shader_mem(vs: String, fs: String) Int
```

_Defined at [`std/raylib.she:368`](../../std/raylib.she#L368)_

### `Rl::unload_shader`

```she
fn Rl::unload_shader(handle: Int)
```

_Defined at [`std/raylib.she:369`](../../std/raylib.she#L369)_

### `Rl::begin_shader_mode`

```she
fn Rl::begin_shader_mode(handle: Int)
```

_Defined at [`std/raylib.she:370`](../../std/raylib.she#L370)_

### `Rl::end_shader_mode`

```she
fn Rl::end_shader_mode()
```

_Defined at [`std/raylib.she:371`](../../std/raylib.she#L371)_

### `Rl::set_shader_vec3`

```she
fn Rl::set_shader_vec3(handle: Int, name: String, x: Double, y: Double, z: Double)
```

_Defined at [`std/raylib.she:372`](../../std/raylib.she#L372)_

### `Rl::set_shader_float`

```she
fn Rl::set_shader_float(handle: Int, name: String, val: Double)
```

_Defined at [`std/raylib.she:373`](../../std/raylib.she#L373)_

### `Rl::gen_cyber_floor_tex`

```she
fn Rl::gen_cyber_floor_tex() Int
```

_Defined at [`std/raylib.she:374`](../../std/raylib.she#L374)_

### `Rl::gen_panel_tex`

```she
fn Rl::gen_panel_tex(base_rgba: Int, accent_rgba: Int) Int
```

_Defined at [`std/raylib.she:375`](../../std/raylib.she#L375)_

### `Rl::gen_crate_tex`

```she
fn Rl::gen_crate_tex() Int
```

_Defined at [`std/raylib.she:376`](../../std/raylib.she#L376)_

### `Rl::gen_cube_model`

```she
fn Rl::gen_cube_model(w: Double, h: Double, l: Double) Int
```

_Defined at [`std/raylib.she:377`](../../std/raylib.she#L377)_

### `Rl::gen_plane_model`

```she
fn Rl::gen_plane_model(w: Double, l: Double, rx: Int, rz: Int) Int
```

_Defined at [`std/raylib.she:378`](../../std/raylib.she#L378)_

### `Rl::gen_sphere_model`

```she
fn Rl::gen_sphere_model(r: Double, rings: Int, slices: Int) Int
```

_Defined at [`std/raylib.she:379`](../../std/raylib.she#L379)_

### `Rl::set_model_texture`

```she
fn Rl::set_model_texture(model_h: Int, tex_h: Int)
```

_Defined at [`std/raylib.she:380`](../../std/raylib.she#L380)_

### `Rl::set_model_shader`

```she
fn Rl::set_model_shader(model_h: Int, shader_h: Int)
```

_Defined at [`std/raylib.she:381`](../../std/raylib.she#L381)_

### `Rl::draw_model_ex`

```she
fn Rl::draw_model_ex(model_h: Int, px: Double, py: Double, pz: Double, ax: Double, ay: Double, az: Double, angle: Double, sx: Double, sy: Double, sz: Double, tint_rgba: Int)
```

_Defined at [`std/raylib.she:382`](../../std/raylib.she#L382)_

### `Rl::unload_model`

```she
fn Rl::unload_model(model_h: Int)
```

_Defined at [`std/raylib.she:385`](../../std/raylib.she#L385)_
