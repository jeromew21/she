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

_Defined at [`std/os.she:6`](https://github.com/jeromew21/she/blob/main/std/os.she#L6)_

## Functions

### `Os::args`

Returns the command-line arguments passed to the program.

```she
fn Os::args() [String]
```

_Defined at [`std/os.she:12`](https://github.com/jeromew21/she/blob/main/std/os.she#L12)_

### `Os::exec`

Executes a shell command and returns its exit code.

```she
fn Os::exec(cmd: String) Int
```

_Defined at [`std/os.she:17`](https://github.com/jeromew21/she/blob/main/std/os.she#L17)_

### `Os::exec_parallel`

Executes a list of shell commands in parallel and returns 0 if all succeed, or the first non-zero exit code.

```she
rc := Os::exec_parallel(["cc -c a.c -o a.o", "cc -c b.c -o b.o"]);
```

```she
fn Os::exec_parallel(cmds: [String]) Int
```

_Defined at [`std/os.she:28`](https://github.com/jeromew21/she/blob/main/std/os.she#L28)_

### `Os::exec_output`

Executes a shell command and captures its exit code and output.

```she
res := Os::exec_output("git rev-parse --short HEAD");
if res.code == 0 { println(res.output); }
```

```she
fn Os::exec_output(cmd: String) OsOutput
```

_Defined at [`std/os.she:38`](https://github.com/jeromew21/she/blob/main/std/os.she#L38)_

### `Os::getenv`

Returns the value of environment variable `name`, or `null` if unset.

```she
fn Os::getenv(name: String) ?String
```

_Defined at [`std/os.she:46`](https://github.com/jeromew21/she/blob/main/std/os.she#L46)_

### `Os::setenv`

```she
fn Os::setenv(name: String, val: String) Bool
```

_Defined at [`std/os.she:50`](https://github.com/jeromew21/she/blob/main/std/os.she#L50)_

### `Os::cwd`

```she
fn Os::cwd() String
```

_Defined at [`std/os.she:54`](https://github.com/jeromew21/she/blob/main/std/os.she#L54)_

### `Os::chdir`

```she
fn Os::chdir(path: String) ! Error
```

_Defined at [`std/os.she:58`](https://github.com/jeromew21/she/blob/main/std/os.she#L58)_

### `Os::mkdir`

```she
fn Os::mkdir(path: String) ! Error
```

_Defined at [`std/os.she:64`](https://github.com/jeromew21/she/blob/main/std/os.she#L64)_

### `Os::mkdir_all`

```she
fn Os::mkdir_all(path: String) ! Error
```

_Defined at [`std/os.she:70`](https://github.com/jeromew21/she/blob/main/std/os.she#L70)_

### `Os::remove`

```she
fn Os::remove(path: String) ! Error
```

_Defined at [`std/os.she:100`](https://github.com/jeromew21/she/blob/main/std/os.she#L100)_

### `Os::rename`

```she
fn Os::rename(old_path: String, new_path: String) ! Error
```

_Defined at [`std/os.she:106`](https://github.com/jeromew21/she/blob/main/std/os.she#L106)_

### `Os::listdir`

```she
fn Os::listdir(path: String) [String]
```

_Defined at [`std/os.she:112`](https://github.com/jeromew21/she/blob/main/std/os.she#L112)_

### `Os::is_dir`

```she
fn Os::is_dir(path: String) Bool
```

_Defined at [`std/os.she:116`](https://github.com/jeromew21/she/blob/main/std/os.she#L116)_

### `Os::is_file`

```she
fn Os::is_file(path: String) Bool
```

_Defined at [`std/os.she:120`](https://github.com/jeromew21/she/blob/main/std/os.she#L120)_

### `Os::pid`

```she
fn Os::pid() Int
```

_Defined at [`std/os.she:124`](https://github.com/jeromew21/she/blob/main/std/os.she#L124)_

### `Os::platform`

```she
fn Os::platform() String
```

_Defined at [`std/os.she:128`](https://github.com/jeromew21/she/blob/main/std/os.she#L128)_

### `Os::arch`

```she
fn Os::arch() String
```

_Defined at [`std/os.she:132`](https://github.com/jeromew21/she/blob/main/std/os.she#L132)_

### `Os::exit`

```she
fn Os::exit(code: Int)
```

_Defined at [`std/os.she:136`](https://github.com/jeromew21/she/blob/main/std/os.she#L136)_
