# `she`

`she` is a statically typed, garbage-collected, self-hosted programming language. It compiles to LLVM IR, links against a pure-C runtime (`runtime/she_runtime.c`), and produces native binaries on macOS, Linux, and Windows (`x86_64` and `arm64`).

## Building & Installing

### Using Make (macOS / Linux)

Requires `clang` (or `cc`) and `make`.

```sh
make            # Build runtime (build/libshe_runtime.a) and compiler (build/shec)
make bootstrap  # Verify Stage 2 == Stage 3 LLVM IR
make test       # Run the compiler and stdlib test suite
make docs       # Generate API docs into docs/api/
make install    # Install to ~/.local (or PREFIX=...)
```

### Using CMake (Windows / macOS / Linux)

CMake builds `she_runtime`, `shec`, and `she-lsp`. On Windows, Clang is required (`cl.exe` cannot compile `bootstrap/shec.ll`).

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

Additional CMake targets:

```sh
cmake --build build --target bootstrap  # Verify Stage 2 == Stage 3 LLVM IR
cmake --build build --target docs       # Generate API docs into docs/api/
cmake --install build --prefix ~/.local # Install shec, she-lsp, runtime, and std/
```

## CLI

```sh
shec run hello.she                    # Compile and run
shec build app.she -o app             # Compile to a native binary (-O2 default)
shec build app.she -o app -O0         # Optimization level (-O0..-O3)
shec build app.she -o app -g          # Emit full DWARF debug info (locals, params, structs, lines)
shec build app.she -o app --emit-ll   # Emit LLVM IR (app.ll)
shec build mod.she -o mod.dylib --shared # Build a shared library (.dylib/.so/.dll)
shec build app.she -q                 # Suppress build progress output (--quiet)
shec build app.she --error-format=json # Emit diagnostics as single-line JSON
shec build app.she --color=never      # Color mode: auto (default), always, never
shec build                            # Build project defined in build.she
shec test                             # Run project or repo tests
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

## Language Features

### Variables, Primitives & Control Flow

Types are inferred with `:=` or annotated with `: Type`. `const` defines compile-time constants. Globals are file-private by default; `public` exports them.

```she
name := "she";
version: const = 1;
public max_conns := 128;

flags := (1 << 2) | (1 << 0); // &, |, ^, <<, >>, ~
if (flags & 4) != 0 {
    println("bit 2 set");
} else if version == 0 {
    println("dev");
} else {
    println("release");
}

for i in 0..5 {
    println(i);
}

// `defer` runs in LIFO order on scope exit, `return`, `try`, `break`, or `continue`
{
    defer println("cleanup 1");
    defer { println("cleanup 2"); }
    println("work");
}
```

### Strings, Slicing & Formatting

Strings are UTF-8 byte slices with concatenation (`+`), multiline dedented literals (`"""..."""`), `std/str.she` helpers (`Int::parse`, `Double::parse`, `split`, `join`, `trim`), and type-checked `Fmt::printf` / `Fmt::sprintf` from `std/fmt.she`. Both `String` and `[T]` lists support `[start..end]`, `[..end]`, and `[start..]` slicing.

```she
import "std/str.she";
import "std/fmt.she";

banner := """
    Line 1
    Line 2
    """;

msg := Fmt::sprintf("v%d pi=%.2f ok=%b", 1, 3.14159, true);
Fmt::printf("%s\n%s\n", banner, msg);

s := "abcdef";
sub := s[1..4];   // "bcd"
head := s[..3];   // "abc"
tail := s[4..];   // "ef"

parts := "a,b,c".split(",");
println(parts.join(" | "));
```

### Characters (`Char`) & Byte Literals (`u8`)

- `'a'` is a 32-bit Unicode scalar value of type `Char` (supports escapes like `'\n'`, `'\x42'`, `'\u{00E9}'`, emoji `'🚀'`, `as Int` / `as Char`, `match`, `Map[Char, V]`, `%c`/`%v` formatting, `Char::is_digit`/`is_alpha`/`is_space`, `String::from_char`, and `str.char_at(i)`).
- `b'a'` is an 8-bit unsigned byte literal of type `u8` (e.g. `b'0'`, `b'\n'`, `b'\xFF'`), useful for `[u8; N]` buffers and C FFI.

```she
import "std/str.she";
import "std/fmt.she";

