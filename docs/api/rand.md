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

_Defined at [`std/rand.she:5`](../../std/rand.she#L5)_

## Functions

### `rand_lshr`

```she
fn rand_lshr(x: Int, k: Int) Int
```

_Defined at [`std/rand.she:9`](../../std/rand.she#L9)_

### `Rand::seed`

Seeds the PRNG deterministically using SplitMix64 bit-mixing.

```she
fn Rand::seed(s: Int)
```

_Defined at [`std/rand.she:17`](../../std/rand.she#L17)_

### `Rand::seed_time`

Seeds the PRNG from the current millisecond clock.

```she
fn Rand::seed_time()
```

_Defined at [`std/rand.she:30`](../../std/rand.she#L30)_

### `Rand::next_int`

Returns a uniformly distributed non-negative 63-bit integer.

```she
fn Rand::next_int() Int
```

_Defined at [`std/rand.she:35`](../../std/rand.she#L35)_

### `Rand::range`

Returns an unbiased random integer in `[lo, hi)`.

```she
fn Rand::range(lo: Int, hi: Int) Int
```

_Defined at [`std/rand.she:48`](../../std/rand.she#L48)_

### `Rand::float`

Returns a uniform `Double` in `[0.0, 1.0)`.

```she
fn Rand::float() Double
```

_Defined at [`std/rand.she:62`](../../std/rand.she#L62)_

### `Rand::range_f`

Returns a uniform `Double` in `[lo, hi)`.

```she
fn Rand::range_f(lo: Double, hi: Double) Double
```

_Defined at [`std/rand.she:68`](../../std/rand.she#L68)_

### `Rand::chance`

Returns `true` with `percent`% probability (`0..100`).

```she
fn Rand::chance(percent: Int) Bool
```

_Defined at [`std/rand.she:74`](../../std/rand.she#L74)_
