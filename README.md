# The `she` Programming Language

`she` is a statically typed, garbage-collected, self-hosted programming language that compiles to native binaries via LLVM IR and links against a minimal pure-C runtime.

- **Self-hosted compiler** (`selfhost/*.she`) with bit-identical Stage 2 / Stage 3 bootstrap verification
- **Pure C runtime** (`runtime/she_runtime.c`) with a conservative mark-and-sweep GC, stackful fibers, `poll()`-based non-blocking I/O, and multi-core OS threads
- **Zero-boilerplate C FFI** (`extern fn`, `cstruct` C-ABI value structs) and module-private globals by default (`pub` to export)
- **Modern type system**: type inference, `const` bindings, optionals (`?T`), error unions (`T ! E` / `! E` with `try` / `catch`), `using` field embedding, structural `interface`s, tuples, structs (with defaults & backtick tags), `cstruct`, type-safe `enum` (with explicit discriminants, `as Int`, `Enum::from_int`, exhaustive `match`), tagged `union` + `match` (with `_` wildcard), `else if` chains, bitwise operators (`&`, `|`, `^`, `<<`, `>>`, `~`), bracket generics (`[T]`, `Map[K, V]`), UFCS (`obj.method()`), and first-class closures (`fn(T) R`) with mutable captures
- **Compile-time metaprogramming**: `macro fn` AST macros and `#embed("path")`, `#file`, `#line` directives
- **IDE & Tooling**: built-in LSP server (`build/she-lsp`) and VS Code / Antigravity extension (`vscode-she/`)
- **Batteries included**: `printf`/`sprintf`, `"""..."""` multiline strings, structured concurrency (`Scope`, `Task[T]`, `Channel[T]`, `Thread`), HTTP/1.1 Keep-Alive client & server, WebSockets (`std/ws.she`), UDP sockets (`std/net.she`), HTML templates, reflection, JSON/binary serde, tweening, and Raylib bindings

---

## Building & Installing

Requires a C compiler (`cc` / Clang) and `make`.

```sh
# Build the self-hosted compiler (build/shec) and C runtime (build/libshe_runtime.a)
make

# Verify bit-identical self-hosting (Stage 2 == Stage 3 LLVM IR)
make bootstrap

# Run the full compiler & stdlib test suite
make test

# Install shec, libshe_runtime.a, and std/*.she to ~/.local (or PREFIX=...)
make install
```

### CLI Usage

```sh
shec run hello.she                  # Compile and run immediately
shec build app.she -o app           # Compile to a native binary
shec build app.she -o app -O0       # Fast unoptimized build (-O0..-O3, default -O2)
shec build app.she -o app -g        # Include DWARF debug info (lldb/gdb line info)
shec build app.she -o app --emit-ll # Also emit LLVM IR (app.ll)
shec build                          # Build project defined in build.she
shec test                           # Run project or repo tests
shec --help                         # List build.she steps & -D options
```

Extra C files and linker flags can be passed directly after `-o <output>`:

```sh
shec build app.she -o app helper.c -lm
```

---

## Language Tour & Code Snippets

### Variables, Optionals, and UFCS

```she
import "std/str.she";

name := "she";
version: const = 1;

maybe_port: ?Int = 8080;
if maybe_port != null {
    println("Listening on " + name + " v" + String::from_int(version));
} else if version == 0 {
    println("Dev build");
} else {
    println("No port configured");
}

flags := (1 << 2) | (1 << 0); // bitwise: &, |, ^, <<, >>, ~
if (flags & 4) != 0 {
    println("flag bit 2 set");
}

words := "one,two,three".split(",");
println(words.join(" | "));
```

### Structs, `cstruct`, Enums, Tagged Unions, and Pattern Matching

