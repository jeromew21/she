# `std/hash.she`

std/hash.she - Structural hashing utilities

```she
import "std/hash.she";
```

## Functions

### `Hash::of[T]`

Computes a structural 64-bit hash for any value `val`.

```she
import "std/hash.she";

Point :: struct { x: Int, y: Int }
p: Point = { .x = 1, .y = 2 };
h := Hash::of(p);
```

```she
fn Hash::of[T](val: T) Int
```

_Defined at [`std/hash.she:12`](https://github.com/jeromew21/she/blob/main/std/hash.she#L12)_

### `Hash::combine`

Combines two 64-bit hash values into a single mixed hash.

```she
fn Hash::combine(h1: Int, h2: Int) Int
```

_Defined at [`std/hash.she:17`](https://github.com/jeromew21/she/blob/main/std/hash.she#L17)_
