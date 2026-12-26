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

Parses a JSON string into a `Json` value (returns `Json::Null` on invalid input).

```she
doc := Json::parse("{\"port\": 8080}");
port := doc.get("port").as_int() ?? 80;
```

```she
fn Json::parse(s: String) Json
```

_Defined at [`std/json.she:295`](https://github.com/jeromew21/she/blob/main/std/json.she#L295)_

### `Json::try_parse`

Strictly parses a JSON string into `Json ! Error`, returning an error
on empty input, malformed syntax, or trailing characters.

```she
doc := try Json::try_parse("{\"port\": 8080}");
```

```she
fn Json::try_parse(s: String) Json ! Error
```

_Defined at [`std/json.she:306`](https://github.com/jeromew21/she/blob/main/std/json.she#L306)_

### `Json::stringify`

```she
fn Json::stringify(j: Json) String
```

_Defined at [`std/json.she:406`](https://github.com/jeromew21/she/blob/main/std/json.she#L406)_

### `Json::pretty`

```she
fn Json::pretty(j: Json) String
```

_Defined at [`std/json.she:466`](https://github.com/jeromew21/she/blob/main/std/json.she#L466)_

### `Json::is_null`

```she
fn Json::is_null(j: Json) Bool
```

_Defined at [`std/json.she:473`](https://github.com/jeromew21/she/blob/main/std/json.she#L473)_

### `Json::as_bool`

```she
fn Json::as_bool(j: Json) ?Bool
```

_Defined at [`std/json.she:482`](https://github.com/jeromew21/she/blob/main/std/json.she#L482)_

### `Json::as_int`

```she
fn Json::as_int(j: Json) ?Int
```

_Defined at [`std/json.she:491`](https://github.com/jeromew21/she/blob/main/std/json.she#L491)_

### `Json::as_double`

```she
fn Json::as_double(j: Json) ?Double
```

_Defined at [`std/json.she:500`](https://github.com/jeromew21/she/blob/main/std/json.she#L500)_

### `Json::as_str`

```she
fn Json::as_str(j: Json) ?String
```

_Defined at [`std/json.she:510`](https://github.com/jeromew21/she/blob/main/std/json.she#L510)_

### `Json::as_arr`

```she
fn Json::as_arr(j: Json) ?[Json]
```

_Defined at [`std/json.she:519`](https://github.com/jeromew21/she/blob/main/std/json.she#L519)_

### `Json::as_obj`

```she
fn Json::as_obj(j: Json) ?Map[String, Json]
```

_Defined at [`std/json.she:528`](https://github.com/jeromew21/she/blob/main/std/json.she#L528)_

### `Json::get`

```she
fn Json::get(j: Json, key: String) Json
```

_Defined at [`std/json.she:537`](https://github.com/jeromew21/she/blob/main/std/json.she#L537)_

### `Json::at`

```she
fn Json::at(j: Json, idx: Int) Json
```

_Defined at [`std/json.she:546`](https://github.com/jeromew21/she/blob/main/std/json.she#L546)_

### `Json::to_obj[T]`

```she
fn Json::to_obj[T](obj: T) Json
```

_Defined at [`std/json.she:575`](https://github.com/jeromew21/she/blob/main/std/json.she#L575)_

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
restored := Json::decode(json_str, default_cfg);
```

```she
fn Json::encode[T](obj: T) String
```

_Defined at [`std/json.she:617`](https://github.com/jeromew21/she/blob/main/std/json.she#L617)_

### `Json::encode_pretty[T]`

```she
fn Json::encode_pretty[T](obj: T) String
```

_Defined at [`std/json.she:623`](https://github.com/jeromew21/she/blob/main/std/json.she#L623)_

### `Json::decode[T]`

```she
fn Json::decode[T](src: String, obj: T) T
```

_Defined at [`std/json.she:627`](https://github.com/jeromew21/she/blob/main/std/json.she#L627)_
