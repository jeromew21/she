# `std/serde.she`

std/serde.she - Reflection-based binary struct serialization (`Serde`) and manual binary streams (`Codec`)

`Serde` encodes and decodes structs directly to compact binary bytes, hex strings, or files using
reflection. Like `std/json.she`, serialization is **opt-in by default**: annotate individual fields
with `@[serde]`, or place `@[serde]` on the struct for opt-out mode and exclude fields with `@[serde_skip]`.
It recursively handles `Int`, `Double`, `Bool`, `String`, enums, nested structs, and lists `[T]`.
Use `Codec` when you need explicit packet-level control or want to stream multiple values in sequence.

Automatic struct serialization (opt-out mode with `@[serde]`):

```she
import "std/serde.she";

@[serde]
Player :: struct {
    name: String,
    score: Int,
    @[serde_skip]
    session_token: String,
}

p := Player{.name = "Ada", .score = 9900, .session_token = "tmp"};
bytes := Serde::to_bytes(p);
restored := Player{.name = "", .score = 0, .session_token = ""};
restored = Serde::from_bytes(bytes, restored);
```

Manual streaming with `Codec`:

```she
import "std/serde.she";

w := Codec::writer();
w.int(42);
w.str("hello");
w.bool(true);

r := Codec::reader(w.to_bytes());
id := r.int(0);
msg := r.str("");
flag := r.bool(false);
```

```she
import "std/serde.she";
```

## Types

### `Codec` (Struct)

Low-level binary stream reader/writer (`Codec::writer` / `Codec::reader`).
Use `Codec` for manual packet-level encoding or streaming multiple values; use `Serde` for one-shot struct serialization.

```she
w := Codec::writer();
w.int(42);
w.str("hello");
r := Codec::reader(w.to_bytes());
n := r.int(0);
s := r.str("");
```

```she
Codec :: struct {
    is_read: Bool,
    bytes: [Int],
    pos: Int,
}
```

_Defined at [`std/serde.she:59`](https://github.com/jeromew21/she/blob/main/std/serde.she#L59)_

## Functions

### `Codec::writer`

Creates a new binary writer `Codec`.

```she
fn Codec::writer() Codec
```

_Defined at [`std/serde.she:68`](https://github.com/jeromew21/she/blob/main/std/serde.she#L68)_

### `Codec::reader`

Creates a new binary reader `Codec` over raw byte values (`0..255`).

```she
fn Codec::reader(bs: [Int]) Codec
```

_Defined at [`std/serde.she:78`](https://github.com/jeromew21/she/blob/main/std/serde.she#L78)_

### `Codec::reader_hex`

Creates a new binary reader `Codec` from a hex-encoded byte string.

```she
fn Codec::reader_hex(hex: String) Codec
```

_Defined at [`std/serde.she:100`](https://github.com/jeromew21/she/blob/main/std/serde.she#L100)_

### `Codec::int`

```she
fn Codec::int(c: Codec, val: Int) Int
```

_Defined at [`std/serde.she:170`](https://github.com/jeromew21/she/blob/main/std/serde.she#L170)_

### `Codec::double`

```she
fn Codec::double(c: Codec, val: Double) Double
```

_Defined at [`std/serde.she:178`](https://github.com/jeromew21/she/blob/main/std/serde.she#L178)_

### `Codec::bool`

```she
fn Codec::bool(c: Codec, val: Bool) Bool
```

_Defined at [`std/serde.she:186`](https://github.com/jeromew21/she/blob/main/std/serde.she#L186)_

### `Codec::str`

```she
fn Codec::str(c: Codec, val: String) String
```

_Defined at [`std/serde.she:194`](https://github.com/jeromew21/she/blob/main/std/serde.she#L194)_

### `Codec::int_list`

```she
fn Codec::int_list(c: Codec, val: [Int]) [Int]
```

_Defined at [`std/serde.she:202`](https://github.com/jeromew21/she/blob/main/std/serde.she#L202)_

### `Codec::str_list`

```she
fn Codec::str_list(c: Codec, val: [String]) [String]
```

_Defined at [`std/serde.she:224`](https://github.com/jeromew21/she/blob/main/std/serde.she#L224)_

### `Codec::to_bytes`

```she
fn Codec::to_bytes(c: Codec) [Int]
```

_Defined at [`std/serde.she:248`](https://github.com/jeromew21/she/blob/main/std/serde.she#L248)_

### `Codec::to_hex`

```she
fn Codec::to_hex(c: Codec) String
```

_Defined at [`std/serde.she:252`](https://github.com/jeromew21/she/blob/main/std/serde.she#L252)_

### `Codec::write_struct[T]`

```she
fn Codec::write_struct[T](c: Codec, obj: T)
```

_Defined at [`std/serde.she:267`](https://github.com/jeromew21/she/blob/main/std/serde.she#L267)_

### `Codec::read_struct[T]`

```she
fn Codec::read_struct[T](c: Codec, obj: T) T
```

_Defined at [`std/serde.she:271`](https://github.com/jeromew21/she/blob/main/std/serde.she#L271)_

### `Serde::to_bytes[T]`

Serializes a struct `obj` into a byte list using opt-in reflection
(`@[serde]` on fields, or `@[serde]` on the struct with `@[serde_skip]` to exclude fields).

```she
bytes := Serde::to_bytes(player);
restored := Serde::from_bytes(bytes, empty_player);
```

```she
fn Serde::to_bytes[T](obj: T) [Int]
```

_Defined at [`std/serde.she:285`](https://github.com/jeromew21/she/blob/main/std/serde.she#L285)_

### `Serde::from_bytes[T]`

```she
fn Serde::from_bytes[T](bytes: [Int], obj: T) T
```

_Defined at [`std/serde.she:291`](https://github.com/jeromew21/she/blob/main/std/serde.she#L291)_

### `Serde::to_hex[T]`

```she
fn Serde::to_hex[T](obj: T) String
```

_Defined at [`std/serde.she:296`](https://github.com/jeromew21/she/blob/main/std/serde.she#L296)_

### `Serde::from_hex[T]`

```she
fn Serde::from_hex[T](hex: String, obj: T) T
```

_Defined at [`std/serde.she:302`](https://github.com/jeromew21/she/blob/main/std/serde.she#L302)_

### `Serde::to_file[T]`

Serializes `obj` as binary and writes it to `path`, returning an `Error` on failure.

```she
fn Serde::to_file[T](path: String, obj: T) ! Error
```

_Defined at [`std/serde.she:308`](https://github.com/jeromew21/she/blob/main/std/serde.she#L308)_

### `Serde::from_file[T]`

Reads binary bytes from `path` and deserializes them into `obj`, returning an `Error` on failure.

```she
fn Serde::from_file[T](path: String, obj: T) T ! Error
```

_Defined at [`std/serde.she:314`](https://github.com/jeromew21/she/blob/main/std/serde.she#L314)_
