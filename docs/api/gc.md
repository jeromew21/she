# `std/gc.she`

std/gc.she - Garbage collector control and diagnostics

```she
import "std/gc.she";
```

## Functions

### `Gc::collect`

Triggers an immediate mark-and-sweep garbage collection cycle.

```she
import "std/gc.she";

Gc::collect();
println(Gc::count());
```

```she
fn Gc::collect()
```

_Defined at [`std/gc.she:11`](https://github.com/jeromew21/she/blob/main/std/gc.she#L11)_

### `Gc::count`

Returns the number of live GC-managed allocations.

```she
fn Gc::count() Int
```

_Defined at [`std/gc.she:16`](https://github.com/jeromew21/she/blob/main/std/gc.she#L16)_
