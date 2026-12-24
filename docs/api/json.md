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

_Defined at [`std/json.she:7`](https://github.com/jeromew21/she/blob/main/std/json.she#L7)_

### `JsonParser` (Struct)

```she
JsonParser :: struct {
    src: String,
    pos: Int,
    len: Int,
}
```

_Defined at [`std/json.she:17`](https://github.com/jeromew21/she/blob/main/std/json.she#L17)_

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

_Defined at [`std/json.she:193`](https://github.com/jeromew21/she/blob/main/std/json.she#L193)_

### `Json::stringify`

```she
fn Json::stringify(j: Json) String
```

_Defined at [`std/json.she:231`](https://github.com/jeromew21/she/blob/main/std/json.she#L231)_

### `Json::pretty`

```she
fn Json::pretty(j: Json) String
```

_Defined at [`std/json.she:322`](https://github.com/jeromew21/she/blob/main/std/json.she#L322)_

### `Json::is_null`

```she
fn Json::is_null(j: Json) Bool
```

_Defined at [`std/json.she:329`](https://github.com/jeromew21/she/blob/main/std/json.she#L329)_

### `Json::as_bool`

```she
fn Json::as_bool(j: Json) ?Bool
```

_Defined at [`std/json.she:338`](https://github.com/jeromew21/she/blob/main/std/json.she#L338)_

### `Json::as_int`

```she
fn Json::as_int(j: Json) ?Int
```

_Defined at [`std/json.she:347`](https://github.com/jeromew21/she/blob/main/std/json.she#L347)_

### `Json::as_double`

```she
fn Json::as_double(j: Json) ?Double
```

_Defined at [`std/json.she:356`](https://github.com/jeromew21/she/blob/main/std/json.she#L356)_

### `Json::as_str`

```she
fn Json::as_str(j: Json) ?String
```

_Defined at [`std/json.she:366`](https://github.com/jeromew21/she/blob/main/std/json.she#L366)_

### `Json::as_arr`

```she
fn Json::as_arr(j: Json) ?[Json]
```

_Defined at [`std/json.she:375`](https://github.com/jeromew21/she/blob/main/std/json.she#L375)_

### `Json::as_obj`

```she
fn Json::as_obj(j: Json) ?Map[String, Json]
```

_Defined at [`std/json.she:384`](https://github.com/jeromew21/she/blob/main/std/json.she#L384)_

### `Json::get`

```she
fn Json::get(j: Json, key: String) Json
```

_Defined at [`std/json.she:393`](https://github.com/jeromew21/she/blob/main/std/json.she#L393)_

### `Json::at`

```she
fn Json::at(j: Json, idx: Int) Json
```

_Defined at [`std/json.she:412`](https://github.com/jeromew21/she/blob/main/std/json.she#L412)_

### `Json::to_obj[T]`

```she
fn Json::to_obj[T](obj: T) Json
```

_Defined at [`std/json.she:441`](https://github.com/jeromew21/she/blob/main/std/json.she#L441)_

### `Json::encode[T]`

Serializes a struct `obj` into a JSON string using opt-in reflection
(`@[json]` or `@[json = "alias"]` on fields, or `@[json]` on the struct).

```she
json_str := Json::encode(cfg);
restored := Json::decode(json_str, default_cfg);
```

```she
fn Json::encode[T](obj: T) String
```

_Defined at [`std/json.she:477`](https://github.com/jeromew21/she/blob/main/std/json.she#L477)_

### `Json::encode_pretty[T]`

```she
fn Json::encode_pretty[T](obj: T) String
```

_Defined at [`std/json.she:483`](https://github.com/jeromew21/she/blob/main/std/json.she#L483)_

### `Json::decode[T]`

```she
fn Json::decode[T](src: String, obj: T) T
```

_Defined at [`std/json.she:487`](https://github.com/jeromew21/she/blob/main/std/json.she#L487)_
