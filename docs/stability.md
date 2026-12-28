# `she` Language & Standard Library Stability Guarantees

This document defines the stability contract for the **`she`** programming language, compiler CLI, C FFI ABI, and standard library (`std/*`), building on the `0.1` feature freeze on the road to **`1.0`**.

---

## 1. Versioning Policy

`she` follows Semantic Versioning (`MAJOR.MINOR.PATCH`):

- **Feature Freeze Baseline (`0.1`+)**: The core `0.1` language syntax and semantics are frozen. Additions before `1.0` are strictly additive (such as `@[export_c]` and `Dl::call_c0..c4` for C FFI completeness) and documented in `docs/roadmap.md`.
- **Major (`1.x` → `2.0`)**: Breaking changes to syntax, type-checking rules, C FFI ABI, or public `std/*` signatures require a major version bump.
- **Minor (`1.0` → `1.1`)**: Backwards-compatible additions to `std/*`, diagnostics, tooling (`shec`, `she-lsp`), or opt-in attributes.
- **Patch (`1.0.0` → `1.0.1`)**: Bug fixes, performance improvements, and diagnostic/documentation refinements.

---

## 2. Syntax & Grammar Stability

The following syntactic constructs are **stable** and will not break across `1.x`:

- **Declarations**: `fn`, `private fn`, `extern fn`, `macro fn`, `struct`, `cstruct`, `union`, `enum`, `distinct`, `interface`, `type` aliases, `const` bindings, `:=` / `:` variable declarations, `import "..."`, and `using Namespace;` / `using Namespace::{ ... };`.
- **Control Flow**: `if` / `else`, `if x := expr`, `while`, `while x := expr`, `for` (`in` ranges `a..b` / `a..=b`, collections, indexed `for i, v in xs`), `match` (literals, ranges, `union` destructuring, `struct`/`cstruct` patterns, guards `if`), labeled `break` / `continue`, `defer`, `return`, `try`, `catch`, `??`, `?.`.
- **Expressions & Types**: Fixed arrays `[T; N]`, dynamic lists `[T]`, `Map[K, V]`, `Ref[T]`, `Slice[T]`, `Ptr[T]`, tuples `(A, B)`, closures `fn(...) R { ... }`, `?T`, `T ! E`, postfix `const` qualifiers, and `as` casts.
- **Compile-Time & Attributes**: `#if`, `#assert`, `#size_of`, `#align_of`, `#offset_of`, `#type_name`, `#os`, `#arch`, `#is_debug`, `#env`, `#env_or`, `#embed`, `#embed_bytes`, `#file`, `#line`, `#col`, `#func`, `#error`, `#warning`, and `@[...]` declaration attributes.
- **Canonical Formatting (`shec fmt`)**: `shec fmt` output is deterministic and idempotent. Minor whitespace refinements may occur only when new constructs are added.

---

## 3. Semantics & Memory Model Stability

- **Value vs. Reference Semantics**:
  - `struct`, `[T]`, `Map[K, V]`, `String`, `union`, and closures are garbage-collected reference/managed values.
  - `cstruct`, `[T; N]`, tuples, `enum`, and scalar primitives (`Int`, `Double`, `Bool`, `f32`, `i8..u64`, `Char`) have value semantics.
  - `Ref[T]` provides explicit heap indirection; `Slice[T]` provides zero-copy mutable views over `[T]` and `[T; N]`.
- **Error Handling & Optionals**:
  - No hidden unwinding exceptions exist. Recoverable failures use `?T` and `T ! E` (`try`, `catch`, `??`, `?.`).
  - Out-of-bounds `[T]` / `Slice[T]` indexing and failed `assert` abort deterministically.
- **Type System**:
  - `distinct` types do not implicitly convert to/from their underlying type (`as` is required; arithmetic requires `@[arithmetic]`).
  - Interfaces are structural with explicit `Self` object-safety checks.
  - `private fn` and module-private globals are scoped to their defining file and hidden from importers, `she-lsp` completions, and `docs/api/`.
- **Garbage Collector**:
  - Stop-the-world mark-and-sweep GC with multi-threaded safepoint coordination. Destructors/finalizers are not guaranteed; deterministic cleanup uses `defer`.

---

## 4. C FFI ABI Guarantees

### 4.1 Scalar & Pointer Type Mapping

| `she` Type | C Type (`<stdint.h>` / `<stdbool.h>`) | Size (64-bit) | Alignment |
| --- | --- | --- | --- |
| `Int` | `int64_t` | 8 | 8 |
| `u64` | `uint64_t` | 8 | 8 |
| `i32` | `int32_t` | 4 | 4 |
| `u32` | `uint32_t` | 4 | 4 |
| `i16` | `int16_t` | 2 | 2 |
| `u16` | `uint16_t` | 2 | 2 |
| `i8` | `int8_t` | 1 | 1 |
| `u8` | `uint8_t` | 1 | 1 |
| `Bool` | `bool` (`_Bool`) | 1 | 1 |
| `f32` | `float` | 4 | 4 |
| `Double` | `double` | 8 | 8 |
| `Char` | `uint32_t` / `int32_t` (UTF-32 codepoint) | 4 | 4 |
| `enum` | `int64_t` | 8 | 8 |
| `Ptr[T]` | `T *` (`void *` for opaque) | 8 | 8 |

`distinct` types wrapping any of the above share the exact ABI representation of their base type.

