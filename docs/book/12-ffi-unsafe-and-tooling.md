# 12. C Interoperability, Unsafe Pointers, and Tooling

## 12.1 C-ABI Value Structs (`cstruct`)

Unlike `struct` (which is heap-allocated and passed by pointer), a `cstruct` has C-compatible inline memory layout and is passed by value across the C ABI. `cstruct` types support fixed-size inline arrays `[T; N]`, default field values, methods, operator overloading, and struct pattern matching.

```she
Vec3 :: cstruct {
    x: f32,
    y: f32,
    z: f32,
}
```

## 12.2 Calling C Functions (`extern fn`)

`extern fn` declares an external C symbol linked into the final binary (either from libc or from extra `.c` files and `-l` flags passed to `shec build`). `@[link_name = "..."]` aliases a C symbol to a different `she` identifier.

```she
extern fn puts(s: String) Int;

@[link_name = "abs"]
extern fn c_abs(x: i32) i32;

fn main() {
    puts("Invoked via C FFI");
    println(c_abs(-42 as i32));
}
```

## 12.3 Shared Libraries and Dynamic Loading (`--shared`, `std/dl.she`)

Compiling with `--shared` produces a platform dynamic library (`.dylib`, `.so`, or `.dll`). `she` provides two export attributes depending on the caller:

- **`@[export]`**: Exports the function with an unmangled symbol name using `she`'s internal calling convention (supporting `struct`, `[T]`, and `String` directly). Intended for **`she`-to-`she` hot reloading** via `std/dl.she` (`Dl::open`, `Dl::sym`, `Dl::call1`, `Dl::close`), as demonstrated in `examples/neon_dodge/`.
- **`@[export_c]`**: Exports the function using the **true platform C ABI** (no hidden closure environment parameter, `cstruct` ABI lowering, and restricted to C-ABI-safe types: primitives, `Ptr[T]`, `enum`, `cstruct`, `distinct` of C-ABI types, and `Void` return). Intended for calling `she` libraries from C, Rust, Python (`ctypes`), or `Dl::call_c0`..`Dl::call_c4`.

```sh
shec build plugin.she -o libplugin.dylib --shared
```

See [Stability Guarantees](../stability.md) for the full C FFI ABI table and cross-platform `cstruct` rules.

## 12.4 Raw Pointers (`Ptr[T]`) and `@[unsafe]`

`Ptr[T]` represents an unmanaged, non-GC-traced typed pointer intended for C FFI and performance-critical low-level buffers.

| Operation | Description |
| --- | --- |
| `Ptr::nil[T]()` | Null pointer of type `Ptr[T]`. |
| `Ptr::alloc[T](n)` / `Ptr::free(p)` | Unmanaged `malloc`/`free` allocation for `n` elements of `T`. |
| `Ptr::cast[U](p)` | Reinterprets `Ptr[T]` as `Ptr[U]`. |
| `Ptr::from_cstr(s)` / `Ptr::from_int[T](addr)` | Constructs a pointer from a string or integer address. |
| `p.is_null()`, `p.to_int()` | Null check and pointer-to-integer conversion. |
| `p.offset(i)` | Pointer arithmetic by `i` elements of `T`. |
| `p.read()` / `p.write(v)` | Dereference load and store. |
| `p.copy_from(src, n)` | Copies `n` elements from `src` to `p`. |

Using `Ptr[T]` operations outside a function annotated with `@[unsafe]` emits a compiler warning.

`Ptr[T const]` represents a read-only pointer target: `.write(...)` and `.copy_from(...)` are compile-time errors on `Ptr[T const]`. Mutable `Ptr[T]` coerces implicitly to `Ptr[T const]`, whereas converting `Ptr[T const]` to `Ptr[T]` is rejected.

```she
@[unsafe]
fn raw_buffer_sum() Int {
    p := Ptr::alloc[Int](3);
    defer Ptr::free(p);

    p.write(10);
    p.offset(1).write(20);
    p.offset(2).write(30);
    return p.read() + p.offset(1).read() + p.offset(2).read();
}
```

## 12.5 Project Build System (`build.she`)

