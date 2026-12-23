# `std/str.she`

std/str.she - String manipulation utilities (supports UFCS via `String::*`)

```she
import "std/str.she";
```

## Functions

### `String::length`

Returns the byte length of `s`.

```she
fn String::length(s: String) Int
```

_Defined at [`std/str.she:5`](../../std/str.she#L5)_

### `String::at`

Returns the single-character string at index `i`.

```she
fn String::at(s: String, i: Int) String
```

_Defined at [`std/str.she:10`](../../std/str.she#L10)_

### `String::slice`

Returns the substring of `s` from `start` (inclusive) to `end` (exclusive).

```she
fn String::slice(s: String, start: Int, end: Int) String
```

_Defined at [`std/str.she:15`](../../std/str.she#L15)_

### `String::index_of`

Returns the first index of `sub` in `s`, or `-1` if not found.

```she
fn String::index_of(s: String, sub: String) Int
```

_Defined at [`std/str.she:20`](../../std/str.she#L20)_

### `String::index_of_from`

```she
fn String::index_of_from(s: String, sub: String, start: Int) Int
```

_Defined at [`std/str.she:24`](../../std/str.she#L24)_

### `String::char_code`

```she
fn String::char_code(s: String) Int
```

_Defined at [`std/str.she:28`](../../std/str.she#L28)_

### `String::byte_at`

```she
fn String::byte_at(s: String, idx: Int) Int
```

_Defined at [`std/str.she:32`](../../std/str.she#L32)_

### `String::from_char_code`

```she
fn String::from_char_code(c: Int) String
```

_Defined at [`std/str.she:36`](../../std/str.she#L36)_

### `String::from_int`

```she
fn String::from_int(n: Int) String
```

_Defined at [`std/str.she:40`](../../std/str.she#L40)_

### `String::from_bool`

```she
fn String::from_bool(b: Bool) String
```

_Defined at [`std/str.she:61`](../../std/str.she#L61)_

### `String::contains`

```she
fn String::contains(s: String, sub: String) Bool
```

_Defined at [`std/str.she:68`](../../std/str.she#L68)_

### `String::starts_with`

```she
fn String::starts_with(s: String, prefix: String) Bool
```

_Defined at [`std/str.she:72`](../../std/str.she#L72)_

### `String::ends_with`

```she
fn String::ends_with(s: String, suffix: String) Bool
```

_Defined at [`std/str.she:77`](../../std/str.she#L77)_

### `String::repeat`

```she
fn String::repeat(s: String, count: Int) String
```

_Defined at [`std/str.she:84`](../../std/str.she#L84)_

### `is_ws_char`

```she
fn is_ws_char(ch: String) Bool
```

_Defined at [`std/str.she:101`](../../std/str.she#L101)_

### `String::trim_left`

```she
fn String::trim_left(s: String) String
```

_Defined at [`std/str.she:106`](../../std/str.she#L106)_

### `String::trim_right`

```she
fn String::trim_right(s: String) String
```

_Defined at [`std/str.she:115`](../../std/str.she#L115)_

### `String::trim`

```she
fn String::trim(s: String) String
```

_Defined at [`std/str.she:123`](../../std/str.she#L123)_

### `String::split`

```she
fn String::split(s: String, sep: String) [String]
```

_Defined at [`std/str.she:127`](../../std/str.she#L127)_

### `String::join`

```she
fn String::join(parts: [String], sep: String) String
```

_Defined at [`std/str.she:152`](../../std/str.she#L152)_

### `String::replace`

```she
fn String::replace(s: String, old: String, new_str: String) String
```

_Defined at [`std/str.she:156`](../../std/str.she#L156)_

### `String::to_upper`

```she
fn String::to_upper(s: String) String
```

_Defined at [`std/str.she:161`](../../std/str.she#L161)_

### `String::to_lower`

```she
fn String::to_lower(s: String) String
```

_Defined at [`std/str.she:178`](../../std/str.she#L178)_
