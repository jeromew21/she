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
    Str: String,
    Arr: [Json],
    Obj: Map[String, Json],
}
```

_Defined at [`std/json.she:6`](../../std/json.she#L6)_

### `JsonParser` (Struct)

```she
JsonParser :: struct {
    src: String,
    pos: Int,
    len: Int,
}
```

_Defined at [`std/json.she:15`](../../std/json.she#L15)_

## Functions

### `jp_skip_ws`

```she
fn jp_skip_ws(p: JsonParser)
```

_Defined at [`std/json.she:21`](../../std/json.she#L21)_

### `jp_parse_str`

```she
fn jp_parse_str(p: JsonParser) String
```

_Defined at [`std/json.she:32`](../../std/json.she#L32)_

### `jp_parse_val`

```she
fn jp_parse_val(p: JsonParser) Json
```

_Defined at [`std/json.she:66`](../../std/json.she#L66)_

### `Json::parse`

```she
fn Json::parse(s: String) Json
```

_Defined at [`std/json.she:179`](../../std/json.she#L179)_

### `json_escape_str`

```she
fn json_escape_str(s: String) String
```

_Defined at [`std/json.she:184`](../../std/json.she#L184)_

### `json_append_opt`

```she
fn json_append_opt(j: Json, buf: [String])
```

_Defined at [`std/json.she:213`](../../std/json.she#L213)_

### `Json::stringify`

```she
fn Json::stringify(j: Json) String
```

_Defined at [`std/json.she:217`](../../std/json.she#L217)_

### `json_pretty_rec`

```she
fn json_pretty_rec(j: Json, indent: Int, buf: [String])
```

_Defined at [`std/json.she:256`](../../std/json.she#L256)_

### `Json::pretty`

```she
fn Json::pretty(j: Json) String
```

_Defined at [`std/json.she:306`](../../std/json.she#L306)_

### `Json::is_null`

```she
fn Json::is_null(j: Json) Bool
```

_Defined at [`std/json.she:313`](../../std/json.she#L313)_

### `Json::as_bool`

```she
fn Json::as_bool(j: Json) ?Bool
```

_Defined at [`std/json.she:322`](../../std/json.she#L322)_

### `Json::as_int`

```she
fn Json::as_int(j: Json) ?Int
```

_Defined at [`std/json.she:331`](../../std/json.she#L331)_

### `Json::as_str`

```she
fn Json::as_str(j: Json) ?String
```

_Defined at [`std/json.she:340`](../../std/json.she#L340)_

### `Json::as_arr`

```she
fn Json::as_arr(j: Json) ?[Json]
```

_Defined at [`std/json.she:349`](../../std/json.she#L349)_

### `Json::as_obj`

```she
fn Json::as_obj(j: Json) ?Map[String, Json]
```

_Defined at [`std/json.she:358`](../../std/json.she#L358)_

### `Json::get`

```she
fn Json::get(j: Json, key: String) Json
```

_Defined at [`std/json.she:367`](../../std/json.she#L367)_

### `Json::at`

```she
fn Json::at(j: Json, idx: Int) Json
```

_Defined at [`std/json.she:386`](../../std/json.she#L386)_
