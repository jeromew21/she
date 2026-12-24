# `std/error.she`

std/error.she - Standard error interface and reusable base error types

```she
import "std/error.she";
```

## Types

### `Error` (Interface)

Structural error interface implemented by any type with `fn message(self) String`.

```she
fn parse_port(s: String) Int ! SimpleError {
    if s == "" { return Error::new("empty port"); }
    return 8080;
}
port := parse_port("") catch 80;
```

```she
Error :: interface {
    fn message(self) String;
}
```

_Defined at [`std/error.she:12`](https://github.com/jeromew21/she/blob/main/std/error.she#L12)_

### `ErrorBase` (Struct)

Reusable base fields for custom error structs via `using`.

```she
ErrorBase :: struct {
    msg: String,
    code: Int,
}
```

_Defined at [`std/error.she:17`](https://github.com/jeromew21/she/blob/main/std/error.she#L17)_

### `SimpleError` (Struct)

Simple string error wrapping `ErrorBase`.

```she
SimpleError :: struct {
    using base: ErrorBase,
}
```

_Defined at [`std/error.she:28`](https://github.com/jeromew21/she/blob/main/std/error.she#L28)_

## Functions

### `ErrorBase::message`

Returns the error message stored in `ErrorBase`.

```she
fn ErrorBase::message(e: ErrorBase) String
```

_Defined at [`std/error.she:23`](https://github.com/jeromew21/she/blob/main/std/error.she#L23)_

### `Error::new`

Creates a `SimpleError` with the given message.

```she
fn Error::new(msg: String) SimpleError
```

_Defined at [`std/error.she:33`](https://github.com/jeromew21/she/blob/main/std/error.she#L33)_

### `Error::with_code`

Creates a `SimpleError` with a message and numeric error code.

```she
fn Error::with_code(msg: String, code: Int) SimpleError
```

_Defined at [`std/error.she:40`](https://github.com/jeromew21/she/blob/main/std/error.she#L40)_
