# `std/json.she`

std/json.she - JSON parser & serializer using `Map[String, Json]` (supports UFCS via `Json::*`)

```she
import "std/json.she";
```

## Types

### `Json` (Union)

```she
Json :: union {
    Null,
    Bool: Bool,
    Int: Int,
    Float: Double,
    Str: String,
    Arr: [Json],
    Obj: Map[String, Json],
}
```

_Defined at [`std/json.she:9`](https://github.com/jeromew21/she/blob/main/std/json.she#L9)_

### `JsonParser` (Struct)

```she
JsonParser :: struct {
    src: String,
    pos: Int,
    len: Int,
    depth: Int,
    err: String,
}
```

_Defined at [`std/json.she:19`](https://github.com/jeromew21/she/blob/main/std/json.she#L19)_

## Functions

### `Json::parse`

Strictly parses a JSON string into `Json ! Error`, returning an error
on empty input, malformed syntax, or trailing characters.

```she
doc := try Json::parse("{\"port\": 8080}");
port := doc.get("port").as_int() ?? 80;
```

```she
fn Json::parse(s: String) Json ! Error
```

_Defined at [`std/json.she:333`](https://github.com/jeromew21/she/blob/main/std/json.she#L333)_

### `Json::try_parse`

Alias for `Json::parse(s)`.

```she
fn Json::try_parse(s: String) Json ! Error
```

_Defined at [`std/json.she:351`](https://github.com/jeromew21/she/blob/main/std/json.she#L351)_

### `Json::stringify`

```she
fn Json::stringify(j: Json) String
```

_Defined at [`std/json.she:438`](https://github.com/jeromew21/she/blob/main/std/json.she#L438)_

### `Json::pretty`

```she
fn Json::pretty(j: Json) String
```

_Defined at [`std/json.she:498`](https://github.com/jeromew21/she/blob/main/std/json.she#L498)_

### `Json::is_null`

```she
fn Json::is_null(j: Json) Bool
```

_Defined at [`std/json.she:505`](https://github.com/jeromew21/she/blob/main/std/json.she#L505)_

### `Json::as_bool`

```she
fn Json::as_bool(j: Json) ?Bool
```

_Defined at [`std/json.she:514`](https://github.com/jeromew21/she/blob/main/std/json.she#L514)_

### `Json::as_int`

```she
fn Json::as_int(j: Json) ?Int
```

_Defined at [`std/json.she:523`](https://github.com/jeromew21/she/blob/main/std/json.she#L523)_

### `Json::as_double`

```she
fn Json::as_double(j: Json) ?Double
```

_Defined at [`std/json.she:532`](https://github.com/jeromew21/she/blob/main/std/json.she#L532)_

### `Json::as_str`

```she
fn Json::as_str(j: Json) ?String
```

_Defined at [`std/json.she:542`](https://github.com/jeromew21/she/blob/main/std/json.she#L542)_

### `Json::as_arr`

```she
fn Json::as_arr(j: Json) ?[Json]
```

_Defined at [`std/json.she:551`](https://github.com/jeromew21/she/blob/main/std/json.she#L551)_

### `Json::as_obj`

```she
fn Json::as_obj(j: Json) ?Map[String, Json]
```

_Defined at [`std/json.she:560`](https://github.com/jeromew21/she/blob/main/std/json.she#L560)_

### `Json::get`

```she
fn Json::get(j: Json, key: String) Json
```

_Defined at [`std/json.she:569`](https://github.com/jeromew21/she/blob/main/std/json.she#L569)_

### `Json::at`

```she
fn Json::at(j: Json, idx: Int) Json
```

_Defined at [`std/json.she:578`](https://github.com/jeromew21/she/blob/main/std/json.she#L578)_

### `Json::to_obj[T]`

```she
fn Json::to_obj[T](obj: T) Json
```

_Defined at [`std/json.she:607`](https://github.com/jeromew21/she/blob/main/std/json.she#L607)_

### `Json::encode[T]`

Serializes a value `obj` into a JSON string using reflection.

Struct serialization is **opt-in by default**: annotate individual fields with `@[json]`
or `@[json = "alias"]`, or place `@[json]` on the struct for opt-out mode and exclude
fields with `@[json_skip]`. Supports all JSON-representable `she` types (primitives,
structs, cstructs, enums, unions, tuples, lists, arrays, slices, optionals, `Ref`,
`distinct`, and `Map[String, V]`); non-JSON types (`Ptr`, `fn`, `interface`, non-`String`
maps, concurrency primitives) emit a compile-time error.

```she
json_str := Json::encode(cfg);
restored := try Json::decode(json_str, default_cfg);
```

```she
fn Json::encode[T](obj: T) String
```

_Defined at [`std/json.she:624`](https://github.com/jeromew21/she/blob/main/std/json.she#L624)_

### `Json::encode_pretty[T]`

```she
fn Json::encode_pretty[T](obj: T) String
```

_Defined at [`std/json.she:630`](https://github.com/jeromew21/she/blob/main/std/json.she#L630)_

### `Json::decode[T]`

Deserializes a JSON object string into `obj` using reflection (`T ! Error`).
Returns `Error` on malformed JSON, non-object root, or unsupported field types.

```she
fn Json::decode[T](src: String, obj: T) T ! Error
```

_Defined at [`std/json.she:637`](https://github.com/jeromew21/she/blob/main/std/json.she#L637)_
