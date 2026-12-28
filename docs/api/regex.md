# `std/regex.she`

std/regex.she - Regular expression engine and glob matching

```she
import "std/regex.she";
```

## Types

### `ReNode` (Struct)

```she
ReNode :: struct {
    kind: Int,
    ch: Int,
    neg: Bool,
    min_rep: Int,
    max_rep: Int, // -1 = unbounded
    ranges_lo: [Int],
    ranges_hi: [Int],
    children: [Int],
}
```

_Defined at [`std/regex.she:17`](https://github.com/jeromew21/she/blob/main/std/regex.she#L17)_

### `RegexMatch` (Struct)

```she
RegexMatch :: struct {
    start: Int,
    end: Int,
    text: String,
}
```

_Defined at [`std/regex.she:28`](https://github.com/jeromew21/she/blob/main/std/regex.she#L28)_

### `Regex` (Struct)

```she
Regex :: struct {
    pattern: String,
    nodes: [ReNode],
    root: Int,
}
```

_Defined at [`std/regex.she:34`](https://github.com/jeromew21/she/blob/main/std/regex.she#L34)_

## Functions

### `Regex::compile`

Compiles a regular expression pattern, or returns an `Error`.

```she
re := try Regex::compile(r"\d+");
if m := re.find("order #42") { println(m.text); }
```

```she
fn Regex::compile(pattern: String) Regex ! Error
```

_Defined at [`std/regex.she:308`](https://github.com/jeromew21/she/blob/main/std/regex.she#L308)_

### `Regex::find`

Finds the first match of `re` in `s`, or `null` if not found.

```she
fn Regex::find(re: Regex, s: String) ?RegexMatch
```

_Defined at [`std/regex.she:479`](https://github.com/jeromew21/she/blob/main/std/regex.she#L479)_

### `Regex::is_match`

Returns `true` if `re` matches anywhere in `s`.

```she
fn Regex::is_match(re: Regex, s: String) Bool
```

_Defined at [`std/regex.she:494`](https://github.com/jeromew21/she/blob/main/std/regex.she#L494)_

### `Regex::find_all`

Returns all non-overlapping matches of `re` in `s`.

```she
fn Regex::find_all(re: Regex, s: String) [RegexMatch]
```

_Defined at [`std/regex.she:499`](https://github.com/jeromew21/she/blob/main/std/regex.she#L499)_

### `Regex::replace`

Replaces the first match of `re` in `s` with `repl`.

```she
fn Regex::replace(re: Regex, s: String, repl: String) String
```

_Defined at [`std/regex.she:523`](https://github.com/jeromew21/she/blob/main/std/regex.she#L523)_

### `Regex::replace_all`

Replaces all non-overlapping matches of `re` in `s` with `repl`.

```she
fn Regex::replace_all(re: Regex, s: String, repl: String) String
```

_Defined at [`std/regex.she:531`](https://github.com/jeromew21/she/blob/main/std/regex.she#L531)_

### `glob_match`

Matches `text` against a shell-style glob pattern (`*`, `?`, `[abc]`, `[a-z]`, `[!...]`).

```she
fn glob_match(pattern: String, text: String) Bool
```

_Defined at [`std/regex.she:546`](https://github.com/jeromew21/she/blob/main/std/regex.she#L546)_

### `Regex::glob_match`

Matches `text` against glob `pattern` (`*`, `?`, `[abc]`, `[a-z]`, `[!a-z]`).

```she
fn Regex::glob_match(pattern: String, text: String) Bool
```

_Defined at [`std/regex.she:629`](https://github.com/jeromew21/she/blob/main/std/regex.she#L629)_
