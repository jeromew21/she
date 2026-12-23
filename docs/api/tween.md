# `std/tween.she`

std/tween.she - Easing functions (`Ease::*`) and stateful `Tween` interpolation

```she
import "std/tween.she";
```

## Types

### `Tween` (Struct)

```she
Tween :: struct {
    from: Double,
    to: Double,
    duration: Double,
    elapsed: Double = 0.0,
    ease: fn(Double) Double = Ease::linear,
    loop: Bool = false,
    yoyo: Bool = false,
    reversed: Bool = false,
}
```

_Defined at [`std/tween.she:115`](../../std/tween.she#L115)_

## Functions

### `Tween::clamp01`

```she
fn Tween::clamp01(t: Double) Double
```

_Defined at [`std/tween.she:5`](../../std/tween.she#L5)_

### `Tween::lerp`

```she
fn Tween::lerp(a: Double, b: Double, t: Double) Double
```

_Defined at [`std/tween.she:11`](../../std/tween.she#L11)_

### `Ease::linear`

```she
fn Ease::linear(t: Double) Double
```

_Defined at [`std/tween.she:17`](../../std/tween.she#L17)_

### `Ease::smoothstep`

```she
fn Ease::smoothstep(t: Double) Double
```

_Defined at [`std/tween.she:21`](../../std/tween.she#L21)_

### `Ease::in_quad`

```she
fn Ease::in_quad(t: Double) Double
```

_Defined at [`std/tween.she:26`](../../std/tween.she#L26)_

### `Ease::out_quad`

```she
fn Ease::out_quad(t: Double) Double
```

_Defined at [`std/tween.she:31`](../../std/tween.she#L31)_

### `Ease::in_out_quad`

```she
fn Ease::in_out_quad(t: Double) Double
```

_Defined at [`std/tween.she:37`](../../std/tween.she#L37)_

### `Ease::in_cubic`

```she
fn Ease::in_cubic(t: Double) Double
```

_Defined at [`std/tween.she:46`](../../std/tween.she#L46)_

### `Ease::out_cubic`

```she
fn Ease::out_cubic(t: Double) Double
```

_Defined at [`std/tween.she:51`](../../std/tween.she#L51)_

### `Ease::in_out_cubic`

```she
fn Ease::in_out_cubic(t: Double) Double
```

_Defined at [`std/tween.she:57`](../../std/tween.she#L57)_

### `Ease::in_quart`

```she
fn Ease::in_quart(t: Double) Double
```

_Defined at [`std/tween.she:66`](../../std/tween.she#L66)_

### `Ease::out_quart`

```she
fn Ease::out_quart(t: Double) Double
```

_Defined at [`std/tween.she:71`](../../std/tween.she#L71)_

### `Ease::in_out_quart`

```she
fn Ease::in_out_quart(t: Double) Double
```

_Defined at [`std/tween.she:77`](../../std/tween.she#L77)_

### `Ease::out_back`

```she
fn Ease::out_back(t: Double) Double
```

_Defined at [`std/tween.she:86`](../../std/tween.she#L86)_

### `Ease::out_bounce`

```she
fn Ease::out_bounce(t: Double) Double
```

_Defined at [`std/tween.she:94`](../../std/tween.she#L94)_

### `Tween::new`

```she
fn Tween::new(from: Double, to: Double, duration: Double) Tween
```

_Defined at [`std/tween.she:126`](../../std/tween.she#L126)_

### `Tween::with_ease`

```she
fn Tween::with_ease(from: Double, to: Double, duration: Double, ease: fn(Double) Double) Tween
```

_Defined at [`std/tween.she:133`](../../std/tween.she#L133)_

### `Tween::progress`

```she
fn Tween::progress(tw: Tween) Double
```

_Defined at [`std/tween.she:140`](../../std/tween.she#L140)_

### `Tween::is_done`

```she
fn Tween::is_done(tw: Tween) Bool
```

_Defined at [`std/tween.she:147`](../../std/tween.she#L147)_

### `Tween::value`

```she
fn Tween::value(tw: Tween) Double
```

_Defined at [`std/tween.she:152`](../../std/tween.she#L152)_

### `Tween::update`

```she
fn Tween::update(tw: Tween, dt: Double) Double
```

_Defined at [`std/tween.she:159`](../../std/tween.she#L159)_

### `Tween::reset`

```she
fn Tween::reset(tw: Tween)
```

_Defined at [`std/tween.she:176`](../../std/tween.she#L176)_

### `Tween::set_ease`

```she
fn Tween::set_ease(tw: Tween, ease: fn(Double) Double)
```

_Defined at [`std/tween.she:181`](../../std/tween.she#L181)_