```she
Point :: struct {
    x: Int,
    y: Int,
}

// C-ABI value struct (passed by value to C functions / Raylib)
Vec2 :: cstruct {
    x: Float,
    y: Float,
}

// Type-safe nominal enum with optional integer discriminants
Key :: enum {
    Space = 32,
    Enter = 257,
    Esc = 256,
}

// Tagged union
Shape :: union {
    Circle: Int,
    Rect: Point,
    Empty,
}

fn describe(s: Shape, k: Key) {
    match s {
        Circle(r) => println("Circle radius=" + String::from_int(r)),
        Rect(p)   => println("Rect " + String::from_int(p.x) + "x" + String::from_int(p.y)),
        _         => println("Other shape"),
    }

    // Exhaustive enum match + Int conversions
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

### Compile-Time Macros & Directives (`macro fn`, `#embed`, `#file`, `#line`)

```she
// Embed files directly into the binary as a String at compile time
INDEX_HTML: const = #embed("web/index.html");

// Compile-time AST macro function
macro fn twice(x: Expr) Expr {
    return Ast::binary("+", x, x);
}

printf("file=%s line=%d val=%d\n", #file, #line, #twice(21)); // val=42
```

### Functions, Closures, and Generics

```she
import "std/map.she";

fn double(x: Int) Int {
    return x * 2;
}

fn map_ints(xs: [Int], f: fn(Int) Int) [Int] {
    out: [Int] = [];
    for x in xs {
        out.append(f(x));
    }
    return out;
}

fn compose(f: fn(Int) Int, g: fn(Int) Int) fn(Int) Int {
    return fn(x: Int) Int {
        return f(g(x));
    };
}

fn make_counter(start: Int) fn(Int) Int {
    total := start;
    return fn(delta: Int) Int {
        total = total + delta;
        return total;
    };
}

// Pass named functions and inline closures
nums := [1, 2, 3, 4];
doubled := map_ints(nums, double);
squared := map_ints(nums, fn(x: Int) Int { return x * x; });

// Compose and store functions in a pipeline list
add1 := fn(x: Int) Int { return x + 1; };
double_then_add1 := compose(add1, double);
println(double_then_add1(5)); // 11

pipeline: [fn(Int) Int] = [double, add1, fn(x: Int) Int { return x * 10; }];
v := 3;
for step in pipeline {
    v = step(v);
}
println(v); // ((3 * 2) + 1) * 10 = 70

// Stateful closure
inc := make_counter(10);
println(inc(5)); // 15
println(inc(3)); // 18

// Generic Map[K, V]
scores := Map::new[String, Int]();
scores.set("alice", 100);
if scores.has("alice") {
    println("alice is in the map");
}
```

### Field Embedding (`using`), Structural Interfaces & Error Handling (`T ! E`)

```she
import "std/error.she";
import "std/fs.she";

Greeter :: interface {
    fn greet(self) String;
}

Named :: struct { name: String }
fn Named::greet(n: Named) String { return "Hello, " + n.name; }

User :: struct {
    using base: Named, // promotes `name` and `greet()` onto `User`
    id: Int,
}

fn load_config(path: String) String ! Error {
    text := try Fs::read_file(path); // propagates `Error` on failure
    return text;
}

u: User = { .base = { .name = "Alice" }, .id = 1 };
g: Greeter = u; // structural satisfaction — no `implements` needed
println(g.greet());

cfg := load_config("missing.txt") catch err {
    println("Fallback due to: " + err.message());
    return;
};
```

### Zero-Boilerplate JSON Serialization (`std/serde.she` + Reflection)

Structs support compile-time reflection and backtick struct tags, so `Serde::to_json`, `Serde::to_json_pretty`, and `Serde::from_json` work automatically with zero per-struct boilerplate (while `Codec` remains available for custom or binary serialization):

