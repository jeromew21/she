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

_Defined at [`std/dl.she:15`](https://github.com/jeromew21/she/blob/main/std/dl.she#L15)_

## Functions

### `Dl::open`

Opens the shared library at `path` and returns a `Dl` handle, or an `Error` if loading fails.

```she
fn Dl::open(path: String) Dl ! Error
```

_Defined at [`std/dl.she:20`](https://github.com/jeromew21/she/blob/main/std/dl.she#L20)_

### `Dl::sym`

Looks up exported symbol `name` in `lib`, returning its address or `0` if not found.

```she
fn Dl::sym(lib: Dl, name: String) Int
```

_Defined at [`std/dl.she:32`](https://github.com/jeromew21/she/blob/main/std/dl.she#L32)_

### `Dl::call1[T]`

Invokes a 1-argument `@[export]` `she`-ABI function at `fn_addr` with `arg0`, returning its `Int` result.

```she
fn Dl::call1[T](fn_addr: Int, arg0: T) Int
```

_Defined at [`std/dl.she:37`](https://github.com/jeromew21/she/blob/main/std/dl.she#L37)_

### `Dl::call_c0`

Invokes a 0-argument `@[export_c]` / C-ABI function at `fn_addr`, returning its `Int` result.

```she
fn Dl::call_c0(fn_addr: Int) Int
```

_Defined at [`std/dl.she:42`](https://github.com/jeromew21/she/blob/main/std/dl.she#L42)_

### `Dl::call_c1`

Invokes a 1-argument `@[export_c]` / C-ABI function at `fn_addr`, returning its `Int` result.

```she
fn Dl::call_c1(fn_addr: Int, a0: Int) Int
```

_Defined at [`std/dl.she:47`](https://github.com/jeromew21/she/blob/main/std/dl.she#L47)_

### `Dl::call_c2`

Invokes a 2-argument `@[export_c]` / C-ABI function at `fn_addr`, returning its `Int` result.

```she
fn Dl::call_c2(fn_addr: Int, a0: Int, a1: Int) Int
```

_Defined at [`std/dl.she:52`](https://github.com/jeromew21/she/blob/main/std/dl.she#L52)_

### `Dl::call_c3`

Invokes a 3-argument `@[export_c]` / C-ABI function at `fn_addr`, returning its `Int` result.

```she
fn Dl::call_c3(fn_addr: Int, a0: Int, a1: Int, a2: Int) Int
```

_Defined at [`std/dl.she:57`](https://github.com/jeromew21/she/blob/main/std/dl.she#L57)_

### `Dl::call_c4`

Invokes a 4-argument `@[export_c]` / C-ABI function at `fn_addr`, returning its `Int` result.

```she
fn Dl::call_c4(fn_addr: Int, a0: Int, a1: Int, a2: Int, a3: Int) Int
```

_Defined at [`std/dl.she:62`](https://github.com/jeromew21/she/blob/main/std/dl.she#L62)_

### `Dl::close`

Closes the shared library handle `lib`.

```she
fn Dl::close(lib: Dl)
```

_Defined at [`std/dl.she:67`](https://github.com/jeromew21/she/blob/main/std/dl.she#L67)_
