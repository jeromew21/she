# `std/error.she`

std/error.she - Standard error interface and reusable base error types

```she
import "std/error.she";
```

## Types

### `Error` (Interface)

Structural error interface implemented by any type with `fn message(self) String`.

```she
Error :: interface {
    fn message(self) String;
}
```

_Defined at [`std/error.she:4`](../../std/error.she#L4)_

### `ErrorBase` (Struct)

Reusable base fields for custom error structs via `using`.

```she
ErrorBase :: struct {
    msg: String,
    code: Int,
}
```

_Defined at [`std/error.she:9`](../../std/error.she#L9)_

### `SimpleError` (Struct)

Simple string error wrapping `ErrorBase`.

```she
SimpleError :: struct {
    using base: ErrorBase,
}
```

_Defined at [`std/error.she:20`](../../std/error.she#L20)_

## Functions

### `ErrorBase::message`

Returns the error message stored in `ErrorBase`.

```she
fn ErrorBase::message(e: ErrorBase) String
```

_Defined at [`std/error.she:15`](../../std/error.she#L15)_

### `Error::new`

Creates a `SimpleError` with the given message.

```she
fn Error::new(msg: String) SimpleError
```

_Defined at [`std/error.she:25`](../../std/error.she#L25)_

### `Error::with_code`

Creates a `SimpleError` with a message and numeric error code.

```she
fn Error::with_code(msg: String, code: Int) SimpleError
```

_Defined at [`std/error.she:32`](../../std/error.she#L32)_
