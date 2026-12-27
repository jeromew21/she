# 11. Metaprogramming, Attributes, and Reflection

## 11.1 Compile-Time Directives

Built-in directives begin with `#` and are evaluated during semantic analysis:

| Directive | Type / Effect | Description |
| --- | --- | --- |
| `#file` | `String` | Current source file path. |
| `#line` | `Int` | Current 1-based source line number. |
| `#col` | `Int` | Current 1-based source column number. |
| `#func` | `String` | Name of the enclosing function (or `""` at top level). |
| `#os` | `String` | Target operating system (`"macos"`, `"linux"`, `"windows"`). |
| `#arch` | `String` | Target CPU architecture (`"arm64"`, `"x86_64"`). |
| `#is_debug` | `Bool` | `true` when compiled with `-g` or `-O0`, `false` in release builds. |
| `#env("VAR")` | `String` | Reads a build-time environment variable (compile error if unset). |
| `#env_or("VAR", "def")` | `String` | Reads a build-time environment variable, falling back to `"def"`. |
| `#embed("path")` | `String` | Embeds a file's UTF-8 text contents as a string constant. Paths are sandboxed to relative paths within the source/project directory (absolute paths, `..` traversal escaping the directory, and directories are compile-time errors). |
| `#embed_bytes("path")` | `[u8]` / `[u8; N]` | Embeds a file's raw bytes as a byte array literal. Same path sandboxing rules as `#embed`. |
| `#size_of(T)` | `Int` | Compile-time byte size of type `T` (matching C/LLVM ABI layout). |
| `#align_of(T)` | `Int` | Compile-time byte alignment of type `T`. |
| `#offset_of(T, field)` | `Int` | Compile-time byte offset of `field` inside `struct` or `cstruct` `T`. |
| `#type_name(T)` | `String` | Canonical compile-time name of type `T` (including instantiated generics). |
| `#assert(cond, "msg")` | Statement | Static assertion; fails compilation if `cond` evaluates to `false` (`"msg"` optional). |
| `#error("msg")` | Statement | Emits a compile-time error with message `"msg"`. |
| `#warning("msg")` | Statement | Emits a compile-time warning with message `"msg"`. |
| `#if cond { ... } else { ... }` | Conditional | Compile-time conditional compilation at top level or inside functions; untaken branches are not typechecked or emitted. |

```she
import "std/fmt.she";
import "std/mat.she";

#assert(#size_of(Mat4) == 128, "Mat4 must be 16 Doubles (128 bytes)");
#assert(#align_of(Mat4) == 8);

#if #os == "macos" {
    PLATFORM_TAG: const = "darwin";
} else {
    PLATFORM_TAG: const = "other";
}

INDEX_HTML: const = #embed("examples/web/index.html");

fn main() {
    Fmt::printf("%s:%d:%d in %s (%s/%s, debug=%b)\n",
        #file, #line, #col, #func, #os, #arch, #is_debug);
    Fmt::printf("type=%s tag=%s\n", #type_name(Mat4), PLATFORM_TAG);
}
```

## 11.2 AST Macros (`macro fn`) and the `Ast::*` API

A `macro fn` executes at compile time during semantic analysis, receiving unevaluated AST expression nodes (`Expr`) and returning a transformed `Expr` constructed via `Ast::*` builders. Macros are invoked with `#name(args...)`.

```she
macro fn twice(x: Expr) Expr {
    return Ast::binary("+", x, x);
}

fn main() {
    println(#twice(21)); // expands to `21 + 21` -> 42
}
```

### `Ast::*` Constructors

