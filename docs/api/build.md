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

### `BuildPkg` (Struct)

```she
BuildPkg :: struct {
    name: String,
    local_path: String,
    git_url: String,
    git_ref: String,
    subdir: String,
}
```

_Defined at [`std/build.she:26`](https://github.com/jeromew21/she/blob/main/std/build.she#L26)_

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
    pkgs: [BuildPkg],
    deps_dir: String,
    lock_file: String,
    test_dirs: [String],
    pass_args: [String],
}
```

_Defined at [`std/build.she:34`](https://github.com/jeromew21/she/blob/main/std/build.she#L34)_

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

_Defined at [`std/build.she:58`](https://github.com/jeromew21/she/blob/main/std/build.she#L58)_

### `Build::option`

```she
fn Build::option(b: Build, key: String, fallback: String) String
```

_Defined at [`std/build.she:125`](https://github.com/jeromew21/she/blob/main/std/build.she#L125)_

### `Build::has_flag`

```she
fn Build::has_flag(b: Build, key: String) Bool
```

_Defined at [`std/build.she:129`](https://github.com/jeromew21/she/blob/main/std/build.she#L129)_

### `Build::exe`

```she
fn Build::exe(b: Build, name: String, root: String) BuildTarget
```

_Defined at [`std/build.she:133`](https://github.com/jeromew21/she/blob/main/std/build.she#L133)_

### `BuildTarget::out`

Sets the output binary path for `t` (auto-appends `.exe` on Windows).

```she
fn BuildTarget::out(t: BuildTarget, path: String) BuildTarget
```

_Defined at [`std/build.she:151`](https://github.com/jeromew21/she/blob/main/std/build.she#L151)_

### `BuildTarget::opt`

```she
fn BuildTarget::opt(t: BuildTarget, flag: String) BuildTarget
```

_Defined at [`std/build.she:160`](https://github.com/jeromew21/she/blob/main/std/build.she#L160)_

### `BuildTarget::c_src`

```she
fn BuildTarget::c_src(t: BuildTarget, path: String) BuildTarget
```

_Defined at [`std/build.she:169`](https://github.com/jeromew21/she/blob/main/std/build.she#L169)_

### `BuildTarget::flags`

```she
fn BuildTarget::flags(t: BuildTarget, f: String) BuildTarget
```

_Defined at [`std/build.she:174`](https://github.com/jeromew21/she/blob/main/std/build.she#L174)_

### `Build::step`

```she
fn Build::step(b: Build, name: String, desc: String, action: fn())
```

_Defined at [`std/build.she:179`](https://github.com/jeromew21/she/blob/main/std/build.she#L179)_

### `Build::test_dir`

```she
fn Build::test_dir(b: Build, dir: String)
```

_Defined at [`std/build.she:184`](https://github.com/jeromew21/she/blob/main/std/build.she#L184)_

### `Build::remove_dir`

Recursively removes `path` if it exists (cross-platform).

```she
fn Build::remove_dir(b: Build, path: String)
```

_Defined at [`std/build.she:196`](https://github.com/jeromew21/she/blob/main/std/build.she#L196)_

### `build_collect_she_deps`

```she
fn build_collect_she_deps(shec: String, root: String) [String]
```

_Defined at [`std/build.she:230`](https://github.com/jeromew21/she/blob/main/std/build.she#L230)_

### `build_needs_rebuild`

```she
fn build_needs_rebuild(shec: String, t: BuildTarget, force: Bool) Bool
```

_Defined at [`std/build.she:260`](https://github.com/jeromew21/she/blob/main/std/build.she#L260)_

### `Build::build_target`

```she
fn Build::build_target(b: Build, t: BuildTarget) Bool
```

_Defined at [`std/build.she:275`](https://github.com/jeromew21/she/blob/main/std/build.she#L275)_

### `Build::run_target`

```she
fn Build::run_target(b: Build, t: BuildTarget) Int
```

_Defined at [`std/build.she:297`](https://github.com/jeromew21/she/blob/main/std/build.she#L297)_

### `Build::pkg`

Declares a package dependency resolved into `.she-deps/<name>` and pinned in `she.lock`.

```she
b.pkg("mathx").path("../mathx");
b.pkg("http_utils").git("https://github.com/user/http_utils.git").tag("v1.2.0");
```

```she
fn Build::pkg(b: Build, name: String) BuildPkg
```

_Defined at [`std/build.she:401`](https://github.com/jeromew21/she/blob/main/std/build.she#L401)_

### `BuildPkg::path`

Configures `p` as a local path dependency.

```she
fn BuildPkg::path(p: BuildPkg, dir: String) BuildPkg
```

_Defined at [`std/build.she:414`](https://github.com/jeromew21/she/blob/main/std/build.she#L414)_

### `BuildPkg::git`

Configures `p` as a Git repository dependency.

```she
fn BuildPkg::git(p: BuildPkg, url: String) BuildPkg
```

_Defined at [`std/build.she:420`](https://github.com/jeromew21/she/blob/main/std/build.she#L420)_

### `BuildPkg::tag`

Pins a Git dependency to a specific tag.

```she
fn BuildPkg::tag(p: BuildPkg, t: String) BuildPkg
```

_Defined at [`std/build.she:426`](https://github.com/jeromew21/she/blob/main/std/build.she#L426)_

### `BuildPkg::branch`

Pins a Git dependency to a specific branch.

```she
fn BuildPkg::branch(p: BuildPkg, br: String) BuildPkg
```

_Defined at [`std/build.she:432`](https://github.com/jeromew21/she/blob/main/std/build.she#L432)_

### `BuildPkg::rev`

Pins a Git dependency to a specific commit revision.

```she
fn BuildPkg::rev(p: BuildPkg, r: String) BuildPkg
```

_Defined at [`std/build.she:438`](https://github.com/jeromew21/she/blob/main/std/build.she#L438)_

### `BuildPkg::subdir`

Selects a subdirectory inside the dependency as the package root.

```she
fn BuildPkg::subdir(p: BuildPkg, sub: String) BuildPkg
```

_Defined at [`std/build.she:444`](https://github.com/jeromew21/she/blob/main/std/build.she#L444)_

### `Build::sync_deps`

Resolves all declared `b.pkg(...)` dependencies into `.she-deps/` and updates `she.lock`.

```she
fn Build::sync_deps(b: Build, update: Bool) Bool
```

_Defined at [`std/build.she:490`](https://github.com/jeromew21/she/blob/main/std/build.she#L490)_

### `Build::finish`

```she
fn Build::finish(b: Build)
```

_Defined at [`std/build.she:581`](https://github.com/jeromew21/she/blob/main/std/build.she#L581)_
