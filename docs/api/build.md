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

_Defined at [`std/build.she:10`](https://github.com/jeromew21/she/blob/main/std/build.she#L10)_

### `BuildStep` (Struct)

```she
BuildStep :: struct {
    name: String,
    desc: String,
    action: fn(),
}
```

_Defined at [`std/build.she:19`](https://github.com/jeromew21/she/blob/main/std/build.she#L19)_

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

_Defined at [`std/build.she:25`](https://github.com/jeromew21/she/blob/main/std/build.she#L25)_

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

_Defined at [`std/build.she:46`](https://github.com/jeromew21/she/blob/main/std/build.she#L46)_

### `Build::option`

```she
fn Build::option(b: Build, key: String, fallback: String) String
```

_Defined at [`std/build.she:103`](https://github.com/jeromew21/she/blob/main/std/build.she#L103)_

### `Build::has_flag`

```she
fn Build::has_flag(b: Build, key: String) Bool
```

_Defined at [`std/build.she:107`](https://github.com/jeromew21/she/blob/main/std/build.she#L107)_

### `Build::exe`

```she
fn Build::exe(b: Build, name: String, root: String) BuildTarget
```

_Defined at [`std/build.she:111`](https://github.com/jeromew21/she/blob/main/std/build.she#L111)_

### `BuildTarget::out`

Sets the output binary path for `t` (auto-appends `.exe` on Windows).

```she
fn BuildTarget::out(t: BuildTarget, path: String) BuildTarget
```

_Defined at [`std/build.she:129`](https://github.com/jeromew21/she/blob/main/std/build.she#L129)_

### `BuildTarget::opt`

```she
fn BuildTarget::opt(t: BuildTarget, flag: String) BuildTarget
```

_Defined at [`std/build.she:138`](https://github.com/jeromew21/she/blob/main/std/build.she#L138)_

### `BuildTarget::c_src`

```she
fn BuildTarget::c_src(t: BuildTarget, path: String) BuildTarget
```

_Defined at [`std/build.she:147`](https://github.com/jeromew21/she/blob/main/std/build.she#L147)_

### `BuildTarget::flags`

```she
fn BuildTarget::flags(t: BuildTarget, f: String) BuildTarget
```

_Defined at [`std/build.she:152`](https://github.com/jeromew21/she/blob/main/std/build.she#L152)_

### `Build::step`

```she
fn Build::step(b: Build, name: String, desc: String, action: fn())
```

_Defined at [`std/build.she:157`](https://github.com/jeromew21/she/blob/main/std/build.she#L157)_

### `Build::test_dir`

```she
fn Build::test_dir(b: Build, dir: String)
```

_Defined at [`std/build.she:162`](https://github.com/jeromew21/she/blob/main/std/build.she#L162)_

### `Build::remove_dir`

Recursively removes `path` if it exists (cross-platform).

```she
fn Build::remove_dir(b: Build, path: String)
```

_Defined at [`std/build.she:174`](https://github.com/jeromew21/she/blob/main/std/build.she#L174)_

### `build_collect_she_deps`

```she
fn build_collect_she_deps(shec: String, root: String) [String]
```

_Defined at [`std/build.she:208`](https://github.com/jeromew21/she/blob/main/std/build.she#L208)_

### `build_needs_rebuild`

```she
fn build_needs_rebuild(shec: String, t: BuildTarget, force: Bool) Bool
```

_Defined at [`std/build.she:238`](https://github.com/jeromew21/she/blob/main/std/build.she#L238)_

### `Build::build_target`

```she
fn Build::build_target(b: Build, t: BuildTarget) Bool
```

_Defined at [`std/build.she:253`](https://github.com/jeromew21/she/blob/main/std/build.she#L253)_

### `Build::run_target`

```she
fn Build::run_target(b: Build, t: BuildTarget) Int
```

_Defined at [`std/build.she:275`](https://github.com/jeromew21/she/blob/main/std/build.she#L275)_

### `Build::finish`

```she
fn Build::finish(b: Build)
```

_Defined at [`std/build.she:373`](https://github.com/jeromew21/she/blob/main/std/build.she#L373)_
