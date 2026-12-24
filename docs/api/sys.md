# `std/sys.she`

std/sys.she - Garbage collector and structural hashing utilities

```she
import "std/sys.she";
```

## Functions

### `Gc::collect`

Triggers an immediate mark-and-sweep garbage collection cycle.

```she
fn Gc::collect()
```

_Defined at [`std/sys.she:4`](https://github.com/jeromew21/she/blob/main/std/sys.she#L4)_

### `Gc::count`

Returns the number of live GC-managed allocations.

```she
fn Gc::count() Int
```

_Defined at [`std/sys.she:9`](https://github.com/jeromew21/she/blob/main/std/sys.she#L9)_

### `Hash::of[T]`

Computes a structural 64-bit hash for any value `val`.

```she
import "std/sys.she";

Point :: struct { x: Int, y: Int }
h := Hash::of(Point { .x = 1, .y = 2 });
```

```she
fn Hash::of[T](val: T) Int
```

_Defined at [`std/sys.she:21`](https://github.com/jeromew21/she/blob/main/std/sys.she#L21)_
