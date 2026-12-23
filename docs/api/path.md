# `std/path.she`

std/path.she - Filesystem path manipulation helpers

```she
import "std/path.she";
```

## Functions

### `path_dir`

Returns the parent directory of `p` (or `"."` / `"/"`).

```she
fn path_dir(p: String) String
```

_Defined at [`std/path.she:5`](../../std/path.she#L5)_

### `path_base`

Returns the final path component (filename) of `p`.

```she
fn path_base(p: String) String
```

_Defined at [`std/path.she:18`](../../std/path.she#L18)_

### `path_ext`

Returns the file extension (including leading `.`) or `""`.

```she
fn path_ext(p: String) String
```

_Defined at [`std/path.she:30`](../../std/path.she#L30)_

### `path_join`

Joins two path segments with `/` when needed.

```she
fn path_join(a: String, b: String) String
```

_Defined at [`std/path.she:43`](../../std/path.she#L43)_
