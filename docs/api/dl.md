# `std/dl.she`

std/dl.she - Dynamic shared library loading (`dlopen` / `dlsym` / `dlclose`) for plugins and hot reloading

```she
import "std/dl.she";
```

## Types

### `Dl` (Struct)

Handle to a dynamically loaded shared library (`.dylib` / `.so` / `.dll`).

```she
Dl :: struct {
    handle: Int,
}
```

_Defined at [`std/dl.she:10`](https://github.com/jeromew21/she/blob/main/std/dl.she#L10)_

## Functions

### `Dl::open`

Opens the shared library at `path` and returns a `Dl` handle, or an `Error` if loading fails.

```she
fn Dl::open(path: String) Dl ! Error
```

_Defined at [`std/dl.she:15`](https://github.com/jeromew21/she/blob/main/std/dl.she#L15)_

### `Dl::sym`

Looks up exported symbol `name` in `lib`, returning its address or `0` if not found.

```she
fn Dl::sym(lib: Dl, name: String) Int
```

_Defined at [`std/dl.she:27`](https://github.com/jeromew21/she/blob/main/std/dl.she#L27)_

### `Dl::call1[T]`

Invokes a 1-argument exported function at `fn_addr` with `arg0`, returning its `Int` result.

```she
fn Dl::call1[T](fn_addr: Int, arg0: T) Int
```

_Defined at [`std/dl.she:32`](https://github.com/jeromew21/she/blob/main/std/dl.she#L32)_

### `Dl::close`

Closes the shared library handle `lib`.

```she
fn Dl::close(lib: Dl)
```

_Defined at [`std/dl.she:37`](https://github.com/jeromew21/she/blob/main/std/dl.she#L37)_
