# The `she` Programming Language

`she` is a statically typed, garbage-collected, self-hosted systems and application language that compiles via LLVM IR to native binaries on **macOS**, **Linux**, and **Windows** (`x86_64` and `arm64`), linked against a minimal pure-C runtime.

---

## Design Philosophy

`she` is built around four core principles:

1. **Clarity over Ceremony**
   - Type inference (`:=`), Uniform Function Call Syntax (`obj.method()`), structural `interface`s (no `implements` boilerplate), field/method promotion via `using`, and reflection-driven JSON/binary serialization (`std/serde.she`) eliminate repetitive boilerplate without hiding types.
2. **Explicitness Where Bugs Happen**
   - Nullability is tracked in the type system (`?T`), recoverable failures use explicit error unions (`T ! E` with `try` / `catch`), `enum`s are nominal and type-safe, `match` checks exhaustiveness on enums and tagged unions, and module declarations are private by default unless marked `pub`.
3. **Pragmatic Native Performance**
   - Programs compile to native machine code through LLVM IR and link against a single self-contained C runtime (`runtime/she_runtime.c`) featuring a conservative mark-and-sweep GC, stackful cooperative fibers with `poll()`/`WSAPoll` non-blocking I/O, multi-core OS threads, and zero-overhead `extern fn` / `cstruct` C FFI.
4. **Self-Hosted & Batteries-Included**
   - Everything from the compiler (`selfhost/`), LSP server (`lsp/`), and incremental build system (`std/build.she`) to the web framework (`std/web.she`), WebSockets, templates, reflection, and doc generator (`tools/docgen.she`) is written in `she` itself.

---

## Getting Started

### Prerequisites
- A C/LLVM toolchain (`clang` or `cc`)
- **macOS / Linux**: `make` (and `bash` for the test runner)
- **Windows**: Clang (LLVM for Windows, MSYS2 `clang64`, or `zig cc`) — MSVC `cl.exe` cannot compile `.ll` IR files; set `CC=clang` if `cc` is not on `PATH`

### Build, Bootstrap & Test

```sh
# Build the C runtime (build/libshe_runtime.a) and self-hosted compiler (build/shec)
make

# Verify bit-identical self-hosting (Stage 2 LLVM IR == Stage 3 LLVM IR)
make bootstrap

# Run the full compiler & stdlib test suite
make test

# Generate API documentation into docs/api/
make docs

# Install shec, libshe_runtime.a, and std/*.she to ~/.local (or PREFIX=...)
make install
```

### CLI Usage

```sh
shec run hello.she                  # Compile to a temp binary and run immediately
shec build app.she -o app           # Compile to a native binary (-O2 default)
shec build app.she -o app -O0       # Optimization level (-O0 .. -O3)
shec build app.she -o app -g        # Emit DWARF debug line info (lldb/gdb)
shec build app.she -o app --emit-ll # Emit LLVM IR (app.ll) without linking
shec build                          # Build project defined by build.she
shec test                           # Run project or repo tests
shec --help                         # List build.she steps and -D options
```

Extra C source files and linker flags can be passed after `-o <output>`:

```sh
shec build app.she -o app helper.c -lm
```

---

## Language Guide

### 1. Bindings, Strings & Control Flow

`she` supports type inference (`:=`), immutable `const` bindings, bitwise operators (`&`, `|`, `^`, `<<`, `>>`, `~`), dedented multiline strings (`"""..."""`), and type-checked `printf` / `sprintf`.

```she
import "std/str.she";

name := "she";
version: const = 1;

flags := (1 << 2) | (1 << 0);
if (flags & 4) != 0 {
    println("flag bit 2 set");
} else if version == 0 {
    println("dev build");
} else {
    println("release");
}

banner := """
    Welcome to "she"!
    Automatically dedented multiline string.
    """;

msg := sprintf("lang=%s v%d pi=%.2f ok=%b", name, version, 3.14159, true);
printf("%s\n%s\n", banner, msg);

words := "one,two,three".split(",");
println(words.join(" | "));
```

### 2. Optionals (`?T`) & Error Handling (`T ! E`)

Nullability and recoverable errors are distinct, explicit concepts:
- `?T` represents an optional value (`null` or `T`), unwrapped safely with `null` checks or optional-call propagation `fn?(opt)`.
- `T ! E` (or `! E` for void) represents a function that returns `T` or fails with an `Error` `E`. Use `try` to propagate or `catch` to handle.