```she
import "std/serde.she";

User :: struct {
    @[json = "user_id"]
    id: Int,
    @[json = "user_name"]
    name: String,
    @[json = "-"]
    secret: String = "hidden",
    tags: [String]  = [],
}

u: User = { .id = 1, .name = "alice", .tags = ["dev", "she"] };

// Automatic JSON encode (honors tags, skips `json:"-"`)
json_str := Serde::to_json_pretty(u);
println(json_str);

// Automatic JSON decode
u2: User = { .id = 0, .name = "" };
Serde::from_json(json_str, u2);
```

### Compile-Time Reflection (`std/reflect.she`)

Inspect struct fields, types, and backtick tags at compile time, or read/write fields dynamically:

```she
import "std/reflect.she";

Config :: struct {
    port: Int    `env:"PORT"`,
    host: String = "127.0.0.1" `env:"HOST"`,
}

meta := Reflect::of[Config]();
println(meta.name); // "Config"
for f in meta.fields {
    printf("%s: %s (env=%s)\n", f.name, f.type_name, f.tag_get("env"));
}

cfg: Config = { .port = 8080 };
println(Reflect::get_int(cfg, 0)); // 8080
Reflect::set_str(cfg, 1, "0.0.0.0");
println(cfg.host);                 // "0.0.0.0"
```

### Multiline Strings & `printf` / `sprintf`

```she
banner := """
    Welcome to "she"!
    Line 2 (automatically dedented)
    """;

msg := sprintf("port=%04d pi=%.2f ok=%b", 80, 3.14159, true);
printf("%s\n%s\n", banner, msg);
```

### Structured Concurrency: `Scope`, `Channel[T]`, and `Mutex[T]` (`std/task.she`)

Colorless stackful fibers with `Scope::run` (all child tasks finish before the scope exits), typed `Task[T]`, `Channel[T]`, and `Mutex[T]`:

```she
import "std/task.she";

// 1. fork / join with typed return values
Scope::run(fn(s: Scope) {
    a := s.fork(fn() Int {
        Task::sleep_ms(20);
        return 20;
    });
    b := s.fork(fn() Int {
        Task::sleep_ms(20);
        return 22;
    });
    println(a.join() + b.join()); // 42 in ~20ms
});

// 2. Channels and Mutexes across spawned fibers
ch := Channel::new[Int]();
total := Mutex::new(0);

Scope::run(fn(s: Scope) {
    s.spawn(fn() {
        for i in 1..5 {
            ch.send(i * 10);
        }
        ch.close();
    });

    s.spawn(fn() {
        while true {
            v := ch.recv_or(-1);
            if v < 0 { break; }
            total.update(fn(cur: Int) Int { return cur + v; });
        }
    });
});
println(total.get()); // 100

// 3. Multi-core OS threads (Thread::spawn / Thread::parallel_for)
Thread::parallel_for(1000, 4, fn(start: Int, end: Int) {
    // runs [start, end) chunks across 4 worker threads in parallel
});
```

### HTTP Keep-Alive, WebSockets, UDP & Templates (`std/http.she`, `std/ws.she`, `std/net.she`, `std/template.she`)

```she
import "std/http.she";
import "std/template.she";

// Persistent Keep-Alive server
srv := HttpServer::listen(8080);
srv.serve(fn(req: HttpRequest) HttpResponse {
    ctx := TemplateCtx::new().set("path", req.path);
    html := Template::render("<h1>Hello from {{path}}</h1>", ctx);
    return HttpResponse::html(200, html);
});

// Persistent Keep-Alive client
client := HttpClient::new("http://127.0.0.1:8080");
res := client.get("/");
client.close();
```

### Build System (`build.she` + `std/build.she`)

Write a `build.she` at your project root and run `shec build`, `shec test`, or `shec <step>` (cached in `.she-cache/` with incremental `mtime` rebuilds and parallel tests):

```she
import "std/build.she";

b := Build::init();
app := b.exe("myapp", "src/main.she").out("bin/myapp");
b.test_dir("test");
b.step("run", "Build and run myapp", fn() { b.run_target(app); });
b.finish();
```

### C FFI (`extern fn`)

