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

_Defined at [`std/build.she:11`](https://github.com/jeromew21/she/blob/main/std/build.she#L11)_

### `BuildStep` (Struct)

```she
BuildStep :: struct {
    name: String,
    desc: String,
    action: fn(),
}
```

_Defined at [`std/build.she:20`](https://github.com/jeromew21/she/blob/main/std/build.she#L20)_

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

_Defined at [`std/build.she:26`](https://github.com/jeromew21/she/blob/main/std/build.she#L26)_

## Functions

### `Build::init`

Initializes a `Build` context from CLI flags (`-Dopt=...`, `-Dforce`, step name).

```she
import "std/build.she";
b := Build::init();
b.exe("app", "src/main.she").out("build/app");
b.test_dir("test");
b.finish();
```

```she
fn Build::init() Build
```

_Defined at [`std/build.she:47`](https://github.com/jeromew21/she/blob/main/std/build.she#L47)_

### `Build::option`

```she
fn Build::option(b: Build, key: String, fallback: String) String
```

_Defined at [`std/build.she:111`](https://github.com/jeromew21/she/blob/main/std/build.she#L111)_

### `Build::has_flag`

```she
fn Build::has_flag(b: Build, key: String) Bool
```

_Defined at [`std/build.she:115`](https://github.com/jeromew21/she/blob/main/std/build.she#L115)_

### `Build::exe`

```she
fn Build::exe(b: Build, name: String, root: String) BuildTarget
```

_Defined at [`std/build.she:119`](https://github.com/jeromew21/she/blob/main/std/build.she#L119)_

### `BuildTarget::out`

Sets the output binary path for `t` (auto-appends `.exe` on Windows).

```she
fn BuildTarget::out(t: BuildTarget, path: String) BuildTarget
```

_Defined at [`std/build.she:137`](https://github.com/jeromew21/she/blob/main/std/build.she#L137)_

### `BuildTarget::opt`

```she
fn BuildTarget::opt(t: BuildTarget, flag: String) BuildTarget
```

_Defined at [`std/build.she:146`](https://github.com/jeromew21/she/blob/main/std/build.she#L146)_

### `BuildTarget::c_src`

```she
fn BuildTarget::c_src(t: BuildTarget, path: String) BuildTarget
```

_Defined at [`std/build.she:155`](https://github.com/jeromew21/she/blob/main/std/build.she#L155)_

### `BuildTarget::flags`

```she
fn BuildTarget::flags(t: BuildTarget, f: String) BuildTarget
```

_Defined at [`std/build.she:160`](https://github.com/jeromew21/she/blob/main/std/build.she#L160)_

### `Build::step`

```she
fn Build::step(b: Build, name: String, desc: String, action: fn())
```

_Defined at [`std/build.she:165`](https://github.com/jeromew21/she/blob/main/std/build.she#L165)_

### `Build::test_dir`

```she
fn Build::test_dir(b: Build, dir: String)
```

_Defined at [`std/build.she:170`](https://github.com/jeromew21/she/blob/main/std/build.she#L170)_

### `Build::remove_dir`

Recursively removes `path` if it exists (cross-platform).

```she
fn Build::remove_dir(b: Build, path: String)
```

_Defined at [`std/build.she:182`](https://github.com/jeromew21/she/blob/main/std/build.she#L182)_

### `build_collect_she_deps`

```she
fn build_collect_she_deps(shec: String, root: String) [String]
```

_Defined at [`std/build.she:216`](https://github.com/jeromew21/she/blob/main/std/build.she#L216)_

### `build_needs_rebuild`

```she
fn build_needs_rebuild(shec: String, t: BuildTarget, force: Bool) Bool
```

_Defined at [`std/build.she:246`](https://github.com/jeromew21/she/blob/main/std/build.she#L246)_

### `Build::build_target`

```she
fn Build::build_target(b: Build, t: BuildTarget) Bool
```

_Defined at [`std/build.she:261`](https://github.com/jeromew21/she/blob/main/std/build.she#L261)_

### `Build::run_target`

```she
fn Build::run_target(b: Build, t: BuildTarget) Int
```

_Defined at [`std/build.she:283`](https://github.com/jeromew21/she/blob/main/std/build.she#L283)_

### `Build::finish`

```she
fn Build::finish(b: Build)
```

_Defined at [`std/build.she:381`](https://github.com/jeromew21/she/blob/main/std/build.she#L381)_
