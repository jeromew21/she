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

_Defined at [`std/str.she:5`](https://github.com/jeromew21/she/blob/main/std/str.she#L5)_

### `String::slice`

Returns the substring of `s` from `start` (inclusive) to `end` (exclusive).

```she
fn String::slice(s: String, start: Int, end: Int) String
```

_Defined at [`std/str.she:10`](https://github.com/jeromew21/she/blob/main/std/str.she#L10)_

### `String::index_of`

Returns the first index of `sub` in `s`, or `-1` if not found.

```she
fn String::index_of(s: String, sub: String) Int
```

_Defined at [`std/str.she:15`](https://github.com/jeromew21/she/blob/main/std/str.she#L15)_

### `String::index_of_from`

```she
fn String::index_of_from(s: String, sub: String, start: Int) Int
```

_Defined at [`std/str.she:19`](https://github.com/jeromew21/she/blob/main/std/str.she#L19)_

### `String::char_code`

```she
fn String::char_code(s: String) Int
```

_Defined at [`std/str.she:23`](https://github.com/jeromew21/she/blob/main/std/str.she#L23)_

### `String::byte_at`

```she
fn String::byte_at(s: String, idx: Int) Int
```

_Defined at [`std/str.she:27`](https://github.com/jeromew21/she/blob/main/std/str.she#L27)_

### `String::from_char_code`

```she
fn String::from_char_code(c: Int) String
```

_Defined at [`std/str.she:31`](https://github.com/jeromew21/she/blob/main/std/str.she#L31)_

### `String::from_char`

Converts a `Char` into a single-character UTF-8 `String`.

```she
fn String::from_char(c: Char) String
```

_Defined at [`std/str.she:36`](https://github.com/jeromew21/she/blob/main/std/str.she#L36)_

### `String::char_at`

Decodes the UTF-8 `Char` starting at byte index `idx`.

```she
fn String::char_at(s: String, idx: Int) Char
```

_Defined at [`std/str.she:41`](https://github.com/jeromew21/she/blob/main/std/str.she#L41)_

### `Char::to_int`

Returns the Unicode scalar code point of `c`.

```she
fn Char::to_int(c: Char) Int
```

_Defined at [`std/str.she:46`](https://github.com/jeromew21/she/blob/main/std/str.she#L46)_

### `Char::from_int`

Converts a code point `n` into a `Char`.

```she
fn Char::from_int(n: Int) Char
```

_Defined at [`std/str.she:51`](https://github.com/jeromew21/she/blob/main/std/str.she#L51)_

### `Char::is_digit`

Returns `true` if `c` is an ASCII digit `'0'..'9'`.

```she
fn Char::is_digit(c: Char) Bool
```

_Defined at [`std/str.she:56`](https://github.com/jeromew21/she/blob/main/std/str.she#L56)_

### `Char::is_alpha`

Returns `true` if `c` is an ASCII letter `'a'..'z'` or `'A'..'Z'`.

```she
fn Char::is_alpha(c: Char) Bool
```

_Defined at [`std/str.she:61`](https://github.com/jeromew21/she/blob/main/std/str.she#L61)_

### `Char::is_alnum`

Returns `true` if `c` is an ASCII letter or digit.

```she
fn Char::is_alnum(c: Char) Bool
```

_Defined at [`std/str.she:66`](https://github.com/jeromew21/she/blob/main/std/str.she#L66)_

### `Char::is_space`

Returns `true` if `c` is ASCII whitespace.

```she
fn Char::is_space(c: Char) Bool
```

_Defined at [`std/str.she:71`](https://github.com/jeromew21/she/blob/main/std/str.she#L71)_

### `String::from_int`

Converts an integer `n` to its decimal string representation.

```she
fn String::from_int(n: Int) String
```

_Defined at [`std/str.she:78`](https://github.com/jeromew21/she/blob/main/std/str.she#L78)_

### `String::from_bool`

```she
fn String::from_bool(b: Bool) String
```

_Defined at [`std/str.she:82`](https://github.com/jeromew21/she/blob/main/std/str.she#L82)_

### `String::contains`

```she
fn String::contains(s: String, sub: String) Bool
```

_Defined at [`std/str.she:87`](https://github.com/jeromew21/she/blob/main/std/str.she#L87)_

### `String::starts_with`

```she
fn String::starts_with(s: String, prefix: String) Bool
```

_Defined at [`std/str.she:91`](https://github.com/jeromew21/she/blob/main/std/str.she#L91)_

### `String::ends_with`

```she
fn String::ends_with(s: String, suffix: String) Bool
```

_Defined at [`std/str.she:102`](https://github.com/jeromew21/she/blob/main/std/str.she#L102)_

### `String::repeat`

```she
fn String::repeat(s: String, count: Int) String
```

_Defined at [`std/str.she:115`](https://github.com/jeromew21/she/blob/main/std/str.she#L115)_

### `String::trim_left`

```she
fn String::trim_left(s: String) String
```

_Defined at [`std/str.she:136`](https://github.com/jeromew21/she/blob/main/std/str.she#L136)_

### `String::trim_right`

```she
fn String::trim_right(s: String) String
```

_Defined at [`std/str.she:145`](https://github.com/jeromew21/she/blob/main/std/str.she#L145)_

### `String::trim`

```she
fn String::trim(s: String) String
```

_Defined at [`std/str.she:153`](https://github.com/jeromew21/she/blob/main/std/str.she#L153)_

### `String::split`

Splits `s` on every occurrence of `sep`.

```she
import "std/str.she";

parts := "a,b,c".split(","); // ["a", "b", "c"]
joined := String::join(parts, " | "); // "a | b | c"
```

```she
fn String::split(s: String, sep: String) [String]
```

_Defined at [`std/str.she:165`](https://github.com/jeromew21/she/blob/main/std/str.she#L165)_

### `String::join`

```she
fn String::join(parts: [String], sep: String) String
```

_Defined at [`std/str.she:190`](https://github.com/jeromew21/she/blob/main/std/str.she#L190)_

### `String::replace`

```she
fn String::replace(s: String, old: String, new_str: String) String
```

_Defined at [`std/str.she:194`](https://github.com/jeromew21/she/blob/main/std/str.she#L194)_

### `String::to_upper`

```she
fn String::to_upper(s: String) String
```

_Defined at [`std/str.she:199`](https://github.com/jeromew21/she/blob/main/std/str.she#L199)_

### `String::to_lower`

```she
fn String::to_lower(s: String) String
```

_Defined at [`std/str.she:226`](https://github.com/jeromew21/she/blob/main/std/str.she#L226)_
