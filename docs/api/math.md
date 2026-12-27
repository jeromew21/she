# `std/math.she`

std/math.she - Mathematical constants, integer/float helpers, and trig bindings

```she
import "std/math.she";
```

## Types

### `Math` (Struct)

Math namespace for numeric and trigonometric utilities.

```she
Math :: struct {}
```

_Defined at [`std/math.she:4`](https://github.com/jeromew21/she/blob/main/std/math.she#L4)_

## Constants

- `PI: const = 3.141592653589793;` — Archimedes' constant pi (3.141592653589793). ([L7](https://github.com/jeromew21/she/blob/main/std/math.she#L7))
- `TAU: const = 6.283185307179586;` — Circle constant tau = 2 * pi (6.283185307179586). ([L9](https://github.com/jeromew21/she/blob/main/std/math.she#L9))
- `E: const = 2.718281828459045;` — Euler's number e (2.718281828459045). ([L11](https://github.com/jeromew21/she/blob/main/std/math.she#L11))

## Functions

### `Math::abs`

Returns the absolute value of an integer.

```she
fn Math::abs(x: Int) Int
```

_Defined at [`std/math.she:14`](https://github.com/jeromew21/she/blob/main/std/math.she#L14)_

### `Math::abs_f`

Returns the absolute value of a `Double`.

```she
fn Math::abs_f(x: Double) Double
```

_Defined at [`std/math.she:20`](https://github.com/jeromew21/she/blob/main/std/math.she#L20)_

### `Math::min`

Returns the smaller of two integers.

```she
fn Math::min(a: Int, b: Int) Int
```

_Defined at [`std/math.she:26`](https://github.com/jeromew21/she/blob/main/std/math.she#L26)_

### `Math::max`

Returns the larger of two integers.

```she
fn Math::max(a: Int, b: Int) Int
```

_Defined at [`std/math.she:32`](https://github.com/jeromew21/she/blob/main/std/math.she#L32)_

### `Math::clamp`

Clamps an integer `x` into `[lo, hi]`.

```she
fn Math::clamp(x: Int, lo: Int, hi: Int) Int
```

_Defined at [`std/math.she:38`](https://github.com/jeromew21/she/blob/main/std/math.she#L38)_

### `Math::min_f`

Returns the smaller of two `Double` values.

```she
fn Math::min_f(a: Double, b: Double) Double
```

_Defined at [`std/math.she:45`](https://github.com/jeromew21/she/blob/main/std/math.she#L45)_

### `Math::max_f`

Returns the larger of two `Double` values.

```she
fn Math::max_f(a: Double, b: Double) Double
```

_Defined at [`std/math.she:51`](https://github.com/jeromew21/she/blob/main/std/math.she#L51)_

### `Math::clamp_f`

Clamps a `Double` `x` into `[lo, hi]`.

```she
fn Math::clamp_f(x: Double, lo: Double, hi: Double) Double
```

_Defined at [`std/math.she:57`](https://github.com/jeromew21/she/blob/main/std/math.she#L57)_

### `Math::sign`

Returns `-1`, `0`, or `1` indicating the sign of `x`.

```she
fn Math::sign(x: Int) Int
```

_Defined at [`std/math.she:64`](https://github.com/jeromew21/she/blob/main/std/math.she#L64)_

### `Math::sign_f`

Returns `-1.0`, `0.0`, or `1.0` indicating the sign of `x`.

```she
fn Math::sign_f(x: Double) Double
```

_Defined at [`std/math.she:71`](https://github.com/jeromew21/she/blob/main/std/math.she#L71)_

### `Math::pow`

Raises integer `base` to non-negative integer `exp` (returns `0` for `exp < 0`).

```she
fn Math::pow(base: Int, exp: Int) Int
```

_Defined at [`std/math.she:78`](https://github.com/jeromew21/she/blob/main/std/math.she#L78)_

### `Math::gcd`

Returns the greatest common divisor of `a` and `b`.

```she
fn Math::gcd(a: Int, b: Int) Int
```

_Defined at [`std/math.she:95`](https://github.com/jeromew21/she/blob/main/std/math.she#L95)_

### `Math::lcm`

Returns the least common multiple of `a` and `b`.

```she
fn Math::lcm(a: Int, b: Int) Int
```

_Defined at [`std/math.she:107`](https://github.com/jeromew21/she/blob/main/std/math.she#L107)_

### `Math::is_even`

Returns `true` if `n` is even.

```she
fn Math::is_even(n: Int) Bool
```

_Defined at [`std/math.she:113`](https://github.com/jeromew21/she/blob/main/std/math.she#L113)_

### `Math::is_odd`

Returns `true` if `n` is odd.

```she
fn Math::is_odd(n: Int) Bool
```

_Defined at [`std/math.she:118`](https://github.com/jeromew21/she/blob/main/std/math.she#L118)_

### `Math::lerp`

Linearly interpolates between `a` and `b` by factor `t`.

```she
fn Math::lerp(a: Double, b: Double, t: Double) Double
```

_Defined at [`std/math.she:123`](https://github.com/jeromew21/she/blob/main/std/math.she#L123)_

### `Math::sin`

Returns the sine of `x` (radians).

```she
fn Math::sin(x: Double) Double
```

_Defined at [`std/math.she:143`](https://github.com/jeromew21/she/blob/main/std/math.she#L143)_

### `Math::cos`

Returns the cosine of `x` (radians).

```she
fn Math::cos(x: Double) Double
```

_Defined at [`std/math.she:145`](https://github.com/jeromew21/she/blob/main/std/math.she#L145)_

### `Math::tan`

Returns the tangent of `x` (radians).

```she
fn Math::tan(x: Double) Double
```

_Defined at [`std/math.she:147`](https://github.com/jeromew21/she/blob/main/std/math.she#L147)_

### `Math::asin`

Returns the arc sine of `x` in radians.

```she
fn Math::asin(x: Double) Double
```

_Defined at [`std/math.she:149`](https://github.com/jeromew21/she/blob/main/std/math.she#L149)_

### `Math::acos`

Returns the arc cosine of `x` in radians.

```she
fn Math::acos(x: Double) Double
```

_Defined at [`std/math.she:151`](https://github.com/jeromew21/she/blob/main/std/math.she#L151)_

### `Math::atan`

Returns the arc tangent of `x` in radians.

```she
fn Math::atan(x: Double) Double
```

_Defined at [`std/math.she:153`](https://github.com/jeromew21/she/blob/main/std/math.she#L153)_

### `Math::atan2`

Returns the arc tangent of `y / x` using signs to determine quadrant.

```she
fn Math::atan2(y: Double, x: Double) Double
```

_Defined at [`std/math.she:155`](https://github.com/jeromew21/she/blob/main/std/math.she#L155)_

### `Math::sqrt`

Returns the square root of `x`.

```she
fn Math::sqrt(x: Double) Double
```

_Defined at [`std/math.she:157`](https://github.com/jeromew21/she/blob/main/std/math.she#L157)_

### `Math::pow_f`

Raises `Double` `x` to the power `y`.

```she
fn Math::pow_f(x: Double, y: Double) Double
```

_Defined at [`std/math.she:159`](https://github.com/jeromew21/she/blob/main/std/math.she#L159)_

### `Math::floor`

Rounds `x` down to the nearest integer `Double`.

```she
fn Math::floor(x: Double) Double
```

_Defined at [`std/math.she:161`](https://github.com/jeromew21/she/blob/main/std/math.she#L161)_

### `Math::ceil`

Rounds `x` up to the nearest integer `Double`.

```she
fn Math::ceil(x: Double) Double
```

_Defined at [`std/math.she:163`](https://github.com/jeromew21/she/blob/main/std/math.she#L163)_

### `Math::round`

Rounds `x` to the nearest integer `Double`.

```she
fn Math::round(x: Double) Double
```

_Defined at [`std/math.she:165`](https://github.com/jeromew21/she/blob/main/std/math.she#L165)_

### `Math::lround`

Rounds `x` to the nearest `Int`.

```she
fn Math::lround(x: Double) Int
```

_Defined at [`std/math.she:167`](https://github.com/jeromew21/she/blob/main/std/math.she#L167)_

### `Math::fmod`

Returns the floating-point remainder of `x / y`.

```she
fn Math::fmod(x: Double, y: Double) Double
```

_Defined at [`std/math.she:169`](https://github.com/jeromew21/she/blob/main/std/math.she#L169)_