| Function | Signature | Description |
| --- | --- | --- |
| `Ast::int` | `(val: Int) Expr` | Constructs an integer literal node (`NK_INT`). |
| `Ast::float` | `(val: Double) Expr` | Constructs a floating-point literal node (`NK_FLOAT`). |
| `Ast::bool` | `(val: Bool) Expr` | Constructs a boolean literal node (`NK_BOOL`). |
| `Ast::string` | `(val: String) Expr` | Constructs a string literal node (`NK_STRING`). |
| `Ast::list` | `(elems: [Expr]) Expr` | Constructs a list literal node (`NK_LIST`). |
| `Ast::ident` | `(name: String) Expr` | Constructs an identifier node (`NK_IDENT`); splits `::`-qualified names (e.g. `"Math::abs"`). |
| `Ast::member` | `(obj: Expr, field: String) Expr` | Constructs a field/member access expression (`obj.field`, `NK_MEMBER`). |
| `Ast::subscript` | `(obj: Expr, index: Expr) Expr` | Constructs a subscript expression (`obj[index]`, `NK_SUBSCRIPT`). |
| `Ast::call` | `(name: String, args: [Expr]) Expr` | Constructs a call expression (`NK_CALL`); `name` may be `::`-qualified. |
| `Ast::binary` | `(op: String \| Int, lhs: Expr, rhs: Expr) Expr` | Constructs a binary expression (`NK_BINARY`). |
| `Ast::unary` | `(op: String \| Int, operand: Expr) Expr` | Constructs a unary expression (`NK_UNARY`). |
| `Ast::block` | `(stmts: [Expr]) Expr` | Constructs a block statement (`NK_BLOCK`) from a list of statement/expression nodes. |
| `Ast::if_stmt` | `(cond: Expr, then_blk: Expr, else_blk: Expr \| Int) Expr` | Constructs an `if` statement (`NK_IF`); pass `-1` or `null` (`Void`) for `else_blk` to omit the `else` branch. |
| `Ast::while_stmt` | `(cond: Expr, body: Expr) Expr` | Constructs a `while` loop (`while cond { ... }`, `NK_WHILE`). |
| `Ast::for_range` | `(var_name: String, lo: Expr, hi: Expr, body: Expr) Expr` | Constructs a range `for` loop (`for var_name in lo..hi { ... }`, `NK_FOR_EACH`). |
| `Ast::decl` | `(name: String, init: Expr) Expr` | Constructs an inferred variable declaration (`name := init;`, `NK_DECL`). |
| `Ast::assign` | `(target: Expr, value: Expr) Expr` | Constructs an assignment expression (`target = value`, `NK_ASSIGN`). |
| `Ast::ret` | `(value: Expr) Expr` | Constructs a `return` statement (`return value;`, `NK_RETURN`). |

`Ast::binary` accepts operator strings `"+"`, `"-"`, `"*"`, `"/"`, `"%"`, `"=="`, `"!="`, `">"`, `"<"`, `">="`, `"<="`, `"and"` (`"&&"`), `"or"` (`"||"`), `"&"`, `"|"`, `"^"`, `"<<"`, `">>"`, or an integer `OP_*` code. `Ast::unary` accepts `"-"` (negation), `"!"` (`"not"`), or `"~"`.

### `Ast::*` Inspectors

| Function | Signature | Description |
| --- | --- | --- |
| `Ast::kind` | `(node: Expr) Int` | Returns the integer node kind (`NK_*`, e.g. `1` = `Int`, `4` = `String`, `6` = `Ident`, `10` = `Unary`, `11` = `Binary`, `12` = `Call`, `15` = `Assign`, `16` = `Decl`, `17` = `If`, `22` = `Block`). |
| `Ast::line` | `(node: Expr) Int` | Returns the 1-based source line number of `node`. |
| `Ast::text` | `(node: Expr) String` | Returns the node's text payload (string literal contents, declaration name, or integer text). |
| `Ast::int_val` | `(node: Expr) Int` | Returns the integer value of an integer literal node. |
| `Ast::op` | `(node: Expr) Int` | Returns the integer operator code (`OP_*`: `1` = `+`, `2` = `-`, `3` = `*`, `4` = `/`, `5` = `==`, `6` = `!=`, `7` = `>`, `8` = `<`, `9` = `>=`, `10` = `<=`, `11` = `and`, `12` = `or`, `13` = `!`, `14` = unary `-`, `15` = `%`, `16`–`21` = bitwise `&`, `\|`, `^`, `<<`, `>>`, `~`). |
| `Ast::lhs` | `(node: Expr) Expr` | Returns the primary/left child (LHS of binary/assign, operand of unary, callee of call, `if` condition, or return value). |
| `Ast::rhs` | `(node: Expr) Expr` | Returns the secondary/right child (RHS of binary/assign, initializer of `decl`, or `then` branch of `if`). |
| `Ast::child_count` | `(node: Expr) Int` | Returns the number of entries in `children` (call arguments or block statements). |
| `Ast::child` | `(node: Expr, index: Int) Expr` | Returns the `index`-th child node. |

