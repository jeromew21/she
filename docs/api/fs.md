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

_Defined at [`std/fs.she:5`](https://github.com/jeromew21/she/blob/main/std/fs.she#L5)_

## Functions

### `FsError::message`

Formats `FsError` as `"<msg>: <path>"` (or `<msg>` if `path` is empty).

```she
fn FsError::message(e: FsError) String
```

_Defined at [`std/fs.she:11`](https://github.com/jeromew21/she/blob/main/std/fs.she#L11)_

### `Fs::read_file`

Reads the entire UTF-8 contents of `path`, or returns `FsError`.

```she
text := Fs::read_file("notes.txt") catch "";
```

```she
fn Fs::read_file(path: String) String ! Error
```

_Defined at [`std/fs.she:23`](https://github.com/jeromew21/she/blob/main/std/fs.she#L23)_

### `Fs::write_file`

Writes `content` to `path`, returning an `Error` on failure.

```she
fn Fs::write_file(path: String, content: String) ! Error
```

_Defined at [`std/fs.she:34`](https://github.com/jeromew21/she/blob/main/std/fs.she#L34)_

### `Fs::read_bytes`

Reads an entire file as raw bytes (`[Int]` in `0..255`), or returns an `Error`.

```she
fn Fs::read_bytes(path: String) [Int] ! Error
```

_Defined at [`std/fs.she:43`](https://github.com/jeromew21/she/blob/main/std/fs.she#L43)_

### `Fs::write_bytes`

Writes raw bytes (`[Int]` in `0..255`) to `path`, returning an `Error` on failure.

```she
fn Fs::write_bytes(path: String, bytes: [Int]) ! Error
```

_Defined at [`std/fs.she:55`](https://github.com/jeromew21/she/blob/main/std/fs.she#L55)_

### `Fs::exists`

Returns `true` if `path` exists on disk.

```she
fn Fs::exists(path: String) Bool
```

_Defined at [`std/fs.she:64`](https://github.com/jeromew21/she/blob/main/std/fs.she#L64)_

### `Fs::mtime`

Returns the modification timestamp (seconds) of `path`, or `-1` if missing.

```she
fn Fs::mtime(path: String) Int
```

_Defined at [`std/fs.she:69`](https://github.com/jeromew21/she/blob/main/std/fs.she#L69)_
