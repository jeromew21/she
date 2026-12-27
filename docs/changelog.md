# Release Notes

User-facing changes, breaking updates, new features, and tooling improvements across `she` releases.

---

## v0.2.0

### Breaking Changes from 0.1

#### Standard Library API Standardization
- **`std/vec.she`**: `Vec2` and `Vec3` are now value `cstruct` types (matching `Vec4` and `Mat2`/`Mat3`/`Mat4`) instead of heap-allocated reference `struct` types.
- **`std/json.she`**:
  - `Json::parse(src)` now returns `Json ! Error` (instead of silently returning `Json::Null` on invalid JSON).
  - `Json::decode(src, target)` now returns `Void ! Error`.
  - `Json::to_obj` / `JsonValue::to_obj` now return `Map[String, Json] ! Error`.
- **`std/toml.she`**: `TomlValue` accessors (`as_str`, `as_int`, `as_double`, `as_bool`, `as_arr`, `as_table`) now return `?T` instead of sentinel default values.
- **`std/serde.she`**: `Serde::from_bytes`, `Serde::from_hex`, and `Codec::reader_hex` now return `T ! Error`.
- **`std/cli.she`**: `FlagSet::parse` now returns `Void ! Error`, and `Cli::bind` / `Cli::bind_args` return `Error` on unsupported struct field types.
- **`std/str.she`**: `Int::parse` now returns `Int ! Error` on signed 64-bit integer overflow (not just non-numeric input).
- **`std/http.she`, `std/ws.she`, `std/net.she`**:
  - `Http::get`, `Http::post`, `Http::request`, `HttpClient::request`, `HttpServer::listen`, `HttpServer::listen_addr`, `WsServer::listen`, `WsServer::listen_addr`, `WsConn::send`, `WsConn::recv`, and `UdpSocket::recv` now return `T ! Error` instead of panicking or returning sentinel values.
  - `HttpClient` retries idempotent `GET` and `HEAD` requests only (no automatic retry on `POST`/`PUT`/`DELETE`).
  - `http_parse_response` strictly validates `HTTP/1.x` status lines.
- **`std/io.she`, `std/sqlite.she`**:
  - `File::flush` and `SqliteDb::exec` / `SqliteStmt::bind_*` now return `Void ! Error`.
  - `BufferedWriter::flush` clears its internal buffer only after a successful write.
- **`std/encoding.she`, `std/compress.she`**:
  - `Base64` decoding strictly rejects invalid padding and non-zero trailing bits.
  - `Deflate` validates `NLEN` in uncompressed blocks and `Gzip` validates `ISIZE`.

#### Language & Compiler Checks
- **`const` soundness**: Enforced `const` propagation across `[T] const` variable aliasing, `.as_slice()` / `.view()` on `const` lists, `if q := o` optional unwrapping on `?T const`, `Ref::new`, list/array/tuple literals, and `return` statements. Code that previously dropped `const` through those paths is now a compile-time error.
- **Unused local variables**: Non-`_` unused local variables now emit compiler warnings (and are tagged `Unnecessary` in `she-lsp`). The `_` placeholder variable and parameters can be redefined freely.
- **Attribute validation**: Invalid `@[link_name]` identifiers and `@[default]` structs with non-defaultable fields are now rejected at compile time.

---

### New Features & Language Additions

- **Metaprogramming & Reflection**:
  - Added `--emit-macros` CLI flag on `shec build` to print macro-expanded ASTs.
  - Added compile-time `Reflect::*` support (including `Reflect::field_names[T]()`) inside `macro fn` functions.
  - Added opt-in `@[default]` attribute on `struct` declarations for default field initialization.
  - Added universal debug formatting (`Reflect::debug_str`, `Reflect::pretty_str`, `@[secret]`, `@[debug_skip]`).
- **C Interoperability & Builds**:
  - Added `@[export_c]` for exporting functions with the C ABI.
  - Added `Dl::call_c0`..`Dl::call_c4` in `std/dl.she` for calling C ABI functions from dynamically loaded libraries.
  - Added `--static` musl Linux static binary support (`-DSHE_MUSL=ON`) and automatic `lld` (`-fuse-ld=lld`) detection on Linux Clang builds.
- **Standard Library Additions**:
  - `std/str.she`, `std/list.she`, `std/map.she`, `std/set.she`, `std/deque.she`, `std/heap.she`: Standardized `.length()` and `.len()` aliases, `.is_empty()`, `.clear()`, and `Map::values()`.
  - `std/cli.she`: Added `Cli::bind_args(args)` and `-flag=value` syntax support.
  - `std/toml.she`: Added multi-line arrays/strings and `is_null()`.
  - `std/regex.she`: Added `Regex::glob_match`.
  - `std/math.she`: Added `Math::sign_f` and `pow(b, exp)` returning `0` for negative integer exponents.
  - `std/fmt.she`: Added `%s` precision truncation (`%.Ns`) and long float format specifiers.
  - `std/fs.she`: Added streaming fallback in `Fs::read_file` and `Fs::read_bytes` for non-seekable streams (pipes, `/proc`).
  - `std/pulse.she`: Returns `PulseError::bad_request` on invalid `Int` route/query parameters and accepts `0` for `@[required]` numeric fields.

---

### Compiler, Diagnostics, Runtime & Tooling

- **Diagnostics**:
  - Extended `diag_type_name` to all compound and generic types (tuples, `Ref`, `Slice`, `Ptr`, `?T`, `T ! E`, lists/arrays, and generic structs/unions).
  - Fixed source spans for struct literals, union matches, closures, tuples, ranges, `#embed`, multi-line underlines, and UTF-8 display-width carets; pointed macro-expansion errors to the call site with expansion notes.
  - Added actionable `note:` and `help:` hints for type redefinition, unresolved generic parameters, interface method mismatches, `distinct` arithmetic, and `match` exhaustiveness.
- **Codegen & Runtime**:
  - Fixed interface vtable generation for generic structs with generic methods and compound types (`[T]`, tuples).
  - Added 1/2/4-byte fast paths for `[T]` lists and hardened list capacity overflow checks, atomic ASCII table initialization, GC string allocation sizes, and Linux C11 `realpath()` header visibility.
- **LSP & Editor (`she-lsp`, `vscode-she`)**:
  - Fixed JSON-RPC `Content-Length` framing, UTF-16 ↔ UTF-8 position/range mapping, incremental `didChange`, `didClose` eviction, URI normalization, unused-variable `Unnecessary` tags with rename-to-`_` quickfix, and VS Code TextMate union payload highlighting.
- **Documentation**:
  - Added interactive searchable API & Language Book UI (`docs/api/index.html`) with version selector, GitHub Pages root (`docs/index.html`), and first-class [Stability Guarantees](stability.md) and [Roadmap to 1.0](roadmap.md) pages.