### Compile-Time Utilities (`Comptime::*`)

Inside `macro fn` bodies, the evaluator also provides:

- `Comptime::read_file(path: String) String` — Reads a file at compile time using a relative path within the source/project directory (absolute paths and `..` traversal escaping the directory are rejected).
- `Comptime::file_exists(path: String) Bool` — Tests whether a file exists at compile time (returns `false` for disallowed absolute or escaping `..` paths).
- `Comptime::error(msg: String)` — Emits a compile-time error at the macro invocation site.
- `Reflect::*` — Compile-time type reflection inside `macro fn`s (`Reflect::of[T]()`, `Reflect::field_count[T]()`, `Reflect::field_names[T]()`, `Reflect::field_name[T](i)`, `Reflect::field_type[T](i)`, `Reflect::field_tag[T](i)`, `Reflect::type_kind[T]()`, `Reflect::type_attrs[T]()`, `Reflect::enum_variants[T]()`, `Reflect::union_variants[T]()`). Target types can be passed via `[T]`, an `Expr` identifier, or a `String`.

### Example: Compile-Time Loop Unrolling

```she
macro fn unroll_add(target: Expr, count: Int, step: Int) Expr {
    stmts: [Expr] = [];
    for _ in 0..count {
        rhs := Ast::binary("+", target, Ast::int(step));
        stmts.append(Ast::assign(target, rhs));
    }
    return Ast::block(stmts);
}

fn main() {
    x := 0;
    #unroll_add(x, 4, 3);
    println(x); // 12
}
```

### Compile-Time Interpreter: Supported Subset and Limitations

`macro fn` bodies and compile-time directive expressions (`#if`, `#assert`, `#error`, `#warning`) run inside a dedicated tree-walking interpreter in the compiler rather than compiling to native code.

**Supported at compile time:**

- **Values**: `Int`, `Double`, `Bool`, `String`, `List` (`[T]`), `Expr` (AST nodes), and `Void` (`Char` and byte `u8` literals evaluate as integer values at compile time).
- **Operators**: arithmetic (`+`, `-`, `*`, `/`, `%`, unary `-`), compound assignment (`+=`, `-=`, `*=`, `/=`, `%=`, `&=`, `|=`, `^=`, `<<=`, `>>=`), bitwise (`&`, `|`, `^`, `<<`, `>>`, `~`), strict boolean logic (`and`, `or`, `!`), comparisons (`==`, `!=`, `<`, `<=`, `>`, `>=`), indexing (`xs[i]`, `s[i]`), and slicing (`xs[lo..hi]`, `s[lo..hi]`).
- **Control flow**: `if` / `else`, `while`, `for i in lo..hi`, `for x in list`, `for ch in str`, `break`, `continue`, `return`, and `match` (literal, wildcard `_`, identifier binding, `|` multi-patterns, and `if` guards).
- **Methods & built-ins**: `String` methods (`.length()`, `.contains()`, `.starts_with()`, `.ends_with()`, `.slice()`, `.trim()`, `.to_upper()`, `.to_lower()`, `.replace()`, `.split()`, `.index_of()`, `.repeat()`), `List` methods (`.length()`, `.append()`, `.pop()`, `.contains()`, `.join()`), `String::from_int`, `String::from_double`, `String::from_bool`, `print`, `println`, `Comptime::*`, `Ast::*`, `Reflect::*`, and recursive calls to other `macro fn`s.

**Current limitations:**

