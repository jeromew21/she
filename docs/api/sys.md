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

_Defined at [`std/sys.she:4`](../../std/sys.she#L4)_

### `Gc::count`

Returns the number of live GC-managed allocations.

```she
fn Gc::count() Int
```

_Defined at [`std/sys.she:9`](../../std/sys.she#L9)_

### `Hash::of[T]`

Computes a structural 64-bit hash for any value `val`.

```she
fn Hash::of[T](val: T) Int
```

_Defined at [`std/sys.she:14`](../../std/sys.she#L14)_