### 4.2 `cstruct` Layout & Value ABI

- Fields are laid out in declaration order using standard C struct alignment and tail padding (`#size_of`, `#align_of`, `#offset_of` match the host C compiler).
- Fixed-size arrays `[T; N]` inside a `cstruct` are laid out inline as `T[N]`.
- **By-value passing/returning**:
  - Guaranteed across **SysV x86-64 (Linux/macOS)** and **ARM64 (macOS/Linux)** for `cstruct`s up to 16 bytes (including homogeneous `f32`/`Double` aggregates up to 4 fields) and via `sret` / indirect pointer for `> 16` bytes.
  - On **Windows x64**, by-value `cstruct` passing is guaranteed up to **8 bytes**; for larger structs passed across a Win64 C boundary, prefer `Ptr[MyCStruct]`.

### 4.3 `extern fn` (Calling C from `she`)

- `extern fn` uses the platform C ABI with no hidden `she` closure environment parameter.
- `@[link_name = "c_symbol"]` binds a `she` identifier to an exact C symbol name.
- `String` parameters are automatically unwrapped to `const char *` (borrowed for the duration of the C call; C must not retain the pointer after returning).
- `String` return values from `extern fn` are copied into a GC-managed `she` `String` via `strlen` + `she_str_from_cstr`.

### 4.4 `@[export]` vs. `@[export_c]` (Calling `she` from Outside)

`she` provides two distinct export attributes for `--shared` dynamic libraries:

| Attribute | Calling Convention | Allowed Types | Intended Caller |
| --- | --- | --- | --- |
| **`@[export]`** | `she` internal ABI (includes hidden leading `ptr %env`, `she` GC types) | All `she` types (`struct`, `[T]`, `String`, primitives, etc.) | **`she`-to-`she` hot reload** (`Dl::open`, `Dl::sym`, `Dl::call1`) sharing the host runtime & GC |
| **`@[export_c]`** | **True platform C ABI** (no hidden `%env`, `cstruct` ABI lowering, unmangled symbol) | C-ABI-safe types only: primitives, `Ptr[T]`, `enum`, `distinct` of C-ABI types, `cstruct`, and `Void` return | **C, C++, Rust, Python `ctypes`, or `Dl::call_c0..c4`** |

- `@[export_c]` rejects GC-managed types (`String`, `struct`, `[T]`, `Map`, `Ref[T]`, `Slice[T]`, `union`, `?T`, `T ! E`, `fn(...)`) at compile time so foreign callers cannot pass raw C pointers as GC objects or trigger unrooted collection.
- To exchange strings with C in `@[export_c]` functions, use `Ptr[u8]` (and `Ptr::from_cstr` / `String::from_cstr` on the `she` side).

### 4.5 Raw Pointers & GC Safety

- `Ptr[T]` is untraced by the GC. Operations on `Ptr[T]` outside `@[unsafe]` functions emit a compiler warning.
- Foreign C code must **never** store GC-managed `she` pointers (`struct`, `String`, `[T]`) in C globals or `malloc`'d buffers across allocations. Use `Ptr::alloc` / `Ptr::free` for C-owned memory.

---

## 5. Standard Library (`std/*`) Stability Guarantees

- All public symbols documented in `docs/api/` (excluding internal runtime `extern fn` helpers) are part of the stable `std/*` surface:
  - Core & Collections: `std/str.she`, `std/fmt.she`, `std/list.she`, `std/map.she`, `std/set.she`, `std/deque.she`, `std/heap.she`, `std/sort.she`, `std/math.she`, `std/rand.she`, `std/encoding.she`, `std/compress.she`, `std/error.she`, `std/testing.she`.
  - Systems & I/O: `std/fs.she`, `std/os.she`, `std/io.she`, `std/path.she`, `std/time.she`, `std/cli.she`, `std/log.she`, `std/dl.she`, `std/build.she`, `std/sqlite.she`.
  - Concurrency & Networking: `std/task.she`, `std/net.she`, `std/http.she`, `std/ws.she`, `std/pulse.she`, `std/crypto.she`.
  - Data & Reflection: `std/json.she`, `std/serde.she`, `std/toml.she`, `std/csv.she`, `std/xml.she`, `std/template.she`, `std/regex.she`, `std/reflect.she`.
  - Graphics & Math: `std/vec.she`, `std/mat.she`, `std/color.she`, `std/tween.she`, `std/raylib.she`.
- **Method & Collection Conventions**:
  - `.length()` and `.is_empty()` are standardized across `[T]`, `Map[K, V]`, `String`, and `StringBuilder`, and `.clear()` is standardized across mutable collections/builders (`[T]`, `Map[K, V]`, `Set[T]`, `StringBuilder`).
  - Existing public function signatures, struct field names, and error return shapes (`?T`, `T ! Error`) will not change incompatibly within `1.x`.

---

## 6. Explicitly Unstable / Internal Surfaces

The following are **implementation details** and carry no stability guarantee:

- Internal LLVM IR symbol mangling (`she_fn_*`, `she_g_*`, vtable/wrapper names).
- Internal C runtime structs (`SheString`, `SheList`, `SheMap`, GC object headers) and `runtime/she_runtime.h` symbols not exposed through `std/*`.
- `.she-cache/` directory structure and object cache format.
- Exact text formatting of compiler error/warning messages (human-readable diagnostics may improve in any release).