```she
import "std/error.she";
import "std/fs.she";

maybe_port: ?Int = 8080;
if maybe_port != null {
    println("Port is set");
}

fn load_config(path: String) String ! Error {
    text := try Fs::read_file(path); // propagates Error if read fails
    return text;
}

cfg := load_config("config.txt") catch err {
    println("Using default config (" + err.message() + ")");
    return;
};
```

### 3. Functions, Closures & UFCS

Functions are first-class values (`fn(T) R`). Closures capture outer variables by reference (supporting mutable state). Methods defined as `Type::method(self, ...)` can be called either as `Type::method(x, ...)` or via UFCS as `x.method(...)`.

```she
fn make_counter(start: Int) fn(Int) Int {
    total := start;
    return fn(delta: Int) Int {
        total = total + delta;
        return total;
    };
}

fn apply(xs: [Int], f: fn(Int) Int) [Int] {
    out: [Int] = [];
    for x in xs {
        out.append(f(x));
    }
    return out;
}

inc := make_counter(10);
println(inc(5)); // 15
println(inc(3)); // 18

doubled := apply([1, 2, 3], fn(x: Int) Int { return x * 2; });
```

### 4. Data Modeling: `struct`, `cstruct`, `enum`, `union` & `match`

- `struct`: GC-managed record with optional default field values and `@[...]` attributes.
- `cstruct`: C-ABI value struct passed by value to C functions.
- `enum`: Nominal type-safe enumeration with optional integer discriminants (`as Int`, `Enum::from_int`).
- `union`: Tagged sum type matched exhaustively with `match` (supports `_` wildcard).

```she
Point :: struct {
    x: Int = 0,
    y: Int = 0,
}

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

fn describe(s: Shape, k: Key) {
    match s {
        Circle(r) => printf("Circle r=%d\n", r),
        Rect(p)   => printf("Rect %dx%d\n", p.x, p.y),
        _         => println("Empty"),
    }

    match k {
        Space => println("space"),
        Enter => println("enter"),
        Esc   => println("esc"),
    }

    code := k as Int;
    parsed: ?Key = Key::from_int(code);
}

p: Point = { .x = 10, .y = 20 };
describe(Shape::Rect(p), Key::Space);
```

### 5. Composition (`using`), Structural `interface`s & Generics

- `using` embeds a field into a struct and promotes all of its fields and methods onto the outer struct.
- `interface`s are satisfied **structurally**: any type that provides the required methods satisfies the interface automatically—no `implements` declaration needed.
- Bracket generics (`[T]`, `Map[K, V]`) work across functions, structs, and methods.

```she
Greeter :: interface {
    fn greet(self) String;
}

Named :: struct { name: String }
fn Named::greet(n: Named) String { return "Hello, " + n.name; }

User :: struct {
    using base: Named, // promotes .name and .greet() onto User
    id: Int,
}

u: User = { .base = { .name = "Alice" }, .id = 1 };
g: Greeter = u; // structural satisfaction
println(g.greet());
```

### 6. Metaprogramming, Reflection & Serialization

#### Compile-Time Macros & Directives
- `macro fn`: AST-level compile-time macros invoked with `#name(...)`.
- `#embed("path")`: Embeds a file as a `String` constant at compile time.
- `#file`, `#line`: Source location directives.

```she
INDEX_HTML: const = #embed("examples/web/index.html");

macro fn twice(x: Expr) Expr {
    return Ast::binary("+", x, x);
}

printf("file=%s line=%d val=%d\n", #file, #line, #twice(21)); // val=42
```

#### Compile-Time Reflection (`std/reflect.she`) & `@[...]` Attributes
Inspect structs, `@[key = val]` / `@[flag]` attributes, enums, and tagged unions, and dynamically read/write struct fields:

```she
import "std/reflect.she";

Config :: struct {
    @[env = "PORT", required]
    port: Int,
    @[env = "HOST"]
    host: String = "127.0.0.1",
}

Role :: enum { Admin, Member, Guest }

meta := Reflect::of[Config]();
for f in meta.fields {
    printf("%s: %s (env=%s)\n", f.name, f.type_name, f.attr_get("env"));
}

// Enum & union reflection
println(Reflect::enum_name(Role::Admin)); // "Admin"
println(Reflect::enum_variants[Role]());  // ["Admin", "Member", "Guest"]
```

