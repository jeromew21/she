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

_Defined at [`std/str.she:6`](https://github.com/jeromew21/she/blob/main/std/str.she#L6)_

### `String::slice`

Returns the substring of `s` from `start` (inclusive) to `end` (exclusive).

```she
fn String::slice(s: String, start: Int, end: Int) String
```

_Defined at [`std/str.she:11`](https://github.com/jeromew21/she/blob/main/std/str.she#L11)_

### `String::index_of`

Returns the first index of `sub` in `s`, or `-1` if not found.

```she
fn String::index_of(s: String, sub: String) Int
```

_Defined at [`std/str.she:16`](https://github.com/jeromew21/she/blob/main/std/str.she#L16)_

### `String::index_of_from`

```she
fn String::index_of_from(s: String, sub: String, start: Int) Int
```

_Defined at [`std/str.she:20`](https://github.com/jeromew21/she/blob/main/std/str.she#L20)_

### `String::char_code`

```she
fn String::char_code(s: String) Int
```

_Defined at [`std/str.she:24`](https://github.com/jeromew21/she/blob/main/std/str.she#L24)_

### `String::byte_at`

```she
fn String::byte_at(s: String, idx: Int) Int
```

_Defined at [`std/str.she:28`](https://github.com/jeromew21/she/blob/main/std/str.she#L28)_

### `String::from_char_code`

```she
fn String::from_char_code(c: Int) String
```

_Defined at [`std/str.she:32`](https://github.com/jeromew21/she/blob/main/std/str.she#L32)_

### `String::from_char`

Converts a `Char` into a single-character UTF-8 `String`.

```she
fn String::from_char(c: Char) String
```

_Defined at [`std/str.she:37`](https://github.com/jeromew21/she/blob/main/std/str.she#L37)_

### `String::char_at`

Decodes the UTF-8 `Char` starting at byte index `idx`.

```she
fn String::char_at(s: String, idx: Int) Char
```

_Defined at [`std/str.she:42`](https://github.com/jeromew21/she/blob/main/std/str.she#L42)_

### `Char::to_int`

Returns the Unicode scalar code point of `c`.

```she
fn Char::to_int(c: Char) Int
```

_Defined at [`std/str.she:47`](https://github.com/jeromew21/she/blob/main/std/str.she#L47)_

### `Char::from_int`

Converts a code point `n` into a `Char`.

```she
fn Char::from_int(n: Int) Char
```

_Defined at [`std/str.she:52`](https://github.com/jeromew21/she/blob/main/std/str.she#L52)_

### `Char::is_digit`

Returns `true` if `c` is an ASCII digit `'0'..'9'`.

```she
fn Char::is_digit(c: Char) Bool
```

_Defined at [`std/str.she:57`](https://github.com/jeromew21/she/blob/main/std/str.she#L57)_

### `Char::is_alpha`

Returns `true` if `c` is an ASCII letter `'a'..'z'` or `'A'..'Z'`.

```she
fn Char::is_alpha(c: Char) Bool
```

_Defined at [`std/str.she:62`](https://github.com/jeromew21/she/blob/main/std/str.she#L62)_

### `Char::is_alnum`

Returns `true` if `c` is an ASCII letter or digit.

```she
fn Char::is_alnum(c: Char) Bool
```

_Defined at [`std/str.she:67`](https://github.com/jeromew21/she/blob/main/std/str.she#L67)_

### `Char::is_space`

Returns `true` if `c` is ASCII whitespace.

```she
fn Char::is_space(c: Char) Bool
```

_Defined at [`std/str.she:72`](https://github.com/jeromew21/she/blob/main/std/str.she#L72)_

### `String::from_int`

Converts an integer `n` to its decimal string representation.

```she
fn String::from_int(n: Int) String
```

_Defined at [`std/str.she:80`](https://github.com/jeromew21/she/blob/main/std/str.she#L80)_

### `String::from_double`

Converts a `Double` `v` to its string representation.

```she
fn String::from_double(v: Double) String
```

_Defined at [`std/str.she:85`](https://github.com/jeromew21/she/blob/main/std/str.she#L85)_

### `String::from_bool`

```she
fn String::from_bool(b: Bool) String
```

_Defined at [`std/str.she:89`](https://github.com/jeromew21/she/blob/main/std/str.she#L89)_

### `String::contains`

```she
fn String::contains(s: String, sub: String) Bool
```

_Defined at [`std/str.she:94`](https://github.com/jeromew21/she/blob/main/std/str.she#L94)_

### `String::starts_with`

```she
fn String::starts_with(s: String, prefix: String) Bool
```

_Defined at [`std/str.she:98`](https://github.com/jeromew21/she/blob/main/std/str.she#L98)_

### `String::ends_with`

```she
fn String::ends_with(s: String, suffix: String) Bool
```

_Defined at [`std/str.she:109`](https://github.com/jeromew21/she/blob/main/std/str.she#L109)_

### `String::repeat`

```she
fn String::repeat(s: String, count: Int) String
```

_Defined at [`std/str.she:122`](https://github.com/jeromew21/she/blob/main/std/str.she#L122)_

### `String::trim_left`

```she
fn String::trim_left(s: String) String
```

_Defined at [`std/str.she:143`](https://github.com/jeromew21/she/blob/main/std/str.she#L143)_

### `String::trim_right`

```she
fn String::trim_right(s: String) String
```

_Defined at [`std/str.she:152`](https://github.com/jeromew21/she/blob/main/std/str.she#L152)_

### `String::trim`

```she
fn String::trim(s: String) String
```

_Defined at [`std/str.she:160`](https://github.com/jeromew21/she/blob/main/std/str.she#L160)_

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

_Defined at [`std/str.she:172`](https://github.com/jeromew21/she/blob/main/std/str.she#L172)_

### `String::join`

```she
fn String::join(parts: [String], sep: String) String
```

_Defined at [`std/str.she:197`](https://github.com/jeromew21/she/blob/main/std/str.she#L197)_

### `String::replace`

```she
fn String::replace(s: String, old: String, new_str: String) String
```

_Defined at [`std/str.she:201`](https://github.com/jeromew21/she/blob/main/std/str.she#L201)_

### `String::to_upper`

```she
fn String::to_upper(s: String) String
```

_Defined at [`std/str.she:206`](https://github.com/jeromew21/she/blob/main/std/str.she#L206)_

### `String::to_lower`

```she
fn String::to_lower(s: String) String
```

_Defined at [`std/str.she:233`](https://github.com/jeromew21/she/blob/main/std/str.she#L233)_

### `Int::parse`

Parses a base-10 integer from `s`, trimming surrounding ASCII whitespace.
Returns an `Error` if `s` is empty or contains non-digit characters.

```she
import "std/str.she";

n := Int::parse("42") catch 0;
```

```she
fn Int::parse(s: String) Int ! Error
```

_Defined at [`std/str.she:268`](https://github.com/jeromew21/she/blob/main/std/str.she#L268)_

### `Double::parse`

Parses a floating-point number from `s`, trimming surrounding ASCII whitespace.
Returns an `Error` if `s` is empty or not a valid decimal float literal.

```she
import "std/str.she";

x := Double::parse("3.14") catch 0.0;
```

```she
fn Double::parse(s: String) Double ! Error
```

_Defined at [`std/str.she:300`](https://github.com/jeromew21/she/blob/main/std/str.she#L300)_
