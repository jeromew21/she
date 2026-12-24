# `std/serde.she`

std/serde.she - Standalone reflection-based binary serialization (`Codec` & `Serde`) Completely decoupled from JSON (`std/json.she`).

```she
import "std/serde.she";
```

## Types

### `Codec` (Struct)

Low-level binary stream reader/writer (`Codec::writer` / `Codec::reader`).
Use `Codec` for manual packet-level encoding or streaming multiple values; use `Serde` for one-shot struct serialization.

```she
w := Codec::writer();
w.i64(42);
w.str("hello");
r := Codec::reader(w.to_bytes());
n := r.i64();
s := r.str();
```

```she
Codec :: struct {
    is_read: Bool,
    bytes: [Int],
    pos: Int,
}
```

_Defined at [`std/serde.she:19`](https://github.com/jeromew21/she/blob/main/std/serde.she#L19)_

## Functions

### `Codec::writer`

Creates a new binary writer `Codec`.

```she
fn Codec::writer() Codec
```

_Defined at [`std/serde.she:28`](https://github.com/jeromew21/she/blob/main/std/serde.she#L28)_

### `Codec::reader`

Creates a new binary reader `Codec` over raw byte values (`0..255`).

```she
fn Codec::reader(bs: [Int]) Codec
```

_Defined at [`std/serde.she:38`](https://github.com/jeromew21/she/blob/main/std/serde.she#L38)_

### `Codec::reader_hex`

Creates a new binary reader `Codec` from a hex-encoded byte string.

```she
fn Codec::reader_hex(hex: String) Codec
```

_Defined at [`std/serde.she:60`](https://github.com/jeromew21/she/blob/main/std/serde.she#L60)_

### `Codec::int`

```she
fn Codec::int(c: Codec, val: Int) Int
```

_Defined at [`std/serde.she:139`](https://github.com/jeromew21/she/blob/main/std/serde.she#L139)_

### `Codec::double`

```she
fn Codec::double(c: Codec, val: Double) Double
```

_Defined at [`std/serde.she:147`](https://github.com/jeromew21/she/blob/main/std/serde.she#L147)_

### `Codec::bool`

```she
fn Codec::bool(c: Codec, val: Bool) Bool
```

_Defined at [`std/serde.she:155`](https://github.com/jeromew21/she/blob/main/std/serde.she#L155)_

### `Codec::str`

```she
fn Codec::str(c: Codec, val: String) String
```

_Defined at [`std/serde.she:163`](https://github.com/jeromew21/she/blob/main/std/serde.she#L163)_

### `Codec::int_list`

```she
fn Codec::int_list(c: Codec, val: [Int]) [Int]
```

_Defined at [`std/serde.she:171`](https://github.com/jeromew21/she/blob/main/std/serde.she#L171)_

### `Codec::str_list`

```she
fn Codec::str_list(c: Codec, val: [String]) [String]
```

_Defined at [`std/serde.she:185`](https://github.com/jeromew21/she/blob/main/std/serde.she#L185)_

### `Codec::to_bytes`

```she
fn Codec::to_bytes(c: Codec) [Int]
```

_Defined at [`std/serde.she:201`](https://github.com/jeromew21/she/blob/main/std/serde.she#L201)_

### `Codec::to_hex`

```she
fn Codec::to_hex(c: Codec) String
```

_Defined at [`std/serde.she:205`](https://github.com/jeromew21/she/blob/main/std/serde.she#L205)_

### `Codec::write_struct[T]`

```she
fn Codec::write_struct[T](c: Codec, obj: T)
```

_Defined at [`std/serde.she:219`](https://github.com/jeromew21/she/blob/main/std/serde.she#L219)_

### `Codec::read_struct[T]`

```she
fn Codec::read_struct[T](c: Codec, obj: T) T
```

_Defined at [`std/serde.she:223`](https://github.com/jeromew21/she/blob/main/std/serde.she#L223)_

### `Serde::to_bytes[T]`

Serializes a struct `obj` into a byte list using reflection (skips `@[serde_skip]` / `@[serde = "-"]` fields).

```she
bytes := Serde::to_bytes(player);
restored := Serde::from_bytes(bytes, empty_player);
```

```she
fn Serde::to_bytes[T](obj: T) [Int]
```

_Defined at [`std/serde.she:236`](https://github.com/jeromew21/she/blob/main/std/serde.she#L236)_

### `Serde::from_bytes[T]`

```she
fn Serde::from_bytes[T](bytes: [Int], obj: T) T
```

_Defined at [`std/serde.she:242`](https://github.com/jeromew21/she/blob/main/std/serde.she#L242)_

### `Serde::to_hex[T]`

```she
fn Serde::to_hex[T](obj: T) String
```

_Defined at [`std/serde.she:247`](https://github.com/jeromew21/she/blob/main/std/serde.she#L247)_

### `Serde::from_hex[T]`

```she
fn Serde::from_hex[T](hex: String, obj: T) T
```

_Defined at [`std/serde.she:253`](https://github.com/jeromew21/she/blob/main/std/serde.she#L253)_

### `Serde::to_file[T]`

Serializes `obj` as binary and writes it to `path`, returning an `Error` on failure.

```she
fn Serde::to_file[T](path: String, obj: T) ! Error
```

_Defined at [`std/serde.she:259`](https://github.com/jeromew21/she/blob/main/std/serde.she#L259)_

### `Serde::from_file[T]`

Reads binary bytes from `path` and deserializes them into `obj`, returning an `Error` on failure.

```she
fn Serde::from_file[T](path: String, obj: T) ! Error
```

_Defined at [`std/serde.she:265`](https://github.com/jeromew21/she/blob/main/std/serde.she#L265)_