1. **Cannot call normal `fn`s or `std/*` functions**: Only built-ins and other `macro fn`s can be called at compile time; calling regular user or standard-library functions fails with `Unsupported comptime call`.
2. **No composite runtime types**: `struct`, `cstruct`, `enum`, `union`, tuples, `Map`, closures, `try`/`catch`, `??`/`?.`, `as` casts, and `defer` are not supported inside the compile-time evaluator.
3. **No type inference on arbitrary value `Expr` arguments**: Macros expand before their argument expressions are typechecked, so a `macro fn` cannot query the inferred type of an arbitrary value expression `Expr`. To inspect struct fields, attributes, or enum/union variants at compile time, pass the type explicitly via `Reflect::*` (e.g. `Reflect::of[Row]()` or `Reflect::field_names[ty]()`).
4. **Not hygienic**: Declarations emitted via `Ast::decl` are not automatically renamed; wrap generated temporaries inside `Ast::block(...)` or use a unique prefix to avoid colliding with caller variables.
5. **Single-node expansion**: A `macro fn` returns one `Expr` node (which can be an `Ast::block` of statements inside a function), and cannot splice multiple top-level `fn` or `struct` declarations directly.
6. **Lazy checking, iteration cap, recursion cap, & allocation cap**: `macro fn` bodies are not typechecked until invoked, `while` and `for` range/collection loops abort with a compile-time error if they exceed `100,000` iterations, recursive `macro fn` calls abort at a depth of `128`, and `String::repeat` / `.repeat()` is capped at `16 MiB` of output.
7. **Limited declaration AST builders**: `Ast::*` covers expressions and control-flow statements, not top-level `fn`, `struct`, `enum`, `union`, or `match` node construction.

## 11.3 Attributes (`@[...]`)

Declarations (structs, struct fields, functions) may carry compile-time metadata attributes written `@[key]` or `@[key = "value"]` (multiple attributes may be comma-separated inside a single `@[...]` list).

### Compiler-Recognized Attributes

| Attribute | Target | Effect |
| --- | --- | --- |
| `@[inline]` | `fn` | Emits LLVM `alwaysinline` on the compiled function. |
| `@[export]` | `fn` | Exports the function with an unmangled symbol name using `she`'s internal ABI (for `she`-to-`she` `--shared` hot reload via `Dl::call1`). |
| `@[export_c]` | `fn` | Exports the function with an unmangled symbol name using the true platform C ABI (C-ABI-safe types only, callable from C/Rust/Python or `Dl::call_c*`). |
| `@[link_name = "sym"]` | `extern fn` | Binds the declaration to external C symbol `sym`. |
| `@[unsafe]` | `fn` | Suppresses raw-pointer (`Ptr[T]`) safety warnings inside the function body. |
| `@[arithmetic]` | `distinct` | Opts a numeric `distinct` type into same-type arithmetic, ordering, and bitwise operators. |
| `@[default]` | `struct`, `cstruct` | Synthesizes zero/empty defaults for fields without an explicit `= ...` default (`0`, `false`, `""`, `null`, `[]`, tuples, arrays, and `@[default]` structs); fails at compile time if any field lacks a well-defined default. |
| `@[secret]` | `struct` / `cstruct` field | Keeps the field in debug formatting (`println`, `Fmt::debug`, `%v`), but redacts its value to `<redacted>`. |
| `@[debug_skip]` | `struct` / `cstruct` field | Omits the field completely from debug formatting (`println`, `Fmt::debug`, `%v`). |

User-defined attributes (such as `@[json]`, `@[json = "alias"]`, `@[json_skip]`, `@[serde]`, `@[serde_skip]`, `@[required]`, `@[env = "PORT"]`) are preserved in reflection metadata and inspected by the compiler and standard library.

## 11.4 Reflection (`std/reflect.she`)

`std/reflect.she` exposes compile-time type metadata across all `she` types:

- `Reflect::of[T]()` returns a `TypeMeta` containing `name`, `fields: [FieldMeta]` (for `struct`, `cstruct`, and tuples), and `.has_attr(k)` / `.attr(k)`.
- `Reflect::type_kind[T]()` returns the type's kind (`"struct"`, `"cstruct"`, `"enum"`, `"union"`, `"tuple"`, `"list"`, `"array"`, `"slice"`, `"ref"`, `"ptr"`, `"optional"`, `"distinct"`, `"interface"`, `"fn"`, `"primitive"`).
- `Reflect::elem_type[T]()` returns the inner/element type name for container, wrapper, and `distinct` types; `Reflect::array_len[T]()` returns `N` for `[T; N]`.
- `Reflect::get_*` and `Reflect::set_*` read and write typed struct fields by field index.
- `Reflect::enum_name(e)` and `Reflect::enum_variants[E]()` inspect enum values and variant lists.