Projects may define a `build.she` script using `std/build.she`. When `build.she` is present in the working directory, `shec` compiles and caches `.she-cache/build_bin` and dispatches commands (`shec build`, `shec test`, `shec <step>`, `shec --help`) to it.

Incremental builds track modification times across `build.she`, extra `c_src` files, entry `.she` files, and all transitive `import`ed modules. Compiled LLVM IR chunks are also cached by content hash under `.she-cache/obj/`.

```she
import "std/build.she";

b := Build::init();

app := b.exe("myapp", "src/main.she")
    .out("bin/myapp")
    .opt("-O2")
    .c_src("src/native.c")
    .flags("-lm");

b.test_dir("test");

b.step("run", "Build and run myapp", fn() {
    b.run_target(app);
});

b.step("clean", "Remove build cache", fn() {
    b.remove_dir(".she-cache");
});

b.finish();
```

Command-line overrides include `-Dforce` (ignore mtime cache), `-Dopt=-O0` (override optimization level), and `-- <args...>` to forward runtime arguments to `b.run_target(...)`.

### Package Dependencies (`b.pkg`)

Declare local path or Git dependencies directly in `build.she` using `b.pkg(name)`:

```she
b.pkg("mathx").path("../mathx");
b.pkg("http_utils").git("https://github.com/user/http_utils.git").tag("v1.2.0");
b.pkg("utils").git("https://github.com/user/utils.git").branch("main").subdir("she");
```

- Dependencies are resolved into `.she-deps/<name>` automatically before `build` and `test` (or explicitly via `shec deps` / `shec deps-update`).
- Git dependencies pin their resolved commit hash in `she.lock` for reproducible builds.
- Both `shec` and `she-lsp` automatically search `.she-deps/`, so packages are imported directly as `import "mathx/calc.she";`.

### Build Presets & C/C++ Static Libraries

`std/build.she` provides first-class helpers for compiling C/C++ libraries and linking vendored `std/external/` dependencies (`raylib-6.2` and `imgui-1.92.7`) without repeating platform-specific flags:

```she
import "std/build.she";

b := Build::init();

// Native desktop game with vendored Raylib 6.2
b.exe("game", "main.she")
    .out("game")
    .use_raylib();

// Native desktop app with vendored Dear ImGui 1.92.7 + Raylib 6.2
b.exe("editor", "editor.she")
    .out("editor")
    .use_imgui();

// Emscripten WebGL build with vendored Raylib 6.2 + custom HTML shell
b.exe("game_web", "main.she")
    .out("web/index.html")
    .target("emscripten")
    .shell("web/shell.html")
    .use_raylib();

// General-purpose cached C/C++ static library builder
my_lib := b.cpp_lib("mylib", ["native/foo.cpp", "native/bar.c"], ["native/include"], "");
b.exe("app", "app.she").flags(my_lib + " -lc++");

b.finish();
```

- **`.use_raylib()`**: Compiles vendored `std/external/raylib-6.2` once into `.she-cache/raylib_native/libraylib.a` (or `.she-cache/raylib_web/libraylib.a` when `.target("emscripten")` is set), adds `std/she_raylib.c`, and attaches all macOS/Linux/Windows/Emscripten link flags automatically.
- **`.use_imgui()`**: Enables `.use_raylib()`, compiles vendored `std/external/imgui-1.92.7/*.cpp` and `std/she_imgui.cpp` into `.she-cache/imgui_she/libimgui_she.a`, and links `-lc++` (macOS) or `-lstdc++` (Linux/Windows).
- **`b.cpp_lib(name, srcs, inc_dirs, extra_cflags)`**: Compiles `.c`/`.cpp` files in parallel into `.she-cache/<name>/lib<name>.a` with mtime caching (rebuilds automatically when sources change or `-Dforce` is passed).
- **`.target(name)` & `.shell(path)`**: Configures `--target=emscripten` / `--target=wasi` and `--shell-file` directly on `BuildTarget`.

## 12.6 Language Server (`she-lsp`) and Debugging