ch := '🚀';
esc := '\u{00E9}';
code := ch as Int;
letter := 65 as Char; // 'A'

byte := b'x';
newline_b := b'\n';
Fmt::printf("ch=%c byte=%c code=%d\n", ch, byte, code);

is_d := Char::is_digit('7');
s := String::from_char(esc);
first := "héllo".char_at(1); // 'é'
```

### Fixed-Size Arrays (`[T; N]`)

Fixed-size arrays `[T; N]` have compile-time constant lengths, value semantics (assignment copies by value), `==` / `!=` equality, `.length()`, `for i, v in arr`, slicing `arr[start..end]` (returning `[T]`), repeat initializers `[val; N]`, and inline layout inside `struct` and `cstruct`.

```she
LEN: const = 3;

Vec3f :: cstruct {
    v: [Double; 3],
}

a: [Int; 4] = [10, 20, 30, 40];
zeros := [0; 4];
buf: [u8; 256];              // zero-initialized
c: [Int; LEN + 1] = [5; LEN + 1];

b := a;
b[0] = 99;                   // `a[0]` is still 10
sl := a[1..3];               // `[20, 30]` as `[Int]`

mat: [[Int; 2]; 2] = [[1, 2], [3, 4]];
println(a.length(), a == b, mat[1][0]);
```

### Heap References (`Ref[T]`) & Mutable Slices (`Slice[T]`)

- `Ref::new(val)` heap-boxes a value for shared mutation via `.val`. `Ref[[T; N]]` also supports direct `r[i]`, `r.length()`, `for i, v in r`, and `[_; N]` inferred repeat initialization.
- `Slice[T]` is a zero-copy mutable view into a `Ref[[T; N]]` or `[T]` list (`x.view(start, end)`, `x.as_slice()`, `s[i]`, `s[a..b]`, `s.length()`, `s.to_list()`). Slices over `[T]` lists survive `list.append(...)` reallocations.

```she
// Shared scalar box
counter := Ref::new(0);
inc := fn() { counter.val += 1; };
inc();
println(counter.val); // 1

// Shared fixed-size array + zero-copy mutable slice
ra: Ref[[Int; 4]] = Ref::new([_; 4]);
ra[0] = 10;
ra[1] = 20;
sl := ra.view(0, 2);
sl[1] = 99;           // mutates `ra[1]` in place

// Slice over a growable list
xs := [1, 2, 3, 4];
v := xs.view(1, 3);
xs.append(5);
v[0] = 77;            // updates `xs[1]` even after list growth
```

### Optionals (`?T`) & Error Unions (`T ! E`)

Optionals support `??` null-coalescing (short-circuiting). Error-union results (`T ! E` and `! E`) must be handled with `try` or `catch` and cannot be silently ignored.

```she
import "std/error.she";
import "std/fs.she";

maybe_port: ?Int = null;
port := maybe_port ?? 8080;
if maybe_port != null {
    println("port is set");
}

fn read_cfg(path: String) String ! Error {
    return try Fs::read_file(path);
}

cfg := read_cfg("app.conf") catch err {
    println("error: " + err.message());
    return;
};
```

### Functions, Closures, Namespaces & UFCS

Functions are first-class values (`fn(T) R`). Closures capture outer variables by reference.

#### Namespaces (`::`)
Any function can be namespaced with `Namespace::name(...)`. Namespaces are used for:
- **Associated / static functions** on types (e.g., `Point::origin()`, `Map::new[K, V]()`, `Fs::read_file(path)`)
- **Type methods** whose first parameter is the receiver (`fn Point::dist(p: Point) Int`)
- **Enum variants and helpers** (`Key::Space`, `Key::from_int(32)`)
- **Union constructors** (`Shape::Circle(10)`)

#### Module-Private Functions (`private fn`)
Any non-`extern` function marked `private fn` (such as `private fn helper()` or `private fn Point::helper()`) is **module-private**: the compiler rejects calls to it from other files, mangles it per module so different files can define the same helper name without collisions, and excludes it from generated API docs and cross-module LSP completions.

#### Operator Overloading (`op_*`)
`struct` and `cstruct` types (including generic structs) overload operators via `Type::op_*` methods:
- Arithmetic: `op_add` (`+`, `+=`), `op_sub` (`-`, `-=`), `op_mul` (`*`, `*=`), `op_div` (`/`, `/=`), `op_mod` (`%`), `op_neg` (unary `-`)
- Equality: `op_eq` (`==`), `op_neq` (`!=`) — returning `Bool`
- Ordering: `op_cmp(self, rhs) Int` — powers `<`, `<=`, `>`, `>=` and satisfies `Ordered` (`std/list.she`) for `.sort()`, `.min()`, and `.max()`

#### Pattern Matching & Block Comments
- `match` supports both qualified (`Json::Str(s)`, `Color::Red`) and unqualified (`Str(s)`, `Red`) union/enum patterns, guards (`if ...`), exhaustiveness checking, and duplicate-arm rejection.
- Nestable block comments (`/* ... /* ... */ ... */`) are supported alongside `//` line comments and `///` doc comments.

