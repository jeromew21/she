# `std/toml.she`

std/toml.she - Pure-she TOML configuration file parser (`Toml::parse`, `TomlValue`)

Quick start:

```she
import "std/toml.she";

cfg := try Toml::parse("[server]\nhost = \"127.0.0.1\"\nport = 8080\n");
port := cfg.get("server").get("port").as_int(); // 8080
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

### `TomlValue::as_str`

Extracts a `String` from `TomlValue::TStr` (or `""` otherwise).

```she
fn TomlValue::as_str(v: TomlValue) String
```

_Defined at [`std/toml.she:41`](https://github.com/jeromew21/she/blob/main/std/toml.she#L41)_

### `TomlValue::as_int`

Extracts an `Int` from `TomlValue::TInt` (or `0` otherwise).

```she
fn TomlValue::as_int(v: TomlValue) Int
```

_Defined at [`std/toml.she:49`](https://github.com/jeromew21/she/blob/main/std/toml.she#L49)_

### `TomlValue::as_float`

Extracts a `Double` from `TomlValue::TFloat` or `TomlValue::TInt` (or `0.0` otherwise).

```she
fn TomlValue::as_float(v: TomlValue) Double
```

_Defined at [`std/toml.she:57`](https://github.com/jeromew21/she/blob/main/std/toml.she#L57)_

### `TomlValue::as_bool`

Extracts a `Bool` from `TomlValue::TBool` (or `false` otherwise).

```she
fn TomlValue::as_bool(v: TomlValue) Bool
```

_Defined at [`std/toml.she:66`](https://github.com/jeromew21/she/blob/main/std/toml.she#L66)_

### `TomlValue::as_arr`

Extracts a `[TomlValue]` from `TomlValue::TArr` (or `[]` otherwise).

```she
fn TomlValue::as_arr(v: TomlValue) [TomlValue]
```

_Defined at [`std/toml.she:74`](https://github.com/jeromew21/she/blob/main/std/toml.she#L74)_

### `Toml::parse`

Parses a TOML document string into a root `TomlValue::TTable`.

```she
fn Toml::parse(src: String) TomlValue ! Error
```

_Defined at [`std/toml.she:276`](https://github.com/jeromew21/she/blob/main/std/toml.she#L276)_