- **LSP**: `lsp/she_lsp.she` + `lsp/lsp_io.c` implement a self-hosted Language Server Protocol server providing in-process diagnostics on unsaved buffers, completion (`.`, `::`, `#`), signature help, hover documentation, go-to-definition, find references, workspace rename, document/workspace symbols, folding ranges, canonical formatting, and auto-import code actions.
- **Debugging**: Passing `-g` to `shec build` emits DWARF debug metadata compatible with `lldb` and `gdb`.
- **API Documentation**: Running `cmake --build build --target docs` extracts `///` doc comments from `std/` into `docs/api/index.html` and `docs/api/README.md`.

## 12.7 Program Entry Point (`main`) and Initialization Order

When a `she` executable starts, the runtime initializes the garbage collector and executes code in a deterministic order:

1. **Imported modules (DFS order)**: Top-level statements and global initializers in each imported module run once, in depth-first import order, before any module that depends on them.
2. **Entry file top-level statements**: Top-level statements in the root `.she` file run next. Single-file scripts can omit `fn main()` entirely and run directly at top level.
3. **`fn main()` (if defined)**: If the entry file defines `fn main()`, it is invoked after all top-level initialization completes.

### Arguments, Exit Codes, and Shared Libraries

- **Command-line arguments**: `fn main()` takes no parameters; read CLI arguments with `Os::args()` (from `std/os.she`), where `args[0]` is the executable path.
- **Exit codes**: Normal completion exits with status `0`. Call the built-in `exit(code)` to terminate with a non-zero status.
- **Shared libraries (`--shared`)**: Libraries compiled with `--shared` omit the C `main` entry point and expose `@[export]` / `@[export_c]` symbols for dynamic loading via `std/dl.she` or foreign C callers.

## 12.8 WebAssembly (`--target=emscripten` and `--target=wasi`)

`shec` supports cross-compiling to 32-bit WebAssembly (`wasm32`) with two targets:

### Emscripten (Browser / WebGL / Node.js)

Requires Emscripten (`emcc` on `PATH`, or set `SHE_EMCC`):

```sh
shec build examples/wasm_emscripten/main.she --target=emscripten -o index.html
shec build examples/wasm_wasi/main.she --target=emscripten -o app.js
node app.js
```

### WASI (Standalone `.wasm` CLI / Sandboxed Runtimes)

Requires `wasi-sdk` (auto-detected at `/opt/wasi-sdk/bin/clang`, or set `SHE_WASI_CC`) and a WASI runtime such as `wasmtime`:

```sh
shec build examples/wasm_wasi/main.she --target=wasi -o hello.wasm
wasmtime hello.wasm
```

### Compile-Time & Runtime Target Detection

Inside `#if` directives, `#os` evaluates to `"emscripten"` or `"wasi"` and `#arch` evaluates to `"wasm32"` (matching `Os::platform()` and `Os::arch()` at runtime):

```she
#if #os == "emscripten" {
    extern fn emscripten_run_script(script: String);
}
```

### Current WebAssembly Limitations

- **Single-threaded only**: OS threads (`std/task.she` `Thread::spawn` / `Thread::parallel_for`) and preemptive/cooperative assembly fiber switching (`she_ctx_switch`) are disabled on `wasm32` (`Thread::spawn` returns an invalid handle).
- **No raw sockets, TLS, subprocesses, or `dlopen` on WASI**: `std/net.she`, `std/http.she`, `std/ws.she`, `std/pulse.she`, `Os::exec`, `Os::exec_output`, and `std/dl.she` return error / empty stubs on `--target=wasi`.
- **GC root scanning**: Emscripten uses `emscripten_scan_registers` and `emscripten_scan_stack`; WASI scans the linear-memory C shadow stack (which works for stack-allocated locals, though values held solely in Wasm VM registers across a GC allocation are not visible to conservative stack scanning).
- **32-bit pointers (`wasm32`)**: `Ptr[T]` is 4 bytes on `wasm32` (while `Int` remains 64-bit `i64`); C FFI structs passing raw pointers to JS/Wasm must account for 32-bit pointer width.
- **No `shec run --target=...` auto-execution**: `shec build --target=emscripten|wasi` produces `.html`/`.js`/`.wasm` artifacts that you run with a browser, `node`, or `wasmtime`.

---

Previous: [Chapter 11 — Metaprogramming, Attributes, and Reflection](11-metaprogramming-and-reflection.md) | Back to [Table of Contents](README.md)