#### Uniform Function Call Syntax (UFCS)
UFCS (`x.f(a, b)` -> `Type::f(x, a, b)`) works for **namespaced functions** whose namespace matches the receiver's type (as well as `using`-promoted methods, interface methods, and built-in `length` / `view` / `as_slice` / `to_list` methods). Free (unnamespaced) functions are not resolved via dot syntax:
- **Structs & `using` embedding**: `p.translate(1, 2)` calls `Point::translate(p, 1, 2)` (or a promoted `using` field method)
- **Built-ins & generics**: `"a,b".split(",")` calls `String::split("a,b", ",")`; `xs.map(f)` calls `List::map(xs, f)`; `m.get("k")` calls `Map::get(m, "k")`
- **Chaining**: UFCS calls chain left-to-right (`text.trim().split(",").join(" | ")`)

```she
Point :: struct {
    x: Int,
    y: Int,
}

// Static constructor in the Point namespace
fn Point::new(x: Int, y: Int) Point {
    p: Point = { .x = x, .y = y };
    return p;
}

// Method in the Point namespace (callable as Point::move(p, dx, dy) or p.move(dx, dy))
fn Point::move(p: Point, dx: Int, dy: Int) Point {
    return Point::new(p.x + dx, p.y + dy);
}

// Free function (called normally; dot syntax requires Type::method)
fn sum_coords(p: Point) Int {
    return p.x + p.y;
}

p := Point::new(3, 4).move(1, 2);
println(sum_coords(p)); // 10

// Closures with mutable captures
fn make_counter(start: Int) fn(Int) Int {
    total := start;
    return fn(delta: Int) Int {
        total = total + delta;
        return total;
    };
}

inc := make_counter(10);
println(inc(5)); // 15
println(inc(3)); // 18
```

### Structs, `cstruct`, Enums, Unions & `match`

```she
Point :: struct {
    x: Int = 0,
    y: Int = 0,
}

// Passed by value using the C ABI
Vec2 :: cstruct {
    x: Float,
    y: Float,
}

Key :: enum {
    Space = 32,
    Enter = 257,
    Esc   = 256,
}

Shape :: union {
    Circle: Int,
    Rect: Point,
    Empty,
}

fn describe(s: Shape, k: Key, n: Int) String {
    // `match` works as a statement or expression, with `if` guards and `|` multi-patterns
    shape_desc := match s {
        Circle(r) if r > 10 => "big circle",
        Circle(r)           => Fmt::sprintf("circle r=%d", r),
        Rect | Empty        => "rect or empty",
    };

    // Match on enums, Int, String, and Bool
    match k {
        Space | Enter => println("action key"),
        Esc           => println("esc"),
    }

    size_label := match n {
        0         => "zero",
        1 | 2 | 3 => "small",
        x if x > 10 => "big",
        _         => "mid",
    };

    code := k as Int;
    parsed: ?Key = Key::from_int(code);
    return shape_desc + " (" + size_label + ")";
}
```

### `using` Embedding, Structural `interface`s & Generic Bounds

`using` promotes fields and methods from an embedded field onto the enclosing struct. Interfaces are satisfied structurally without an `implements` clause (and can refer to the implementing type as `Self`). Generics use `[T]` and support interface constraints (`[T: Iface]`, `[T: A + B]`) on functions, structs, and unions.