#### Zero-Boilerplate JSON & Binary Serde (`std/serde.she`)

```she
import "std/serde.she";

Account :: struct {
    @[json = "user_id"]
    id: Int,
    name: String,
    @[json = "-"]
    secret: String = "hidden",
}

a: Account = { .id = 1, .name = "alice" };
json_str := Serde::to_json_pretty(a);

a2: Account = { .id = 0, .name = "" };
Serde::from_json(json_str, a2);
```

### 7. Concurrency & Parallelism (`std/task.she`)

`she` provides both **stackful cooperative fibers** (scheduled over non-blocking `poll`/`WSAPoll` I/O) and **multi-core OS threads**:

```she
import "std/task.she";

// Structured concurrency: Scope waits for all child fibers before exiting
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
            v := ch.recv_or(-1);
            if v < 0 { break; }
            total.update(fn(cur: Int) Int { return cur + v; });
        }
    });

    println(a.join()); // 42
});
println(total.get()); // 100

// Multi-core OS threads
Thread::parallel_for(1000, 4, fn(start: Int, end: Int) {
    // executes [start, end) chunks across 4 OS threads
});
```

### 8. C FFI & Module Visibility

Top-level globals and symbols are private to their file by default; use `pub` to export. Call any C function directly with `extern fn`:

```she
extern fn puts(s: String) Int;

pub DEFAULT_TIMEOUT := 5000;
puts("Hello directly from libc!");
```

---

## Standard Library (`std/`)

Full generated API documentation lives in [docs/api/README.md](docs/api/README.md) (regenerate with `make docs`).

### Core & Data
| Module | Description |
| --- | --- |
| `std/str.she` | String slicing, searching, splitting, trimming, case conversion, `join` |
| `std/list.she` | Generic list helpers (`clone`, `first`, `last`, `pop`, `index_of`, `contains`, `reverse`, `slice`, `map`, `filter`, `reduce`, `any`, `all`, `sort_by`) |
| `std/map.she` | Generic open-addressing hash map (`Map[K, V]`) with structural hashing (`Hash::of`) |
| `std/vec.she` | `Vec2`, `Vec3`, `Vec4` vector math utilities |
| `std/math.she` | `PI`, `TAU`, `E`, `abs`, `clamp`, `pow`, `gcd`, `lcm`, `lerp` |
| `std/rand.she` | SplitMix64-seeded xorshift64\* PRNG (`range`, `chance`, `float`, `range_f`) |
| `std/time.she` | `Time::now_ms`, `Time::sleep_ms` |
| `std/error.she` | `Error` interface, `ErrorBase`, `SimpleError`, `Error::new`, `Error::with_code` |

### Data Formats, Reflection & Templates
| Module | Description |
| --- | --- |
| `std/json.she` | `Json` union, parser (`Json::parse`), UFCS accessors, serializer (`Json::stringify`, `pretty`) |
| `std/reflect.she` | Compile-time reflection for structs, `@[...]` attributes, enums, and unions |
| `std/serde.she` | Automatic reflection-based JSON & binary struct serialization (`Serde`, `Codec`) |
| `std/template.she` | HTML-escaping template engine (`Template::render`, `{{#if}}`, `{{#each}}`, `{{{raw}}}`) |

### Concurrency, System & Build
| Module | Description |
| --- | --- |
| `std/task.she` | `Scope`, `Task[T]`, `Channel[T]`, `Mutex[T]`, `Thread`, `SyncMutex[T]`, `AtomicInt` |
| `std/fs.she` | File I/O (`Fs::read_file`, `write_file`, `read_bytes`, `write_bytes`, `exists`, `mtime`) returning `T ! Error` |
| `std/path.she` | Cross-platform `path_dir`, `path_base`, `path_ext`, `path_join` |
| `std/os.she` | `Os::args`, `exec`, `exec_output`, `getenv`/`setenv`, `cwd`/`chdir`, `mkdir_all`, `listdir`, `platform`/`arch` |
| `std/sys.she` | `Gc::collect`, `Gc::count`, `Hash::of` |
| `std/build.she` | Zig-style pure-`she` incremental build & parallel test runner (`Build`, `BuildTarget`) |

