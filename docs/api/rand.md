# `std/rand.she`

std/rand.she - SplitMix64-seeded xorshift64* PRNG

```she
import "std/rand.she";
```

## Types

### `Rand` (Struct)

Pseudo-random number generator namespace.

```she
Rand :: struct {}
```

_Defined at [`std/rand.she:5`](https://github.com/jeromew21/she/blob/main/std/rand.she#L5)_

## Functions

### `Rand::seed`

Seeds the PRNG deterministically using SplitMix64 bit-mixing.

```she
fn Rand::seed(s: Int)
```

_Defined at [`std/rand.she:17`](https://github.com/jeromew21/she/blob/main/std/rand.she#L17)_

### `Rand::seed_time`

Seeds the PRNG from the current millisecond clock.

```she
fn Rand::seed_time()
```

_Defined at [`std/rand.she:30`](https://github.com/jeromew21/she/blob/main/std/rand.she#L30)_

### `Rand::next_int`

Returns a uniformly distributed non-negative 63-bit integer.

```she
fn Rand::next_int() Int
```

_Defined at [`std/rand.she:35`](https://github.com/jeromew21/she/blob/main/std/rand.she#L35)_

### `Rand::range`

Returns an unbiased random integer in `[lo, hi)`.

```she
import "std/rand.she";

Rand::seed(42); // or Rand::seed_time()
roll := Rand::range(1, 7);
crit := Rand::chance(25); // 25% probability
```

```she
fn Rand::range(lo: Int, hi: Int) Int
```

_Defined at [`std/rand.she:56`](https://github.com/jeromew21/she/blob/main/std/rand.she#L56)_

### `Rand::float`

Returns a uniform `Double` in `[0.0, 1.0)`.

```she
fn Rand::float() Double
```

_Defined at [`std/rand.she:70`](https://github.com/jeromew21/she/blob/main/std/rand.she#L70)_

### `Rand::range_f`

Returns a uniform `Double` in `[lo, hi)`.

```she
fn Rand::range_f(lo: Double, hi: Double) Double
```

_Defined at [`std/rand.she:76`](https://github.com/jeromew21/she/blob/main/std/rand.she#L76)_

### `Rand::chance`

Returns `true` with `percent`% probability (`0..100`).

```she
fn Rand::chance(percent: Int) Bool
```

_Defined at [`std/rand.she:82`](https://github.com/jeromew21/she/blob/main/std/rand.she#L82)_
