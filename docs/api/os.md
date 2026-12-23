# `std/os.she`

std/os.she - OS process execution, environment, filesystem, and platform utilities

```she
import "std/os.she";
```

## Types

### `OsOutput` (Struct)

Captured exit code and stdout/stderr from `Os::exec_output`.

```she
OsOutput :: struct {
    code: Int,
    output: String,
}
```

_Defined at [`std/os.she:6`](../../std/os.she#L6)_

## Functions

### `Os::args`

Returns the command-line arguments passed to the program.

```she
fn Os::args() [String]
```

_Defined at [`std/os.she:12`](../../std/os.she#L12)_

### `Os::exec`

Executes a shell command and returns its exit code.

```she
fn Os::exec(cmd: String) Int
```

_Defined at [`std/os.she:17`](../../std/os.she#L17)_

### `Os::exec_output`

Executes a shell command and captures its exit code and output.

```she
fn Os::exec_output(cmd: String) OsOutput
```

_Defined at [`std/os.she:22`](../../std/os.she#L22)_

### `Os::getenv`

Returns the value of environment variable `name`, or `null` if unset.

```she
fn Os::getenv(name: String) ?String
```

_Defined at [`std/os.she:30`](../../std/os.she#L30)_

### `Os::getenv_or`

Returns the value of environment variable `name`, or `fallback` if unset.

```she
fn Os::getenv_or(name: String, fallback: String) String
```

_Defined at [`std/os.she:35`](../../std/os.she#L35)_

### `os_set_tmp_str`

```she
fn os_set_tmp_str(s: String)
```

_Defined at [`std/os.she:40`](../../std/os.she#L40)_

### `os_unwrap_str`

```she
fn os_unwrap_str(v: ?String, fallback: String) String
```

_Defined at [`std/os.she:44`](../../std/os.she#L44)_

### `Os::setenv`

```she
fn Os::setenv(name: String, val: String) Bool
```

_Defined at [`std/os.she:51`](../../std/os.she#L51)_

### `Os::cwd`

```she
fn Os::cwd() String
```

_Defined at [`std/os.she:55`](../../std/os.she#L55)_

### `Os::chdir`

```she
fn Os::chdir(path: String) ! Error
```

_Defined at [`std/os.she:59`](../../std/os.she#L59)_

### `Os::mkdir`

```she
fn Os::mkdir(path: String) ! Error
```

_Defined at [`std/os.she:65`](../../std/os.she#L65)_

### `Os::mkdir_all`

```she
fn Os::mkdir_all(path: String) ! Error
```

_Defined at [`std/os.she:71`](../../std/os.she#L71)_

### `Os::remove`

```she
fn Os::remove(path: String) ! Error
```

_Defined at [`std/os.she:96`](../../std/os.she#L96)_

### `Os::rename`

```she
fn Os::rename(old_path: String, new_path: String) ! Error
```

_Defined at [`std/os.she:102`](../../std/os.she#L102)_

### `Os::listdir`

```she
fn Os::listdir(path: String) [String]
```

_Defined at [`std/os.she:108`](../../std/os.she#L108)_

### `Os::is_dir`

```she
fn Os::is_dir(path: String) Bool
```

_Defined at [`std/os.she:112`](../../std/os.she#L112)_

### `Os::is_file`

```she
fn Os::is_file(path: String) Bool
```

_Defined at [`std/os.she:116`](../../std/os.she#L116)_

### `Os::pid`

```she
fn Os::pid() Int
```

_Defined at [`std/os.she:120`](../../std/os.she#L120)_

### `Os::platform`

```she
fn Os::platform() String
```

_Defined at [`std/os.she:124`](../../std/os.she#L124)_

### `Os::arch`

```she
fn Os::arch() String
```

_Defined at [`std/os.she:128`](../../std/os.she#L128)_

### `Os::exit`

```she
fn Os::exit(code: Int)
```

_Defined at [`std/os.she:132`](../../std/os.she#L132)_
