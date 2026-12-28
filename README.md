<p align="center">
  <img src="docs/logo.svg" alt="she programming language logo (蛇)" width="96" height="96">
</p>

# `she`

[![CI](https://github.com/jeromew21/she/actions/workflows/ci.yml/badge.svg)](https://github.com/jeromew21/she/actions/workflows/ci.yml)

`she` is a statically typed, garbage-collected, self-hosted programming language. It compiles to LLVM IR, links against a pure-C runtime (`runtime/she_runtime.c`), and produces native binaries on macOS, Linux, and Windows (`x86_64` and `arm64`).

See the [Language Book](docs/book/README.md) for a structured guide covering core and advanced language features.

## Building

Requires `cmake` and `clang` (on Windows, `cl.exe` cannot compile `bootstrap/shec.ll`). CMake builds `build/libshe_runtime.a`, `build/shec`, and `build/she-lsp` into `build/`:

```sh
# macOS / Linux
cmake -B build
cmake --build build

# Windows (Ninja + LLVM Clang)
cmake -B build -G Ninja -DCMAKE_C_COMPILER=clang
cmake --build build

# Windows (Visual Studio + ClangCL)
cmake -B build -T ClangCL
cmake --build build --config Release
```

Add `build/` to your `PATH` so `shec` and `she-lsp` resolve directly to the built binaries. Additional CMake targets:

```sh
cmake --build build --target bootstrap  # Verify Stage 2 == Stage 3 LLVM IR
cmake --build build --target test       # Run the compiler and stdlib test suite
cmake --build build --target docs       # Generate API docs into docs/api/
```

## CLI

```sh
shec run hello.she                    # Compile and run
shec build app.she -o app             # Compile to a native binary (-O2 default)
shec build app.she -o app -O0         # Optimization level (-O0..-O3)
shec build app.she -o app -g          # Emit full DWARF debug info (locals, params, structs, lines)
shec build app.she -o app --emit-ll   # Emit LLVM IR (app.ll)
shec build app.she -o app --emit-macros # Print expanded macro ASTs
shec build app.she -o app --static    # Link statically with musl-gcc (Linux)
shec build mod.she -o mod.dylib --shared # Build a shared library (.dylib/.so/.dll)
shec build app.she -q                 # Suppress build progress output (--quiet)
shec build app.she --error-format=json # Emit diagnostics as single-line JSON
shec build app.she --color=never      # Color mode: auto (default), always, never
shec fmt <file.she|dir>               # Format source files in-place (--check, --stdout)
shec build                            # Build project defined in build.she
shec test                             # Run project or repo tests
shec --version                        # Print compiler version
shec --help                           # Show CLI options (or build.she steps)
```

Extra C files and linker flags can be passed after `-o <output>`:

```sh
shec build app.she -o app helper.c -lm
```

## Diagnostics

`shec` reports parse and type errors with source snippets, column carets, ANSI color (`--color=auto|always|never`, respecting `NO_COLOR`), an optional secondary `note:` span pointing to the relevant declaration, and optional machine-readable JSON output (`--error-format=json`):

```text
error: `S` does not satisfy interface `I`
  at app.she:6:12
  |
5 |     s: S = { .x = 1 };
6 |     i: I = s;
  |            ^ method `m` first parameter must be `S`
7 | }
  |
note: required by `I` here:
  at app.she:1:18
  |
1 | I :: interface { fn m(self) Int; }
  |                  ^^^^^^^^^^^^^^^
```

---

## Language Overview & Documentation

For syntax, types, error handling, generics, memory semantics, concurrency, metaprogramming, C FFI, and tooling, see the **[Language Book](docs/book/README.md)** (also browsable inside [`docs/api/index.html`](docs/api/index.html)):

- **Part I — Getting Started** *(Chapters 1–7)*: CLI & toolchain, variables, primitives (`0x`/`0b`/`0o` & `_` literals, sized-int bitwise ops) & tuples, control flow (`if`-expressions, `..=` ranges, labeled `break`/`continue`, `defer`), functions, closures & modules/visibility, strings (`StringBuilder`) & collections (`[T]`, `[T; N]`, `Map{...}` literals, `Set[T]`), structs/enums/unions, pattern matching (including range patterns), `distinct` types & `:: type` aliases, and error handling (`?T`, `T ! E`, `try`/`catch`, `Error`).
- **Part II — Advanced Features** *(Chapters 8–12)*: Generics, structural interfaces, `using` embedding & operator overloading (`op_*`), memory model, GC, `Ref[T]` & `Slice[T]`, structured concurrency (`Scope`, `Task[T]`, `Channel[T]`, `Mutex[T]`, OS threads), compile-time directives (`#if`, `#size_of`, `#assert`, `#embed`, `macro fn`), attributes (`@[...]`) & reflection, and C FFI (`cstruct`, `extern fn`, `Ptr[T]`, `@[unsafe]`, `--shared`, `std/dl.she`), `build.she` & `she-lsp`.

---

## Global Builtins & Standard Library (`std/`)

Only four functions are globally available without an import:

| Builtin | Signature | Description |
| --- | --- | --- |
| `print` | `fn print(vals: Any...) Void` | Prints one or more values to stdout without a trailing newline. |
| `println` | `fn println(vals: Any...) Void` | Prints one or more values to stdout followed by a newline. |
| `exit` | `fn exit(code: Int) Void` | Terminates the process immediately with exit status `code`. |
| `assert` | `fn assert(cond: Bool, msg?: String) Void` | Checks `cond` at runtime; prints `file:line` and optional `msg` to stderr and exits with code 1 on failure. |

See the [Language Book](docs/book/README.md), generated API docs in [`docs/api/index.html`](docs/api/index.html) (searchable browser UI with fuzzy search) and [`docs/api/README.md`](docs/api/README.md) (`cmake --build build --target docs` to regenerate), [Release Notes](docs/changelog.md), [`docs/roadmap.md`](docs/roadmap.md), and [`docs/stability.md`](docs/stability.md) (`0.1` is frozen; `0.2.0` is released; current development is `0.3.0`).

| Module | Contents |
| --- | --- |
| `std/fmt.she` | Type-checked `Fmt::printf`, `Fmt::sprintf` |
| `std/str.she` | `StringBuilder`, `Int::parse`, `Double::parse`, slicing, searching, splitting, trimming, case conversion, `join` |
| `std/list.she` | `Ordered` trait, `clone`, `first`, `last`, `pop`, `index_of`, `contains`, `reverse`, `sub_list`, `map`, `filter`, `reduce`, `any`, `all`, `sort`, `sort_by`, `min`, `max`, `sum` |
| `std/deque.she` | Generic O(1) ring-buffer double-ended queue (`Deque[T]`: `push_front`, `push_back`, `pop_front`, `pop_back`, `front`, `back`) |
| `std/heap.she` | Generic binary min-heap / priority queue (`Heap[T: Ordered]`: `push`, `pop`, `peek`, `from_list`, `drain_sorted`) |
| `std/map.she` | `Map[K, V]` open-addressing hash map with `Hash::of` |
| `std/set.she` | `Set[T]` generic hash set (`add`, `has`, `remove`, `unite`, `intersect`, `diff`) |
| `std/regex.she` | Regular expression engine (`Regex::compile`, `is_match`, `find`, `find_all`, `replace_all`) & `glob_match` |
| `std/vec.she` | `Vec2`, `Vec3`, `Vec4` vector math |
| `std/mat.she` | `Mat2`, `Mat3`, `Mat4` row-major value matrices (`cstruct`), 2D/3D transforms, `det`, `inverse`, `perspective`, `ortho`, `look_at` |
| `std/math.she` | `PI`, `TAU`, `E`, `abs`, `clamp`, `pow`, `gcd`, `lcm`, `lerp` |
| `std/rand.she` | SplitMix64 / xorshift64\* PRNG (`range`, `chance`, `float`, `range_f`) |
| `std/time.she` | `Time::now_ms`, `Time::sleep_ms`, `DateTime`, ISO-8601 (`from_unix_ms`, `to_unix_ms`, `format_iso`, `parse_iso`) |
| `std/error.she` | `Error` interface, `ErrorBase`, `SimpleError`, `Error::new`, `Error::with_code` |
| `std/io.she` | Streaming `Reader`/`Writer` interfaces, `File`, `BufferedReader`/`BufferedWriter`, `MemoryReader`/`MemoryWriter`, `Io::stdin`/`stdout`/`stderr`, `Io::copy` |
| `std/fs.she` | `Fs::read_file`, `write_file`, `read_bytes`, `write_bytes`, `exists`, `mtime` |
| `std/path.she` | Cross-platform paths: `Path::sep`, `Path::is_abs`, `Path::join`, `Path::join_all`, `Path::normalize`, `Path::dir`/`base`/`ext` |
| `std/os.she` | `Os::args`, `Os::input`, `exec`, `exec_output`, `exec_parallel`, `getenv`/`setenv`, `cwd`/`chdir`, `mkdir_all`, `listdir`, `platform`, `arch` |
| `std/cli.she` | `FlagSet` CLI argument parser and `@[flag]` / `@[short]` / `@[arg]` / `@[required]` reflection-driven `Cli::bind[T]` & `Cli::usage[T]` |
| `std/dl.she` | Dynamic shared library loading (`Dl::open`, `Dl::sym`, `Dl::call1`, `Dl::close`) for plugins and live hot reloading |
| `std/gc.she` | `Gc::collect`, `Gc::count` |
| `std/hash.she` | `Hash::of`, `Hash::combine` |
| `std/encoding.she` | `Base64` (standard & URL-safe), `Hex`, and `Url` percent-encoding & query string parsing/building |
| `std/crypto.she` | `Sha256`, `Sha512`, `HmacSha256`, OS CSPRNG (`Crypto::random_bytes`, `Crypto::uuid_v4`), and `Crypto::constant_time_eq` |
| `std/compress.she` | Pure-`she` RFC 1951 `Deflate`, RFC 1952 `Gzip`, RFC 1950 `Zlib`, `Crc32`, and `Adler32` |
| `std/json.she` | `Json` union, `Json::parse` / `Json::try_parse` (`Json ! Error`), `Json::stringify`, `Json::pretty`, `Json::encode`/`Json::decode` (`@[json]` / `@[json_skip]`) |
| `std/toml.she` | Pure-`she` TOML configuration parser (`Toml::parse`, `TomlValue`, sections, nested tables, `[[array_of_tables]]`, inline tables) |
| `std/csv.she` | RFC 4180 CSV/TSV parser and serializer (`Csv::parse`, `Csv::parse_delim`, `Csv::parse_with_headers`, `Csv::stringify`) |
| `std/reflect.she` | Compile-time type reflection (`type_kind`, `elem_type`, `array_len`, `of[T]` for structs/cstructs/tuples/enums/unions) and universal debug formatting (`debug_str`, `pretty_str`, `@[secret]`, `@[debug_skip]`) |
| `std/serde.she` | `Serde` (binary struct serialization via `@[serde]` / `@[serde_skip]`) and `Codec` (manual streaming byte/hex reader-writer) |
| `std/template.she` | HTML-escaping template engine (`TemplateContext`, `Template::render`, `render_struct`, `render_json`, `{{#if}}`, `{{#each}}`, `{{{raw}}}`) |
| `std/sqlite.she` | Thin SQLite3 FFI bindings (`Sqlite::open`, `SqliteDb::exec`/`query`/`prepare`, `SqliteStmt` parameter binding; link with `-lsqlite3`) |
| `std/task.she` | `Scope`, `Task[T]`, `Channel[T]`, `Mutex[T]`, `Thread`, `SyncMutex[T]`, `AtomicInt`, `AtomicBool` |
| `std/log.she` | `spdlog`-style async `Logger` (`LogLevel`, `LogSink`, `AsyncOverflowPolicy`, rotating file & colored console sinks, `Log::default`) |
| `std/http.she` | Fiber-aware HTTP/1.1 & HTTPS/TLS Keep-Alive client (`Http`, `HttpClient`) and server (`HttpServer`) |
| `std/pulse.she` | `Pulse`, `PulseApp`, `RequestContext` (`using req: HttpRequest`), middleware, `PulseError`, `HttpError`, `RequestContext::bind` (`@[path]`, `@[query]`, `@[header]`, `@[json]`, `@[required]`) |
| `std/ws.she` | RFC 6455 WebSocket server (`WsServer`) and `ws://` / `wss://` TLS client (`Ws::connect`, `WsConn`) |
| `std/net.she` | Fiber-cooperative non-blocking TCP (`TcpListener`, `TcpStream`) and UDP (`UdpSocket`) sockets |
| `std/testing.she` | Unit testing (`Test::new`, `TestSuite`, `TestContext::eq`/`ne`/`approx`/`is_true`/`is_false`) and micro-benchmarking (`Bench::run`) |
| `std/raylib.she` | Raylib graphics/audio/input bindings (`Rl::*`, `RL_*`, paired with `std/she_raylib.c`) |
| `std/tween.she` | `Tween` & `Ease` easing functions |
| `std/build.she` | `Build`, `BuildTarget`, `BuildPkg` (`b.pkg` / `she.lock`), incremental rebuilds and parallel test runner |

---

## Benchmarks

Measured on **Apple M5 (`Darwin arm64`)** — median of 5 runs after 1 warmup run, measuring full process wall-clock time at maximum release optimization:
- **`she`**: `shec build -O3` (LLVM + ThinLTO)
- **C++**: `clang++ -O3` (Apple Clang 21.0.0)
- **Rust**: `rustc -C opt-level=3 -C lto=thin` (Rust 1.99.1)
- **Go**: `go build` (Go 1.27.5)
- **Java**: `javac` + `java` (OpenJDK 27.0.1.1 — includes JVM startup & JIT warmup)

| Workload | `she` (`-O3`) | C++ (`-O3`) | Rust (`-O3`) | Go 1.27 | Java 27 |
| --- | ---: | ---: | ---: | ---: | ---: |
| **`fib(45)`** *(recursive scalar compute)* | 1.72 s | 1.54 s | 1.58 s | 2.33 s | **1.51 s** |
| **`sieve(10,000,000 × 200)`** *(Sieve of Eratosthenes)* | 5.68 s (`[Bool]`)<br>**1.86 s** (`Ptr[u8]`) | 1.68 s | **1.66 s** | 2.81 s | 3.13 s |
| **`tree(depth 15 × 2000)`** *(~131M heap nodes)* | 1.31 s | 2.09 s | 1.75 s | 1.06 s | **0.47 s** |
| **`log_agg(30,000,000)`** *(split, parse, `Map[String, Int]`)* | 1.87 s | 2.30 s | 2.16 s | **1.43 s** | 1.53 s |

---

## LSP & Editor Extension

`lsp/she_lsp.she` + `lsp/lsp_io.c` implement an LSP server with fast in-process diagnostics (directly lexing, parsing, and typechecking unsaved buffers in memory without spawning `shec`), context-aware `.` and `::` completion, signature help, richer hover docs (with member summaries and defining module), go-to-definition, find references, workspace-wide symbol rename (including unsaved buffers), document highlight, document & workspace symbols, folding ranges, canonical source formatting (including import sorting/deduplication), and auto-import quick-fix code actions (for stdlib and workspace symbols). `vscode-she/` provides syntax highlighting, snippets, and LSP integration for VS Code and Antigravity.

```sh
./build/shec build lsp/she_lsp.she -o build/she-lsp lsp/lsp_io.c
ln -s /path/to/she/vscode-she ~/.vscode/extensions/she-lang
# or: ln -s /path/to/she/vscode-she ~/.antigravity/extensions/she-lang
```

---

## Examples

- `examples/neon_dodge/`: 2D Raylib arcade game (`main.she`, `game.she`, `state.she`) with live `.dylib`/`.so` hot reloading (`--shared`, `@[export]`, `std/dl.she`)
- `examples/pulse_app.she`: Full-CRUD web app using `std/pulse.she`
- `examples/http_server.she`: `#embed` HTML (`examples/web/`) + `Serde` JSON server
- `examples/concurrency.she`: `Scope`, `Channel[T]`, `Mutex[T]`, `Thread::parallel_for`
- `examples/hello_world.she`, `examples/guessing_game.she`, `examples/match.she`, `examples/error_handling.she`, `examples/oop.she`, `examples/refs_and_slices.she`, `examples/json_and_serde.she`, `examples/macros_and_comptime.she`, `examples/lisp.she`, `examples/dungeon.she`
- `examples/editor.she`: Graphical Vim-modal text editor (Raylib + `std/she_raylib.c`)
- `examples/tanks.she`, `examples/tanks_server.she` + `examples/tanks_client.she`: Local and multiplayer tank arena (`./build/shec run examples/tanks.she`)
- `examples/fps_arena.she`, `examples/space_invaders.she`, `examples/pong.she`, `examples/dungeon_gui.she`, `examples/raylib_demo.she` (with `examples/shaders/`)

---

## Repository Layout

```text
build.she    Project build script
bootstrap/   Stage-0 LLVM IR (shec.ll)
selfhost/    Self-hosted compiler (lexer, parser, ast, analyzer, codegen, shec)
runtime/     C runtime, conservative GC, fiber scheduler, sockets, threads, OS helpers
std/         Standard library
lsp/         Self-hosted LSP server (she_lsp.she + lsp_io.c)
vscode-she/  VS Code / Antigravity extension
tools/       docgen.she API documentation generator
docs/        Language Book (docs/book/), generated API docs (docs/api/), roadmap.md, and stability.md
examples/    Example programs
test/        Compiler and stdlib test suite (run_tests.sh)
```