```she
extern fn puts(s: String) Int;

puts("Hello directly from libc!");
```

---

## Standard Library (`std/`)

Full generated API documentation (Markdown + searchable HTML) lives in [`docs/api/README.md`](docs/api/README.md) (regenerate with `make docs` or `./build/shec run tools/docgen.she`).

| Module | Description |
| --- | --- |
| `std/str.she` | String slicing, searching, splitting, trimming, case conversion, `join` |
| `std/list.she` | Generic list utilities (`clone`, `first`, `last`, `pop`, `index_of`, `contains`, `reverse`, `slice`, `map`, `filter`, `reduce`, `any`, `all`, `sort_by`, `sum`, `sort_int`) |
| `std/map.she` | Generic open-addressing hash map (`Map[K, V]`) with structural hashing (`Hash::of`) |
| `std/json.she` | `Json` union, parser (`Json::parse`), UFCS accessors, and serializer (`Json::stringify`, `pretty`) |
| `std/reflect.she` | Compile-time struct reflection & `@[...]` attribute inspection |
| `std/serde.she` | Automatic reflection-based JSON & binary struct serialization (`Serde`, `Codec`) |
| `std/task.she` | Structured concurrency: `Scope`, `Task[T]` (`fork`/`join`), `Channel[T]`, `Mutex[T]`, and multi-core `Thread` (`spawn`, `parallel_for`, `SyncMutex[T]`, `AtomicInt`) |
| `std/http.she` | Fiber-aware HTTP/1.1 Keep-Alive client (`Http`, `HttpClient`) and server (`HttpServer`) |
| `std/web.she` | Flagship web framework (`WebApp`, `Ctx`, middleware, `WebError`, `@[path]`/`@[query]`/`@[json]`/`@[required]` binding) |
| `std/ws.she` | RFC 6455 WebSocket server & client (`WsServer`, `Ws::connect` returning `WsConn ! Error`, `WsConn`) |
| `std/net.she` | Non-blocking UDP sockets (`UdpSocket::bind`, `open`, `send` returning `! Error`, `recv`) |
| `std/template.she` | HTML-escaping template engine (`Template::render`, `{{#if}}`, `{{#each}}`, `{{{raw}}}`) |
| `std/tween.she` | `Tween` & `Ease` easing functions (`linear`, `smoothstep`, `in_quad`, `out_quad`, `cubic`, `out_back`, `out_bounce`) |
| `std/raylib.she` | Raylib graphics/audio/input bindings (`Rl::*`, `RL_*`) paired with `examples/she_raylib.c` |
| `std/error.she` | Standard `Error` interface, `ErrorBase`, `SimpleError`, and `Error::new` / `Error::with_code` |
| `std/fs.she` | File read/write/exists/mtime helpers (`Fs::read_file`, `write_file`, `exists`, `mtime`) returning `T ! Error` |
| `std/build.she` | Zig-style pure-`she` build system (`Build`, `BuildTarget`, parallel `test_dir`) |
| `std/path.she` | `path_dir`, `path_base`, `path_ext`, `path_join` |
| `std/math.she` | `PI`, `TAU`, `E`, `abs`, `clamp`, `pow`, `gcd`, `lcm`, `lerp` |
| `std/rand.she` | SplitMix64-seeded xorshift64\* PRNG (`range`, `chance`, `float`, `range_f`) |
| `std/time.she` | `Time::now_ms`, `Time::sleep_ms` |
| `std/sys.she` | `Gc::collect`, `Gc::count`, `Hash::of` |
| `std/os.she` | `Os::args`, `Os::exec`, `exec_output`, `getenv`/`setenv`, `cwd`/`chdir`, `mkdir_all`, `listdir`, `platform`/`arch` |

---

## Language Server (LSP) & Editor Support

`she` includes a self-hosted Language Server Protocol server (`lsp/she_lsp.she` + `lsp/lsp_io.c`) and a VS Code / Antigravity extension (`vscode-she/`).