```she
Greeter :: interface {
    fn greet(self) String;
}

Named :: struct { name: String }
fn Named::greet(n: Named) String { return "Hello, " + n.name; }

User :: struct {
    using base: Named,
    id: Int,
}

fn welcome[T: Greeter](x: T) {
    println(x.greet());
}

u: User = { .base = { .name = "Alice" }, .id = 1 };
g: Greeter = u;
welcome(u);
```

### Attributes (`@[...]`), Reflection, JSON & Serde

Structs, enums, and unions can be inspected at compile time/runtime via `std/reflect.she`. `Json::encode` / `Json::decode` are **opt-in** via `@[json]` or `@[json = "alias"]` on fields (or `@[json]` on the struct); untagged fields are never exposed in JSON. `@[export]` exports a function with an unmangled symbol name for `--shared` libraries and `std/dl.she` hot reloading. `std/serde.she` uses reflection for binary serialization.

```she
import "std/reflect.she";
import "std/json.she";

Config :: struct {
    @[json = "port_num", env = "PORT"]
    port: Int = 8080,
    @[json]
    host: String = "localhost",
    secret: String = "hidden", // omitted from JSON automatically
}

Role :: enum { Admin, Member, Guest }

meta := Reflect::of[Config]();
for f in meta.fields {
    Fmt::printf("%s (%s) env=%s\n", f.name, f.type_name, f.attr("env"));
}

println(Reflect::enum_name(Role::Admin)); // "Admin"
println(Reflect::enum_variants[Role]());  // ["Admin", "Member", "Guest"]

c: Config = { .port = 3000 };
s := Json::encode_pretty(c);
c2: Config = {};
Json::decode(s, c2);
```

### Macros & Compile-Time Directives

`macro fn` transforms AST expressions at compile time (`#name(...)`). `#embed("path")` embeds a file as a `String` constant. `#file` and `#line` expand to the current source location.

```she
INDEX_HTML: const = #embed("examples/web/index.html");

macro fn twice(x: Expr) Expr {
    return Ast::binary("+", x, x);
}

Fmt::printf("%s:%d -> %d\n", #file, #line, #twice(21)); // 42
```

### Concurrency & Threads (`std/task.she`)

Stackful cooperative fibers (`Scope`, `Task[T]`, `Channel[T]`, `Mutex[T]`) are multiplexed over non-blocking `poll`/`WSAPoll` I/O. Multi-core OS threads are available via `Thread`, `SyncMutex[T]`, and `AtomicInt`.

```she
import "std/task.she";

ch := Channel::new[Int]();
total := Mutex::new(0);

Scope::run(fn(s: Scope) {
    a := s.fork(fn() Int {
        Task::sleep_ms(20);
        return 42;
    });

    s.spawn(fn() {
        for i in 1..5 { ch.send(i * 10); }
        ch.close();
    });

    s.spawn(fn() {
        while true {
            v := ch.recv() ?? -1;
            if v < 0 { break; }
            total.update(fn(cur: Int) Int { return cur + v; });
        }
    });

    println(a.join());
});
println(total.get()); // 100

Thread::parallel_for(1000, 4, fn(start: Int, end: Int) {
    // runs [start, end) across 4 OS threads
});
```

### C FFI & Raw Pointers (`Ptr[T]`)

- `extern fn` binds C functions directly (with optional `@[link_name = "c_symbol"]` to alias the C symbol name, and `@[inline]` on `she` functions to emit `alwaysinline`).
- `Ptr[T]` provides unmanaged typed pointers (`Ptr::nil[T]()`, `Ptr::alloc[T](n)`, `Ptr::free(p)`, `Ptr::cast[U](p)`, `Ptr::from_cstr(s)`, `Ptr::from_int[T](addr)`, `.is_null()`, `.offset(i)`, `.read()`, `.write(v)`, `.copy_from(src, n)`, `.to_int()`, `String::from_ptr`, `String::from_cstr`).
- Using raw pointers in user code emits a compiler warning unless the enclosing function is annotated with `@[unsafe]`.

