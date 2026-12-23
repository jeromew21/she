# `std/build.she`

std/build.she - Pure-she Zig-style build system

```she
import "std/build.she";
```

## Types

### `BuildTarget` (Struct)

```she
BuildTarget :: struct {
    name: String,
    root: String,
    out_path: String,
    opt_flag: String,
    c_files: [String],
    extra_flags: [String],
}
```

_Defined at [`std/build.she:10`](../../std/build.she#L10)_

### `BuildStep` (Struct)

```she
BuildStep :: struct {
    name: String,
    desc: String,
    action: fn(),
}
```

_Defined at [`std/build.she:19`](../../std/build.she#L19)_

### `Build` (Struct)

```she
Build :: struct {
    shec: String,
    step_name: String,
    show_help: Bool,
    force: Bool,
    options: Map[String, String],
    targets: [BuildTarget],
    steps: [BuildStep],
    test_dirs: [String],
    pass_args: [String],
}
```

_Defined at [`std/build.she:25`](../../std/build.she#L25)_

## Functions

### `set_str_box`

```she
fn set_str_box(s: String, box: [String])
```

_Defined at [`std/build.she:37`](../../std/build.she#L37)_

### `unwrap_str_or`

```she
fn unwrap_str_or(opt: ?String, fallback: String) String
```

_Defined at [`std/build.she:39`](../../std/build.she#L39)_

### `Build::init`

```she
fn Build::init() Build
```

_Defined at [`std/build.she:45`](../../std/build.she#L45)_

### `Build::option`

```she
fn Build::option(b: Build, key: String, fallback: String) String
```

_Defined at [`std/build.she:102`](../../std/build.she#L102)_

### `Build::has_flag`

```she
fn Build::has_flag(b: Build, key: String) Bool
```

_Defined at [`std/build.she:106`](../../std/build.she#L106)_

### `Build::exe`

```she
fn Build::exe(b: Build, name: String, root: String) BuildTarget
```

_Defined at [`std/build.she:110`](../../std/build.she#L110)_

### `BuildTarget::out`

```she
fn BuildTarget::out(t: BuildTarget, path: String) BuildTarget
```

_Defined at [`std/build.she:123`](../../std/build.she#L123)_

### `BuildTarget::opt`

```she
fn BuildTarget::opt(t: BuildTarget, flag: String) BuildTarget
```

_Defined at [`std/build.she:128`](../../std/build.she#L128)_

### `BuildTarget::c_src`

```she
fn BuildTarget::c_src(t: BuildTarget, path: String) BuildTarget
```

_Defined at [`std/build.she:137`](../../std/build.she#L137)_

### `BuildTarget::flags`

```she
fn BuildTarget::flags(t: BuildTarget, f: String) BuildTarget
```

_Defined at [`std/build.she:142`](../../std/build.she#L142)_

### `Build::step`

```she
fn Build::step(b: Build, name: String, desc: String, action: fn())
```

_Defined at [`std/build.she:147`](../../std/build.she#L147)_

### `Build::test_dir`

```she
fn Build::test_dir(b: Build, dir: String)
```

_Defined at [`std/build.she:152`](../../std/build.she#L152)_

### `build_needs_rebuild`

```she
fn build_needs_rebuild(t: BuildTarget, force: Bool) Bool
```

_Defined at [`std/build.she:156`](../../std/build.she#L156)_

### `Build::build_target`

```she
fn Build::build_target(b: Build, t: BuildTarget) Bool
```

_Defined at [`std/build.she:168`](../../std/build.she#L168)_

### `Build::run_target`

```she
fn Build::run_target(b: Build, t: BuildTarget) Int
```

_Defined at [`std/build.she:185`](../../std/build.she#L185)_

### `run_test_dir_parallel`

```she
fn run_test_dir_parallel(shec: String, dir: String) Bool
```

_Defined at [`std/build.she:194`](../../std/build.she#L194)_

### `Build::finish`

```she
fn Build::finish(b: Build)
```

_Defined at [`std/build.she:281`](../../std/build.she#L281)_