```she
import "std/reflect.she";
import "std/fmt.she";

Config :: struct {
    @[json = "port_num", env = "PORT"]
    port: Int = 8080,
    @[json]
    host: String = "localhost",
}

Role :: enum { Admin, Member, Guest }

fn main() {
    meta := Reflect::of[Config]();
    for f in meta.fields {
        Fmt::printf("%s: %s (env=%s)\n", f.name, f.type_name, f.attr("env"));
    }
    println(Reflect::enum_name(Role::Admin)); // "Admin"
    println(Reflect::enum_variants[Role]());  // ["Admin", "Member", "Guest"]
}
```

## 11.5 Universal Debug Formatting (`@[secret]`, `@[debug_skip]`)

Every `she` value can be formatted in `she` syntax with zero opt-in via:

- `print(val)` / `println(val)`
- `Fmt::debug(val)` / `Fmt::pretty(val)` and `%v` / `%#v` in `Fmt::printf` / `Fmt::sprintf` (`std/fmt.she`)
- `Reflect::debug_str(val)` / `Reflect::pretty_str(val)` (`std/reflect.she`)

Field visibility and redaction are controlled per field:

- **`@[secret]`**: Keeps the field name visible and redacts its value to `<redacted>` (ideal for tokens, passwords, and API keys).
- **`@[debug_skip]`**: Omits the field completely from debug output (ideal for large buffers or noisy internal state).
- **Cycle safety**: Cyclic references are detected and rendered as `<cycle>`.

```she
import "std/fmt.she";

ApiClient :: struct {
    endpoint: String,
    @[secret]
    api_key: String,
    @[debug_skip]
    internal_cache: [Int],
}

fn main() {
    client := ApiClient{
        .endpoint = "https://api.example.com",
        .api_key = "sk-live-123",
        .internal_cache = [1, 2, 3],
    };
    println(client);               // ApiClient { .endpoint = "https://api.example.com", .api_key = <redacted> }
    Fmt::printf("%#v\n", client);  // pretty multi-line debug format
}
```

## 11.6 Opt-In JSON and Binary Serialization

Both `std/json.she` and `std/serde.she` follow the same **opt-in by default, opt-out with a struct attribute** convention:

- **Opt-in (default):** Only fields annotated with `@[json]` / `@[json = "alias"]` (for JSON) or `@[serde]` (for binary Serde) are serialized.
- **Opt-out:** Place `@[json]` or `@[serde]` on the struct itself to include all fields by default, and exclude individual fields with `@[json_skip]` or `@[serde_skip]`.

### JSON (`std/json.she`)

`Json::encode` / `Json::encode_pretty` serialize all JSON-representable `she` types (`Int`, `Double`, sized ints/floats, `Bool`, `String`, `Char`, `struct`, `cstruct`, `enum`, `union`, tuples, `[T]`, `[T; N]`, `Slice[T]`, `?T`, `Ref[T]`, `distinct`, and `Map[String, V]`). Attempting to serialize a non-JSON type (`Ptr[T]`, `fn`, `interface`, non-`String` `Map`, or concurrency primitives) emits a compile-time error unless the field is excluded with `@[json_skip]`.

```she
import "std/json.she";

c := Config{.port = 3000};
encoded := Json::encode_pretty(c);
restored := Config{};
restored = Json::decode(encoded, restored) catch err {
    println("Decode failed: " + err.message());
    Config{}
};
```

Dynamic JSON parsing is provided by `Json::parse(src)` and `Json::try_parse(src)` (both returning `Json ! Error`).

### Binary Serde (`std/serde.she`)

`std/serde.she` provides reflection-based recursive binary serialization (`Serde::to_bytes`, `Serde::to_hex`, `Serde::from_bytes`, `Serde::to_file`, `Serde::from_file`) using the same `@[serde]` / `@[serde_skip]` rules, as well as a manual streaming `Codec` reader/writer.

```she
import "std/serde.she";

@[serde]
Player :: struct {
    name: String,
    score: Int,
    @[serde_skip]
    session_token: String = "",
}

p := Player{.name = "Ada", .score = 9900, .session_token = "tmp"};
bytes := Serde::to_bytes(p);
restored := Player{.name = "", .score = 0};
restored = Serde::from_bytes(bytes, restored) catch err {
    println("Decode failed: " + err.message());
    Player{.name = "", .score = 0}
};
```

---

Previous: [Chapter 10 — Concurrency and Parallelism](10-concurrency.md) | Next: [Chapter 12 — C Interoperability, Unsafe Pointers, and Tooling](12-ffi-unsafe-and-tooling.md)