### Features
- **Live diagnostics**: runs `shec` on open/change/save and reports parse & type errors inline
- **Hover & Go-to-Definition**: inspects functions, structs, `cstruct`s, interfaces, enums, unions, constants, and `#embed`/`#file`/`#line` directives
- **Completion & Document Symbols**: keyword, stdlib namespace, and symbol outline support
- **Syntax highlighting, bracket matching & snippets**: TextMate grammar (`she.tmLanguage.json`) and code snippets (`snippets/she.json`)

### Build & Install Extension

```sh
# Build the LSP server binary
./build/shec build lsp/she_lsp.she -o build/she-lsp lsp/lsp_io.c

# Symlink the extension for VS Code:
ln -s /path/to/she/vscode-she ~/.vscode/extensions/she-lang

# Or for Antigravity:
ln -s /path/to/she/vscode-she ~/.antigravity/extensions/she-lang
```

Then run **Developer: Reload Window** (`Cmd+Shift+P`). If `build/she-lsp` is not inside the workspace `build/` folder, set `she.lsp.path` and `she.compiler.path` in editor settings.

---

## Examples

### HTTP Web Server (`examples/http_server.she`)

Embeds `examples/web/index.html` at compile time via `#embed` and serves JSON via `Serde::to_json`:

```sh
./build/shec run examples/http_server.she
# Open http://127.0.0.1:8080
```

### HiDPI Graphical Vim Text Editor (`examples/editor.she`)

A Raylib-based graphical text editor written in `she` with HiDPI Retina font rendering, `.she` syntax highlighting, undo/redo, clipboard, mouse selection, inline find (`/` or `Cmd/Ctrl+F`), and Vim modes (`NORMAL`, `INSERT`, `VISUAL`, `COMMAND`):

```sh
./build/shec build examples/editor.she -o editor examples/she_raylib.c \
  -I/opt/homebrew/opt/raylib/include /opt/homebrew/opt/raylib/lib/libraylib.a \
  -framework Cocoa -framework IOKit -framework CoreVideo -framework OpenGL -framework QuartzCore
./editor path/to/file.she
```

### Multiplayer Tanks Online (`examples/tanks_server.she` + `examples/tanks_client.she`)

An authoritative 60 Hz HTTP Keep-Alive multiplayer arena game (plus single-player `examples/tanks.she` and `examples/space_invaders.she`):

```sh
./build/shec tanks
# or manually:
./build/shec build examples/tanks_server.she -o /tmp/tanks_server
./build/shec build examples/tanks_client.she -o /tmp/tanks_client examples/she_raylib.c \
  -I/opt/homebrew/opt/raylib/include /opt/homebrew/opt/raylib/lib/libraylib.a \
  -framework Cocoa -framework IOKit -framework CoreVideo -framework OpenGL -framework QuartzCore

/tmp/tanks_server 8080
/tmp/tanks_client http://127.0.0.1:8080
```

Other Raylib examples (`examples/pong.she`, `examples/dungeon_gui.she`, `examples/raylib_demo.she`) build the exact same way against `examples/she_raylib.c`.

---

## Repository Layout

```text
build.she    Pure-she project build script (shec build / shec test / shec tanks)
bootstrap/   Stage-0 LLVM IR (shec.ll) used to bootstrap build/shec
selfhost/    Self-hosted compiler (lexer, parser, ast, analyzer, codegen, shec)
runtime/     Pure C runtime & conservative mark-and-sweep GC
std/         Standard library modules
lsp/         Self-hosted LSP server (she_lsp.she + lsp_io.c)
vscode-she/  VS Code / Antigravity extension (syntax, snippets, LSP client)
examples/    Example programs (HTTP server, 3D FPS arena, Raylib Vim editor, games)
test/        Positive and negative compiler/stdlib tests (run_tests.sh)
```
