# `std/serde.she`

std/serde.she - Reflection-based JSON (`Serde`) and symmetric binary/JSON `Codec` serialization

```she
import "std/serde.she";
```

## Types

### `Codec` (Struct)

```she
Codec :: struct {
    is_read: Bool,
    is_json: Bool,
    bytes: [Int],
    pos: Int,
    obj_stack: [Map[String, Json]],
}
```

_Defined at [`std/serde.she:8`](../../std/serde.she#L8)_

## Functions

### `Codec::json_writer`

```she
fn Codec::json_writer() Codec
```

_Defined at [`std/serde.she:18`](../../std/serde.she#L18)_

### `Codec::json_reader`

```she
fn Codec::json_reader(src: String) Codec
```

_Defined at [`std/serde.she:30`](../../std/serde.she#L30)_

### `Codec::bin_writer`

```she
fn Codec::bin_writer() Codec
```

_Defined at [`std/serde.she:51`](../../std/serde.she#L51)_

### `Codec::bin_reader`

```she
fn Codec::bin_reader(bs: [Int]) Codec
```

_Defined at [`std/serde.she:62`](../../std/serde.she#L62)_

### `codec_hex_digit`

```she
fn codec_hex_digit(n: Int) String
```

_Defined at [`std/serde.she:73`](../../std/serde.she#L73)_

### `codec_hex_val`

```she
fn codec_hex_val(ch: String) Int
```

_Defined at [`std/serde.she:77`](../../std/serde.she#L77)_

### `Codec::bin_reader_hex`

```she
fn Codec::bin_reader_hex(hex: String) Codec
```

_Defined at [`std/serde.she:85`](../../std/serde.she#L85)_

### `codec_write_u8`

```she
fn codec_write_u8(c: Codec, v: Int)
```

_Defined at [`std/serde.she:100`](../../std/serde.she#L100)_

### `codec_read_u8`

```she
fn codec_read_u8(c: Codec) Int
```

_Defined at [`std/serde.she:107`](../../std/serde.she#L107)_

### `codec_write_i64`

```she
fn codec_write_i64(c: Codec, v: Int)
```

_Defined at [`std/serde.she:114`](../../std/serde.she#L114)_

### `codec_read_i64`

```she
fn codec_read_i64(c: Codec) Int
```

_Defined at [`std/serde.she:136`](../../std/serde.she#L136)_

### `codec_write_str_raw`

```she
fn codec_write_str_raw(c: Codec, s: String)
```

_Defined at [`std/serde.she:149`](../../std/serde.she#L149)_

### `codec_read_str_raw`

```she
fn codec_read_str_raw(c: Codec) String
```

_Defined at [`std/serde.she:159`](../../std/serde.she#L159)_

### `codec_cur_obj`

```she
fn codec_cur_obj(c: Codec) Map[String, Json]
```

_Defined at [`std/serde.she:173`](../../std/serde.she#L173)_

### `Codec::int`

```she
fn Codec::int(c: Codec, key: String, val: Int) Int
```

_Defined at [`std/serde.she:179`](../../std/serde.she#L179)_

### `Codec::bool`

```she
fn Codec::bool(c: Codec, key: String, val: Bool) Bool
```

_Defined at [`std/serde.she:205`](../../std/serde.she#L205)_

### `Codec::str`

```she
fn Codec::str(c: Codec, key: String, val: String) String
```

_Defined at [`std/serde.she:231`](../../std/serde.she#L231)_

### `Codec::int_list`

```she
fn Codec::int_list(c: Codec, key: String, val: [Int]) [Int]
```

_Defined at [`std/serde.she:257`](../../std/serde.she#L257)_

### `Codec::str_list`

```she
fn Codec::str_list(c: Codec, key: String, val: [String]) [String]
```

_Defined at [`std/serde.she:307`](../../std/serde.she#L307)_

### `Codec::enter`

```she
fn Codec::enter(c: Codec, key: String) Bool
```

_Defined at [`std/serde.she:358`](../../std/serde.she#L358)_

### `Codec::leave`

```she
fn Codec::leave(c: Codec)
```

_Defined at [`std/serde.she:385`](../../std/serde.she#L385)_

### `Codec::to_json`

```she
fn Codec::to_json(c: Codec) String
```

_Defined at [`std/serde.she:394`](../../std/serde.she#L394)_

### `Codec::to_json_pretty`

```she
fn Codec::to_json_pretty(c: Codec) String
```

_Defined at [`std/serde.she:399`](../../std/serde.she#L399)_

### `Codec::to_bytes`

```she
fn Codec::to_bytes(c: Codec) [Int]
```

_Defined at [`std/serde.she:404`](../../std/serde.she#L404)_

### `Codec::to_hex`

```she
fn Codec::to_hex(c: Codec) String
```

_Defined at [`std/serde.she:408`](../../std/serde.she#L408)_

### `Codec::struct_serde[T]`

```she
fn Codec::struct_serde[T](c: Codec, obj: T) T
```

_Defined at [`std/serde.she:420`](../../std/serde.she#L420)_

### `Codec::write_struct[T]`

```she
fn Codec::write_struct[T](c: Codec, obj: T)
```

_Defined at [`std/serde.she:461`](../../std/serde.she#L461)_

### `Codec::read_struct[T]`

```she
fn Codec::read_struct[T](c: Codec, obj: T) T
```

_Defined at [`std/serde.she:465`](../../std/serde.she#L465)_

### `Serde::to_json[T]`

```she
fn Serde::to_json[T](obj: T) String
```

_Defined at [`std/serde.she:469`](../../std/serde.she#L469)_

### `Serde::to_json_pretty[T]`

```she
fn Serde::to_json_pretty[T](obj: T) String
```

_Defined at [`std/serde.she:475`](../../std/serde.she#L475)_

### `Serde::from_json[T]`

```she
fn Serde::from_json[T](src: String, obj: T) T
```

_Defined at [`std/serde.she:481`](../../std/serde.she#L481)_