```she
extern fn puts(s: String) Int;

@[link_name = "abs"]
extern fn c_abs(x: i32) i32;

@[inline]
fn fast_add(a: Int, b: Int) Int {
    return a + b;
}

@[unsafe]
fn raw_demo() {
    p := Ptr::alloc[Int](2);
    p.write(10);
    p.offset(1).write(20);
    println(p.read() + p.offset(1).read());
    Ptr::free(p);
}

puts("Hello from libc");

puts("Hello from libc");
```

### Project Build System (`build.she`)

When `build.she` is present in the working directory, `shec` compiles and caches `.she-cache/build_bin` (rebuilding it when `build.she`, any of its transitive `import`s, or `shec` changes) and forwards project commands to it. During compilation, `shec` also caches LLVM IR object chunks by content hash under `.she-cache/obj/`.

```sh
shec                 # Build all targets defined in build.she
shec build           # Same as `shec`
shec test            # Run all registered test_dir() suites in parallel (8 workers)
shec <step>          # Run a custom step (e.g. `shec run`, `shec clean`)
shec --help          # Print available steps and targets
shec -Dforce         # Force full rebuild ignoring mtime cache
shec -Dopt=-O0       # Override optimization level (default: -O2)
shec run -- arg1     # Forward arguments after `--` to `b.run_target(...)`
```

Incremental rebuilds check `mtime` across `build.she`, `c_src(...)` files, the root `.she` file, and all transitive `import`ed `.she` dependencies. On Windows, `.exe` is appended automatically to default target outputs.

```she
import "std/build.she";
import "std/os.she";

b := Build::init();

// Read custom -D flags or options
mode := b.option("mode", "dev");
verbose := b.has_flag("verbose");

// Define executable targets (default output: .she-cache/bin/<name>)
app := b.exe("myapp", "src/main.she")
    .out("bin/myapp")
    .opt("-O2")
    .c_src("src/native.c")
    .flags("-lm");

// Register parallel test directories (*.she.correct & err_*.she.error)
b.test_dir("test");

// Register custom steps
b.step("run", "Build and run myapp", fn() {
    b.run_target(app);
});

b.step("clean", "Remove .she-cache", fn() {
    b.remove_dir(".she-cache");
});

b.finish();
```

---

## Global Builtins & Standard Library (`std/`)

Only three functions are globally available without an import:

| Builtin | Signature | Description |
| --- | --- | --- |
| `print` | `fn print(vals: Any...) Void` | Prints one or more values to stdout without a trailing newline. |
| `println` | `fn println(vals: Any...) Void` | Prints one or more values to stdout followed by a newline. |
| `exit` | `fn exit(code: Int) Void` | Terminates the process immediately with exit status `code`. |

Generated API docs are in [`docs/api/index.html`](docs/api/index.html) (searchable browser UI with fuzzy search) and [`docs/api/README.md`](docs/api/README.md) (`make docs` to regenerate). See also [`docs/roadmap.md`](docs/roadmap.md).

