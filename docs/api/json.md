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

_Defined at [`std/json.she:340`](https://github.com/jeromew21/she/blob/main/std/json.she#L340)_

### `Json::try_parse`

Alias for `Json::parse(s)`.

```she
fn Json::try_parse(s: String) Json ! Error
```

_Defined at [`std/json.she:358`](https://github.com/jeromew21/she/blob/main/std/json.she#L358)_

### `Json::stringify`

```she
fn Json::stringify(j: Json) String
```

_Defined at [`std/json.she:445`](https://github.com/jeromew21/she/blob/main/std/json.she#L445)_

### `Json::pretty`

```she
fn Json::pretty(j: Json) String
```

_Defined at [`std/json.she:505`](https://github.com/jeromew21/she/blob/main/std/json.she#L505)_

### `Json::is_null`

```she
fn Json::is_null(j: Json) Bool
```

_Defined at [`std/json.she:512`](https://github.com/jeromew21/she/blob/main/std/json.she#L512)_

### `Json::as_bool`

```she
fn Json::as_bool(j: Json) ?Bool
```

_Defined at [`std/json.she:521`](https://github.com/jeromew21/she/blob/main/std/json.she#L521)_

### `Json::as_int`

```she
fn Json::as_int(j: Json) ?Int
```

_Defined at [`std/json.she:530`](https://github.com/jeromew21/she/blob/main/std/json.she#L530)_

### `Json::as_double`

```she
fn Json::as_double(j: Json) ?Double
```

_Defined at [`std/json.she:539`](https://github.com/jeromew21/she/blob/main/std/json.she#L539)_

### `Json::as_str`

```she
fn Json::as_str(j: Json) ?String
```

_Defined at [`std/json.she:549`](https://github.com/jeromew21/she/blob/main/std/json.she#L549)_

### `Json::as_arr`

```she
fn Json::as_arr(j: Json) ?[Json]
```

_Defined at [`std/json.she:558`](https://github.com/jeromew21/she/blob/main/std/json.she#L558)_

### `Json::as_obj`

```she
fn Json::as_obj(j: Json) ?Map[String, Json]
```

_Defined at [`std/json.she:567`](https://github.com/jeromew21/she/blob/main/std/json.she#L567)_

### `Json::get`

```she
fn Json::get(j: Json, key: String) Json
```

_Defined at [`std/json.she:576`](https://github.com/jeromew21/she/blob/main/std/json.she#L576)_

### `Json::at`

```she
fn Json::at(j: Json, idx: Int) Json
```

_Defined at [`std/json.she:585`](https://github.com/jeromew21/she/blob/main/std/json.she#L585)_

### `Json::to_obj[T]`

```she
fn Json::to_obj[T](obj: T) Json
```

_Defined at [`std/json.she:614`](https://github.com/jeromew21/she/blob/main/std/json.she#L614)_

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

_Defined at [`std/json.she:631`](https://github.com/jeromew21/she/blob/main/std/json.she#L631)_

### `Json::encode_pretty[T]`

```she
fn Json::encode_pretty[T](obj: T) String
```

_Defined at [`std/json.she:637`](https://github.com/jeromew21/she/blob/main/std/json.she#L637)_

### `Json::decode[T]`

Deserializes a JSON object string into `obj` using reflection (`T ! Error`).
Returns `Error` on malformed JSON, non-object root, or unsupported field types.

```she
fn Json::decode[T](src: String, obj: T) T ! Error
```

_Defined at [`std/json.she:644`](https://github.com/jeromew21/she/blob/main/std/json.she#L644)_
