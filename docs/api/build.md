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
    target_name: String,
    shell_file: String,
    use_raylib_flag: Bool,
    use_imgui_flag: Bool,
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

_Defined at [`std/build.she:24`](https://github.com/jeromew21/she/blob/main/std/build.she#L24)_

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

_Defined at [`std/build.she:30`](https://github.com/jeromew21/she/blob/main/std/build.she#L30)_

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

_Defined at [`std/build.she:38`](https://github.com/jeromew21/she/blob/main/std/build.she#L38)_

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

_Defined at [`std/build.she:62`](https://github.com/jeromew21/she/blob/main/std/build.she#L62)_

### `Build::option`

```she
fn Build::option(b: Build, key: String, fallback: String) String
```

_Defined at [`std/build.she:133`](https://github.com/jeromew21/she/blob/main/std/build.she#L133)_

### `Build::has_flag`

```she
fn Build::has_flag(b: Build, key: String) Bool
```

_Defined at [`std/build.she:137`](https://github.com/jeromew21/she/blob/main/std/build.she#L137)_

### `Build::exe`

```she
fn Build::exe(b: Build, name: String, root: String) BuildTarget
```

_Defined at [`std/build.she:141`](https://github.com/jeromew21/she/blob/main/std/build.she#L141)_

### `BuildTarget::out`

Sets the output binary path for `t` (auto-appends `.exe` on Windows).

```she
fn BuildTarget::out(t: BuildTarget, path: String) BuildTarget
```

_Defined at [`std/build.she:163`](https://github.com/jeromew21/she/blob/main/std/build.she#L163)_

### `BuildTarget::opt`

```she
fn BuildTarget::opt(t: BuildTarget, flag: String) BuildTarget
```

_Defined at [`std/build.she:172`](https://github.com/jeromew21/she/blob/main/std/build.she#L172)_

### `BuildTarget::c_src`

```she
fn BuildTarget::c_src(t: BuildTarget, path: String) BuildTarget
```

_Defined at [`std/build.she:181`](https://github.com/jeromew21/she/blob/main/std/build.she#L181)_

### `BuildTarget::flags`

```she
fn BuildTarget::flags(t: BuildTarget, f: String) BuildTarget
```

_Defined at [`std/build.she:186`](https://github.com/jeromew21/she/blob/main/std/build.she#L186)_

### `BuildTarget::target`

Sets the cross-compilation target (`"native"`, `"emscripten"`, or `"wasi"`).

```she
fn BuildTarget::target(t: BuildTarget, name: String) BuildTarget
```

_Defined at [`std/build.she:192`](https://github.com/jeromew21/she/blob/main/std/build.she#L192)_

### `BuildTarget::shell`

Sets the Emscripten HTML shell template (`--shell-file`).
If omitted on `"emscripten"` targets, `std/shell.html` is used automatically.

```she
fn BuildTarget::shell(t: BuildTarget, path: String) BuildTarget
```

_Defined at [`std/build.she:199`](https://github.com/jeromew21/she/blob/main/std/build.she#L199)_

### `BuildTarget::no_asyncify`

Disables Emscripten Asyncify instrumentation (`-s ASYNCIFY`) for web targets
that drive their frame loop via `Rl::run_loop(...)`.

```she
fn BuildTarget::no_asyncify(t: BuildTarget) BuildTarget
```

_Defined at [`std/build.she:206`](https://github.com/jeromew21/she/blob/main/std/build.she#L206)_

### `BuildTarget::embed_file`

Embeds a local file into the Emscripten virtual filesystem (`--embed-file src@vfs_path`).

```she
fn BuildTarget::embed_file(t: BuildTarget, src: String, vfs_path: String) BuildTarget
```

_Defined at [`std/build.she:212`](https://github.com/jeromew21/she/blob/main/std/build.she#L212)_

### `BuildTarget::use_raylib`

Links vendored Raylib (`std/external/raylib-6.2`) and `std/she_raylib.c`
automatically for the active platform (macOS, Linux, Windows, or Emscripten).

```she
fn BuildTarget::use_raylib(t: BuildTarget) BuildTarget
```

_Defined at [`std/build.she:219`](https://github.com/jeromew21/she/blob/main/std/build.she#L219)_

### `BuildTarget::use_imgui`

Links vendored Dear ImGui (`std/external/imgui-1.92.7`), `std/she_imgui.cpp`,
and Raylib automatically for the active platform.

```she
fn BuildTarget::use_imgui(t: BuildTarget) BuildTarget
```

_Defined at [`std/build.she:226`](https://github.com/jeromew21/she/blob/main/std/build.she#L226)_

### `Build::cpp_lib`

Compiles a list of C/C++ source files into a cached static library
`.she-cache/<name>/lib<name>.a` (rebuilds only when sources are newer or `-Dforce`).

```she
fn Build::cpp_lib(b: Build, name: String, srcs: [String], inc_dirs: [String], extra_cflags: String) String
```

_Defined at [`std/build.she:269`](https://github.com/jeromew21/she/blob/main/std/build.she#L269)_

### `Build::step`

```she
fn Build::step(b: Build, name: String, desc: String, action: fn())
```

_Defined at [`std/build.she:373`](https://github.com/jeromew21/she/blob/main/std/build.she#L373)_

### `Build::test_dir`

```she
fn Build::test_dir(b: Build, dir: String)
```

_Defined at [`std/build.she:378`](https://github.com/jeromew21/she/blob/main/std/build.she#L378)_

### `Build::remove_dir`

Recursively removes `path` if it exists (cross-platform).

```she
fn Build::remove_dir(b: Build, path: String)
```

_Defined at [`std/build.she:390`](https://github.com/jeromew21/she/blob/main/std/build.she#L390)_

### `build_collect_she_deps`

```she
fn build_collect_she_deps(shec: String, root: String) [String]
```

_Defined at [`std/build.she:424`](https://github.com/jeromew21/she/blob/main/std/build.she#L424)_

### `build_needs_rebuild`

```she
fn build_needs_rebuild(shec: String, t: BuildTarget, force: Bool) Bool
```

_Defined at [`std/build.she:454`](https://github.com/jeromew21/she/blob/main/std/build.she#L454)_

### `Build::build_target`

```she
fn Build::build_target(b: Build, t: BuildTarget) Bool
```

_Defined at [`std/build.she:474`](https://github.com/jeromew21/she/blob/main/std/build.she#L474)_

### `Build::run_target`

```she
fn Build::run_target(b: Build, t: BuildTarget) Int
```

_Defined at [`std/build.she:555`](https://github.com/jeromew21/she/blob/main/std/build.she#L555)_

### `Build::pkg`

Declares a package dependency resolved into `.she-deps/<name>` and pinned in `she.lock`.

```she
b.pkg("mathx").path("../mathx");
b.pkg("http_utils").git("https://github.com/user/http_utils.git").tag("v1.2.0");
```

```she
fn Build::pkg(b: Build, name: String) BuildPkg
```

_Defined at [`std/build.she:659`](https://github.com/jeromew21/she/blob/main/std/build.she#L659)_

### `BuildPkg::path`

Configures `p` as a local path dependency.

```she
fn BuildPkg::path(p: BuildPkg, dir: String) BuildPkg
```

_Defined at [`std/build.she:672`](https://github.com/jeromew21/she/blob/main/std/build.she#L672)_

### `BuildPkg::git`

Configures `p` as a Git repository dependency.

```she
fn BuildPkg::git(p: BuildPkg, url: String) BuildPkg
```

_Defined at [`std/build.she:678`](https://github.com/jeromew21/she/blob/main/std/build.she#L678)_

### `BuildPkg::tag`

Pins a Git dependency to a specific tag.

```she
fn BuildPkg::tag(p: BuildPkg, t: String) BuildPkg
```

_Defined at [`std/build.she:684`](https://github.com/jeromew21/she/blob/main/std/build.she#L684)_

### `BuildPkg::branch`

Pins a Git dependency to a specific branch.

```she
fn BuildPkg::branch(p: BuildPkg, br: String) BuildPkg
```

_Defined at [`std/build.she:690`](https://github.com/jeromew21/she/blob/main/std/build.she#L690)_

### `BuildPkg::rev`

Pins a Git dependency to a specific commit revision.

```she
fn BuildPkg::rev(p: BuildPkg, r: String) BuildPkg
```

_Defined at [`std/build.she:696`](https://github.com/jeromew21/she/blob/main/std/build.she#L696)_

### `BuildPkg::subdir`

Selects a subdirectory inside the dependency as the package root.

```she
fn BuildPkg::subdir(p: BuildPkg, sub: String) BuildPkg
```

_Defined at [`std/build.she:702`](https://github.com/jeromew21/she/blob/main/std/build.she#L702)_

### `Build::sync_deps`

Resolves all declared `b.pkg(...)` dependencies into `.she-deps/` and updates `she.lock`.

```she
fn Build::sync_deps(b: Build, update: Bool) Bool
```

_Defined at [`std/build.she:748`](https://github.com/jeromew21/she/blob/main/std/build.she#L748)_

### `Build::finish`

```she
fn Build::finish(b: Build)
```

_Defined at [`std/build.she:839`](https://github.com/jeromew21/she/blob/main/std/build.she#L839)_
