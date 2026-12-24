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

_Defined at [`std/tween.she:115`](https://github.com/jeromew21/she/blob/main/std/tween.she#L115)_

## Functions

### `Tween::clamp01`

```she
fn Tween::clamp01(t: Double) Double
```

_Defined at [`std/tween.she:5`](https://github.com/jeromew21/she/blob/main/std/tween.she#L5)_

### `Tween::lerp`

```she
fn Tween::lerp(a: Double, b: Double, t: Double) Double
```

_Defined at [`std/tween.she:11`](https://github.com/jeromew21/she/blob/main/std/tween.she#L11)_

### `Ease::linear`

```she
fn Ease::linear(t: Double) Double
```

_Defined at [`std/tween.she:17`](https://github.com/jeromew21/she/blob/main/std/tween.she#L17)_

### `Ease::smoothstep`

```she
fn Ease::smoothstep(t: Double) Double
```

_Defined at [`std/tween.she:21`](https://github.com/jeromew21/she/blob/main/std/tween.she#L21)_

### `Ease::in_quad`

```she
fn Ease::in_quad(t: Double) Double
```

_Defined at [`std/tween.she:26`](https://github.com/jeromew21/she/blob/main/std/tween.she#L26)_

### `Ease::out_quad`

```she
fn Ease::out_quad(t: Double) Double
```

_Defined at [`std/tween.she:31`](https://github.com/jeromew21/she/blob/main/std/tween.she#L31)_

### `Ease::in_out_quad`

```she
fn Ease::in_out_quad(t: Double) Double
```

_Defined at [`std/tween.she:37`](https://github.com/jeromew21/she/blob/main/std/tween.she#L37)_

### `Ease::in_cubic`

```she
fn Ease::in_cubic(t: Double) Double
```

_Defined at [`std/tween.she:46`](https://github.com/jeromew21/she/blob/main/std/tween.she#L46)_

### `Ease::out_cubic`

```she
fn Ease::out_cubic(t: Double) Double
```

_Defined at [`std/tween.she:51`](https://github.com/jeromew21/she/blob/main/std/tween.she#L51)_

### `Ease::in_out_cubic`

```she
fn Ease::in_out_cubic(t: Double) Double
```

_Defined at [`std/tween.she:57`](https://github.com/jeromew21/she/blob/main/std/tween.she#L57)_

### `Ease::in_quart`

```she
fn Ease::in_quart(t: Double) Double
```

_Defined at [`std/tween.she:66`](https://github.com/jeromew21/she/blob/main/std/tween.she#L66)_

### `Ease::out_quart`

```she
fn Ease::out_quart(t: Double) Double
```

_Defined at [`std/tween.she:71`](https://github.com/jeromew21/she/blob/main/std/tween.she#L71)_

### `Ease::in_out_quart`

```she
fn Ease::in_out_quart(t: Double) Double
```

_Defined at [`std/tween.she:77`](https://github.com/jeromew21/she/blob/main/std/tween.she#L77)_

### `Ease::out_back`

```she
fn Ease::out_back(t: Double) Double
```

_Defined at [`std/tween.she:86`](https://github.com/jeromew21/she/blob/main/std/tween.she#L86)_

### `Ease::out_bounce`

```she
fn Ease::out_bounce(t: Double) Double
```

_Defined at [`std/tween.she:94`](https://github.com/jeromew21/she/blob/main/std/tween.she#L94)_

### `Tween::new`

```she
fn Tween::new(from: Double, to: Double, duration: Double) Tween
```

_Defined at [`std/tween.she:126`](https://github.com/jeromew21/she/blob/main/std/tween.she#L126)_

### `Tween::with_ease`

Creates a `Tween` from `from` to `to` over `duration` seconds using an easing function.

```she
import "std/tween.she";

tw := Tween::with_ease(0.0, 100.0, 1.0, Ease::out_cubic);
mid := tw.update(0.5); // interpolated value at t = 0.5s
```

```she
fn Tween::with_ease(from: Double, to: Double, duration: Double, ease: fn(Double) Double) Tween
```

_Defined at [`std/tween.she:141`](https://github.com/jeromew21/she/blob/main/std/tween.she#L141)_

### `Tween::progress`

```she
fn Tween::progress(tw: Tween) Double
```

_Defined at [`std/tween.she:148`](https://github.com/jeromew21/she/blob/main/std/tween.she#L148)_

### `Tween::is_done`

```she
fn Tween::is_done(tw: Tween) Bool
```

_Defined at [`std/tween.she:155`](https://github.com/jeromew21/she/blob/main/std/tween.she#L155)_

### `Tween::value`

```she
fn Tween::value(tw: Tween) Double
```

_Defined at [`std/tween.she:160`](https://github.com/jeromew21/she/blob/main/std/tween.she#L160)_

### `Tween::update`

```she
fn Tween::update(tw: Tween, dt: Double) Double
```

_Defined at [`std/tween.she:167`](https://github.com/jeromew21/she/blob/main/std/tween.she#L167)_

### `Tween::reset`

```she
fn Tween::reset(tw: Tween)
```

_Defined at [`std/tween.she:184`](https://github.com/jeromew21/she/blob/main/std/tween.she#L184)_

### `Tween::set_ease`

```she
fn Tween::set_ease(tw: Tween, ease: fn(Double) Double)
```

_Defined at [`std/tween.she:189`](https://github.com/jeromew21/she/blob/main/std/tween.she#L189)_