| Module | Contents |
| --- | --- |
| `std/fmt.she` | Type-checked `Fmt::printf`, `Fmt::sprintf` |
| `std/str.she` | `Int::parse`, `Double::parse`, slicing, searching, splitting, trimming, case conversion, `join` |
| `std/list.she` | `Ordered` trait, `clone`, `first`, `last`, `pop`, `index_of`, `contains`, `reverse`, `slice`, `map`, `filter`, `reduce`, `any`, `all`, `sort`, `sort_by`, `min`, `max`, `sum` |
| `std/map.she` | `Map[K, V]` open-addressing hash map with `Hash::of` |
| `std/set.she` | `Set[T]` generic hash set (`add`, `has`, `remove`, `unite`, `intersect`, `diff`) |
| `std/regex.she` | Regular expression engine (`Regex::compile`, `is_match`, `find`, `find_all`, `replace_all`) & `glob_match` |
| `std/vec.she` | `Vec2`, `Vec3`, `Vec4` vector math |
| `std/math.she` | `PI`, `TAU`, `E`, `abs`, `clamp`, `pow`, `gcd`, `lcm`, `lerp` |
| `std/rand.she` | SplitMix64 / xorshift64\* PRNG (`range`, `chance`, `float`, `range_f`) |
| `std/time.she` | `Time::now_ms`, `Time::sleep_ms`, `DateTime`, ISO-8601 (`from_unix_ms`, `to_unix_ms`, `format_iso`, `parse_iso`) |
| `std/error.she` | `Error` interface, `ErrorBase`, `SimpleError`, `Error::new`, `Error::with_code` |
| `std/fs.she` | `Fs::read_file`, `write_file`, `read_bytes`, `write_bytes`, `exists`, `mtime` |
| `std/path.she` | Cross-platform paths: `Path::sep`, `Path::is_abs`, `Path::join`, `Path::join_all`, `Path::normalize`, `Path::dir`/`base`/`ext` |
| `std/os.she` | `Os::args`, `Os::input`, `exec`, `exec_output`, `exec_parallel`, `getenv`/`setenv`, `cwd`/`chdir`, `mkdir_all`, `listdir`, `platform`, `arch` |
| `std/dl.she` | Dynamic shared library loading (`Dl::open`, `Dl::sym`, `Dl::call1`, `Dl::close`) for plugins and live hot reloading |
| `std/sys.she` | `Gc::collect`, `Gc::count`, `Hash::of` |
| `std/json.she` | `Json` union, `Json::parse`, `Json::try_parse` (`Json ! Error`), `Json::stringify`, `Json::pretty`, opt-in `Json::encode`/`Json::decode` (`@[json]`) |
| `std/reflect.she` | Struct, attribute (`@[...]`), enum, and union reflection |
| `std/serde.she` | `Serde` (automatic binary struct serialization via reflection) and `Codec` (manual streaming byte/hex reader-writer) |
| `std/template.she` | HTML-escaping template engine (`TemplateContext`, `Template::render`, `render_struct`, `render_json`, `{{#if}}`, `{{#each}}`, `{{{raw}}}`) |
| `std/task.she` | `Scope`, `Task[T]`, `Channel[T]`, `Mutex[T]`, `Thread`, `SyncMutex[T]`, `AtomicInt` |
| `std/log.she` | `spdlog`-style async `Logger` (`LogLevel`, `LogSink`, `AsyncOverflowPolicy`, rotating file & colored console sinks, `Log::default`) |
| `std/http.she` | Fiber-aware HTTP/1.1 & HTTPS/TLS Keep-Alive client (`Http`, `HttpClient`) and server (`HttpServer`) |
| `std/pulse.she` | `Pulse`, `PulseApp`, `RequestContext` (`using req: HttpRequest`), middleware, `PulseError`, `HttpError`, `RequestContext::bind` (`@[path]`, `@[query]`, `@[header]`, `@[json]`, `@[required]`) |
| `std/ws.she` | RFC 6455 WebSocket server (`WsServer`) and `ws://` / `wss://` TLS client (`Ws::connect`, `WsConn`) |
| `std/net.she` | Non-blocking UDP sockets (`UdpSocket::bind`, `open`, `send`, `recv`) |
| `std/raylib.she` | Raylib graphics/audio/input bindings (`Rl::*`, `RL_*`, paired with `std/she_raylib.c`) |
| `std/tween.she` | `Tween` & `Ease` easing functions |
| `std/build.she` | `Build`, `BuildTarget`, incremental rebuilds and parallel test runner |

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
| **`fib(45)`** *(recursive scalar compute)* | 1.70 s | 1.54 s | 1.53 s | 2.29 s | **1.49 s** |
| **`sieve(10,000,000 × 200)`** *(Sieve of Eratosthenes)* | 5.66 s (`[Bool]`)<br>**1.76 s** (`Ptr[u8]`) | 1.79 s | **1.76 s** | 2.75 s | 3.03 s |
| **`tree(depth 15 × 2000)`** *(~131M heap nodes)* | 1.22 s | 1.82 s | 1.54 s | 1.06 s | **0.46 s** |
| **`log_agg(30,000,000)`** *(split, parse, `Map[String, Int]`)* | 1.96 s | 1.37 s | 1.10 s | 1.35 s | **0.73 s** |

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
- `examples/tanks.she`, `examples/tanks_server.she` + `examples/tanks_client.she`: Local and multiplayer tank arena (`./build/shec tanks`)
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
docs/        Generated API docs (docs/api/)
examples/    Example programs
test/        Compiler and stdlib test suite (run_tests.sh)
```
