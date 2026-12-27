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

_Defined at [`std/os.she:7`](https://github.com/jeromew21/she/blob/main/std/os.she#L7)_

## Functions

### `Os::args`

Returns the command-line arguments passed to the program.

```she
fn Os::args() [String]
```

_Defined at [`std/os.she:13`](https://github.com/jeromew21/she/blob/main/std/os.she#L13)_

### `Os::input`

Reads a single line from standard input (without the trailing newline),
or returns `null` on EOF.

```she
import "std/os.she";

line := Os::input() ?? "";
```

```she
fn Os::input() ?String
```

_Defined at [`std/os.she:25`](https://github.com/jeromew21/she/blob/main/std/os.she#L25)_

### `Os::exec`

Executes a shell command and returns its exit code.

```she
fn Os::exec(cmd: String) Int
```

_Defined at [`std/os.she:30`](https://github.com/jeromew21/she/blob/main/std/os.she#L30)_

### `Os::exec_parallel`

Executes a list of shell commands in parallel and returns 0 if all succeed, or the first non-zero exit code.

```she
rc := Os::exec_parallel(["cc -c a.c -o a.o", "cc -c b.c -o b.o"]);
```

```she
fn Os::exec_parallel(cmds: [String]) Int
```

_Defined at [`std/os.she:39`](https://github.com/jeromew21/she/blob/main/std/os.she#L39)_

### `Os::exec_output`

Executes a shell command and captures its exit code and output.

```she
res := Os::exec_output("git rev-parse --short HEAD");
if res.code == 0 { println(res.output); }
```

```she
fn Os::exec_output(cmd: String) OsOutput
```

_Defined at [`std/os.she:63`](https://github.com/jeromew21/she/blob/main/std/os.she#L63)_

### `Os::getenv`

```she
fn Os::getenv(name: String) ?String
```

_Defined at [`std/os.she:86`](https://github.com/jeromew21/she/blob/main/std/os.she#L86)_

### `Os::setenv`

```she
fn Os::setenv(name: String, val: String) Bool
```

_Defined at [`std/os.she:93`](https://github.com/jeromew21/she/blob/main/std/os.she#L93)_

### `Os::cwd`

```she
fn Os::cwd() String
```

_Defined at [`std/os.she:98`](https://github.com/jeromew21/she/blob/main/std/os.she#L98)_

### `Os::chdir`

```she
fn Os::chdir(path: String) ! Error
```

_Defined at [`std/os.she:102`](https://github.com/jeromew21/she/blob/main/std/os.she#L102)_

### `Os::mkdir`

```she
fn Os::mkdir(path: String) ! Error
```

_Defined at [`std/os.she:108`](https://github.com/jeromew21/she/blob/main/std/os.she#L108)_

### `Os::mkdir_all`

```she
fn Os::mkdir_all(path: String) ! Error
```

_Defined at [`std/os.she:114`](https://github.com/jeromew21/she/blob/main/std/os.she#L114)_

### `Os::remove`

```she
fn Os::remove(path: String) ! Error
```

_Defined at [`std/os.she:145`](https://github.com/jeromew21/she/blob/main/std/os.she#L145)_

### `Os::rename`

```she
fn Os::rename(old_path: String, new_path: String) ! Error
```

_Defined at [`std/os.she:152`](https://github.com/jeromew21/she/blob/main/std/os.she#L152)_

### `Os::listdir`

```she
fn Os::listdir(path: String) [String]
```

_Defined at [`std/os.she:158`](https://github.com/jeromew21/she/blob/main/std/os.she#L158)_

### `Os::is_dir`

```she
fn Os::is_dir(path: String) Bool
```

_Defined at [`std/os.she:162`](https://github.com/jeromew21/she/blob/main/std/os.she#L162)_

### `Os::is_file`

```she
fn Os::is_file(path: String) Bool
```

_Defined at [`std/os.she:166`](https://github.com/jeromew21/she/blob/main/std/os.she#L166)_

### `Os::pid`

```she
fn Os::pid() Int
```

_Defined at [`std/os.she:170`](https://github.com/jeromew21/she/blob/main/std/os.she#L170)_

### `Os::platform`

```she
fn Os::platform() String
```

_Defined at [`std/os.she:174`](https://github.com/jeromew21/she/blob/main/std/os.she#L174)_

### `Os::arch`

```she
fn Os::arch() String
```

_Defined at [`std/os.she:178`](https://github.com/jeromew21/she/blob/main/std/os.she#L178)_

### `Os::exit`

```she
fn Os::exit(code: Int)
```

_Defined at [`std/os.she:182`](https://github.com/jeromew21/she/blob/main/std/os.she#L182)_
