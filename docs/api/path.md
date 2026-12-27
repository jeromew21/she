# `std/path.she`

std/path.she - Cross-platform filesystem path manipulation helpers

```she
import "std/path.she";
```

## Types

### `Path` (Struct)

Namespace for cross-platform filesystem path operations.

```she
Path :: struct {}
```

_Defined at [`std/path.she:6`](https://github.com/jeromew21/she/blob/main/std/path.she#L6)_

## Functions

### `Path::sep`

Returns the native path separator (`"\\"` on Windows, `"/"` elsewhere).

```she
fn Path::sep() String
```

_Defined at [`std/path.she:9`](https://github.com/jeromew21/she/blob/main/std/path.she#L9)_

### `Path::is_abs`

Returns `true` if `p` is an absolute path (leading `/`, `\`, or Windows drive root like `C:\`).

```she
fn Path::is_abs(p: String) Bool
```

_Defined at [`std/path.she:17`](https://github.com/jeromew21/she/blob/main/std/path.she#L17)_

### `Path::dir`

Returns the parent directory of `p` (or `"."` / `"/"` / drive root).

```she
fn Path::dir(p: String) String
```

_Defined at [`std/path.she:37`](https://github.com/jeromew21/she/blob/main/std/path.she#L37)_

### `Path::base`

Returns the final path component (filename) of `p`.

```she
fn Path::base(p: String) String
```

_Defined at [`std/path.she:53`](https://github.com/jeromew21/she/blob/main/std/path.she#L53)_

### `Path::ext`

Returns the file extension (including leading `.`) or `""`.

```she
fn Path::ext(p: String) String
```

_Defined at [`std/path.she:71`](https://github.com/jeromew21/she/blob/main/std/path.she#L71)_

### `Path::join`

Joins two path segments using the native OS separator (`Path::sep()`).
If `b` is absolute, `b` is returned directly.

```she
import "std/path.she";

p := Path::join("src", "main.she"); // "src/main.she" (or "src\\main.she" on Windows)
print(Path::dir(p));                // "src"
print(Path::base(p));               // "main.she"
print(Path::ext(p));                // ".she"
```

```she
fn Path::join(a: String, b: String) String
```

_Defined at [`std/path.she:94`](https://github.com/jeromew21/she/blob/main/std/path.she#L94)_

### `Path::join_all`

Joins a list of path segments left-to-right using `Path::join`.

```she
import "std/path.she";

p := Path::join_all(["src", "app", "main.she"]);
```

```she
fn Path::join_all(parts: [String]) String
```

_Defined at [`std/path.she:112`](https://github.com/jeromew21/she/blob/main/std/path.she#L112)_

### `Path::normalize`

Lexically normalizes `p`: collapses repeated separators, resolves `.` and `..`,
and converts separators to `Path::sep()`.

```she
import "std/path.she";

clean := Path::normalize("src//app/../lib/./util.she"); // "src/lib/util.she"
```

```she
fn Path::normalize(p: String) String
```

_Defined at [`std/path.she:134`](https://github.com/jeromew21/she/blob/main/std/path.she#L134)_
