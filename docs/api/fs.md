# `std/fs.she`

std/fs.she - Filesystem read, write, existence, and mtime helpers

```she
import "std/fs.she";
```

## Types

### `FsError` (Struct)

Filesystem error carrying the failing path.

```she
FsError :: struct {
    using base: ErrorBase,
    path: String,
}
```

_Defined at [`std/fs.she:5`](../../std/fs.she#L5)_

## Functions

### `FsError::message`

Formats `FsError` as `"<msg>: <path>"` (or `<msg>` if `path` is empty).

```she
fn FsError::message(e: FsError) String
```

_Defined at [`std/fs.she:11`](../../std/fs.she#L11)_

### `fs_set_str_box`

```she
fn fs_set_str_box(s: String, box: [String])
```

_Defined at [`std/fs.she:18`](../../std/fs.she#L18)_

### `Fs::read_file`

Reads an entire file into a `String`, or returns an `Error` if it cannot be opened.

```she
fn Fs::read_file(path: String) String ! Error
```

_Defined at [`std/fs.she:23`](../../std/fs.she#L23)_

### `Fs::write_file`

Writes `content` to `path`, returning an `Error` on failure.

```she
fn Fs::write_file(path: String, content: String) ! Error
```

_Defined at [`std/fs.she:36`](../../std/fs.she#L36)_

### `Fs::exists`

Returns `true` if `path` exists on disk.

```she
fn Fs::exists(path: String) Bool
```

_Defined at [`std/fs.she:45`](../../std/fs.she#L45)_

### `Fs::mtime`

Returns the modification timestamp (seconds) of `path`, or `-1` if missing.

```she
fn Fs::mtime(path: String) Int
```

_Defined at [`std/fs.she:50`](../../std/fs.she#L50)_