### Web, Networking & Graphics
| Module | Description |
| --- | --- |
| `std/web.she` | Web framework (`WebApp`, `Ctx` with `using req: HttpRequest`, middleware, `WebError`, `HttpError`, `handle_json`, `Ctx::bind` with `@[path]`/`@[query]`/`@[header]`/`@[json]`/`@[required]`) |
| `std/http.she` | Fiber-aware HTTP/1.1 Keep-Alive client (`Http`, `HttpClient`) and server (`HttpServer`) |
| `std/ws.she` | RFC 6455 WebSocket server & client (`WsServer`, `Ws::connect`, `WsConn`) |
| `std/net.she` | Non-blocking UDP sockets (`UdpSocket::bind`, `open`, `send`, `recv`) |
| `std/raylib.she` | Raylib graphics/audio/input bindings (`Rl::*`, `RL_*`) paired with `examples/she_raylib.c` |
| `std/tween.she` | `Tween` & `Ease` easing functions (`linear`, `smoothstep`, `in_quad`, `out_quad`, `cubic`, `out_back`, `out_bounce`) |

---

## Tooling & Ecosystem

### Project Build Script (`build.she`)
Place a `build.she` at your project root and run `shec build`, `shec test`, or `shec <step>` (incremental `mtime` caching in `.she-cache/`):

```she
import "std/build.she";

b := Build::init();
app := b.exe("myapp", "src/main.she").out("bin/myapp");
b.test_dir("test");
b.step("run", "Build and run myapp", fn() { b.run_target(app); });
b.finish();
```

### Language Server (`she-lsp`) & Editor Extension (`vscode-she/`)
`she` includes a self-hosted LSP server ([lsp/she_lsp.she](lsp/she_lsp.she) + [lsp/lsp_io.c](lsp/lsp_io.c)) providing live diagnostics, hover, go-to-definition, completions, and document symbols, paired with a VS Code / Antigravity extension (`vscode-she/`):

```sh
# Build the LSP server
./build/shec build lsp/she_lsp.she -o build/she-lsp lsp/lsp_io.c

# Symlink the extension for VS Code or Antigravity
ln -s /path/to/she/vscode-she ~/.vscode/extensions/she-lang
# or: ln -s /path/to/she/vscode-she ~/.antigravity/extensions/she-lang
```

---

## Examples

- **Web & Networking**:
  - `examples/web_app.she` — Full-CRUD web app using `std/web.she`, `Ctx::bind`, middleware, and JSON APIs
  - `examples/http_server.she` — `#embed` HTML + `Serde` JSON server
- **Language & Concurrency**:
  - `examples/concurrency.she` — `Scope`, `Channel[T]`, `Mutex[T]`, and `Thread::parallel_for`
  - `examples/error_handling.she` — `Error`, `T ! E`, `try` / `catch`
  - `examples/oop.she` — `using` embedding and structural `interface`s
  - `examples/json_and_serde.she` — Reflection (`@[...]`, enums, unions) and `Serde`
  - `examples/macros_and_comptime.she` — `macro fn`, `#embed`, `#file`, `#line`
  - `examples/match.she`, `examples/lisp.she`, `examples/guessing_game.she`
- **Graphics & Games (Raylib + `examples/she_raylib.c`)**:
  - `examples/editor.she` — HiDPI graphical Vim-modal text editor with `.she` syntax highlighting
  - `examples/tanks_server.she` + `examples/tanks_client.she` — 60 Hz HTTP Keep-Alive multiplayer arena (`./build/shec tanks`)
  - `examples/fps_arena.she`, `examples/space_invaders.she`, `examples/pong.she`, `examples/dungeon_gui.she`, `examples/raylib_demo.she`

---

## Repository Layout

```text
build.she    Pure-she project build script (shec build / shec test / shec tanks)
bootstrap/   Stage-0 LLVM IR (shec.ll) used to bootstrap build/shec
selfhost/    Self-hosted compiler (lexer, parser, ast, analyzer, codegen, shec)
runtime/     Pure-C runtime, GC, fiber scheduler, sockets, threads, OS helpers
std/         Standard library modules
lsp/         Self-hosted LSP server (she_lsp.she + lsp_io.c)
vscode-she/  VS Code / Antigravity extension (syntax, snippets, LSP client)
tools/       Developer tools (docgen.she API documentation generator)
docs/        Generated API documentation (docs/api/)
examples/    Example programs (web, concurrency, compiler/Lisp, Raylib games & editor)
test/        Positive and negative compiler/stdlib tests (run_tests.sh)
```
