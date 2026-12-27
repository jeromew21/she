# `std/toml.she`

std/toml.she - Pure-she TOML configuration file parser (`Toml::parse`, `TomlValue`)

Quick start:

```she
import "std/toml.she";

cfg := Toml::parse("[server]\nhost = \"127.0.0.1\"\nport = 8080\n") catch TomlValue::Null;
port := cfg.get("server").get("port").as_int() ?? 8080; // 8080
```

```she
import "std/toml.she";
```

## Types

### `TomlValue` (Union)

Tagged union representing any TOML value.

```she
TomlValue :: union {
    Null,
    TBool: Bool,
    TInt: Int,
    TFloat: Double,
    TStr: String,
    TArr: [TomlValue],
    TTable: Map[String, TomlValue],
}
```

_Defined at [`std/toml.she:17`](https://github.com/jeromew21/she/blob/main/std/toml.she#L17)_

### `Toml` (Struct)

Namespace for TOML parsing functions.

```she
Toml :: struct {}
```

_Defined at [`std/toml.she:28`](https://github.com/jeromew21/she/blob/main/std/toml.she#L28)_

## Functions

### `TomlValue::get`

Looks up `key` on a `TomlValue::TTable`, returning `TomlValue::Null` if absent or not a table.

```she
fn TomlValue::get(v: TomlValue, key: String) TomlValue
```

_Defined at [`std/toml.she:31`](https://github.com/jeromew21/she/blob/main/std/toml.she#L31)_

### `TomlValue::is_null`

Returns `true` if `v` is `TomlValue::Null`.

```she
fn TomlValue::is_null(v: TomlValue) Bool
```

_Defined at [`std/toml.she:41`](https://github.com/jeromew21/she/blob/main/std/toml.she#L41)_

### `TomlValue::as_str`

Extracts a `String` from `TomlValue::TStr`, or `null` otherwise.

```she
fn TomlValue::as_str(v: TomlValue) ?String
```

_Defined at [`std/toml.she:49`](https://github.com/jeromew21/she/blob/main/std/toml.she#L49)_

### `TomlValue::as_int`

Extracts an `Int` from `TomlValue::TInt`, or `null` otherwise.

```she
fn TomlValue::as_int(v: TomlValue) ?Int
```

_Defined at [`std/toml.she:57`](https://github.com/jeromew21/she/blob/main/std/toml.she#L57)_

### `TomlValue::as_double`

Extracts a `Double` from `TomlValue::TFloat` or `TomlValue::TInt`, or `null` otherwise.

```she
fn TomlValue::as_double(v: TomlValue) ?Double
```

_Defined at [`std/toml.she:65`](https://github.com/jeromew21/she/blob/main/std/toml.she#L65)_

### `TomlValue::as_float`

Extracts a `Double` from `TomlValue::TFloat` or `TomlValue::TInt`, or `null` otherwise (alias for `as_double`).

```she
fn TomlValue::as_float(v: TomlValue) ?Double
```

_Defined at [`std/toml.she:74`](https://github.com/jeromew21/she/blob/main/std/toml.she#L74)_

### `TomlValue::as_bool`

Extracts a `Bool` from `TomlValue::TBool`, or `null` otherwise.

```she
fn TomlValue::as_bool(v: TomlValue) ?Bool
```

_Defined at [`std/toml.she:79`](https://github.com/jeromew21/she/blob/main/std/toml.she#L79)_

### `TomlValue::as_arr`

Extracts a `[TomlValue]` from `TomlValue::TArr`, or `null` otherwise.

```she
fn TomlValue::as_arr(v: TomlValue) ?[TomlValue]
```

_Defined at [`std/toml.she:87`](https://github.com/jeromew21/she/blob/main/std/toml.she#L87)_

### `TomlValue::as_table`

Extracts a `Map[String, TomlValue]` from `TomlValue::TTable`, or `null` otherwise.

```she
fn TomlValue::as_table(v: TomlValue) ?Map[String, TomlValue]
```

_Defined at [`std/toml.she:95`](https://github.com/jeromew21/she/blob/main/std/toml.she#L95)_

### `Toml::parse`

Parses a TOML document string into a root `TomlValue::TTable`.

```she
fn Toml::parse(src: String) TomlValue ! Error
```

_Defined at [`std/toml.she:480`](https://github.com/jeromew21/she/blob/main/std/toml.she#L480)_
