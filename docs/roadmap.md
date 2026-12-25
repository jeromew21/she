# `she` Roadmap to 1.0

This roadmap tracks the milestones from the current self-hosted compiler to a stable **1.0** release.

---

## Completed Foundations

- **Self-Hosted Compiler (`selfhost/*.she`)**: Lexer, parser, type checker, comptime/macros, and LLVM IR codegen with fixed-point bootstrap verification (`stage-2 == stage-3`).
- **Core Type System**:
  - Value-semantic fixed-size arrays (`[T; N]`), dynamic lists (`[T]`), `Ref[T]` heap boxes, `Slice[T]` zero-copy mutable views, and `Ptr[T]` raw pointers (with `@[unsafe]` warnings, `@[inline]`, and `@[link_name]`).
  - Generics with interface bounds (`[T: A + B]`), structural interfaces, `Self` type, `union` sum types, `enum`, `struct`, `cstruct`, tuples, closures, and `defer`.
  - Optionals (`?T`, `??`, `?.`), typed error propagation (`T ! Error`, `try`, `catch`), and module-private functions (`private fn helper()` with per-module mangling and doc/LSP hiding).
  - Native hot-reloading (`--shared`, `@[export]`, `std/dl.she`).
- **Fast Builds & Tooling**:
  - Parallel 8-way `.ll` → `.o` compilation (`posix_spawn` / `CreateProcess`) and live Braille progress + phase timing bar.
  - Pure-`she` build system (`std/build.she`) with cross-platform target/cleanup abstractions and parallel `shec test`.
  - Language server (`build/she-lsp`), VS Code extension (`vscode-she`), and searchable API docs (`tools/docgen.she` with GitHub source links).
- **Standard Library & Verification**:
  - 28 stdlib modules (706 public symbols) covering fibers, channels, OS threads, HTTP/WebSockets, `Pulse` web framework (`std/pulse.she`), opt-in JSON/Serde, async `Logger` (`std/log.she`), regex, reflection, dynamic loading (`std/dl.she`), and Raylib bindings.
  - 252 regression/interaction tests + compiler, `match`, malformed-input, and stdlib security fuzzing.

---

## 0.9 — Polish, Tooling & Portability

- [x] **Incremental Build Cache**: Content-hashed `.o` module caching in `shec` (`.she-cache/obj/<hash>.o`) and transitive import mtime tracking for `.she-cache/build_bin`.
- [x] **LSP Canonical Formatting**: Canonical formatting for `.she` source files in `she-lsp` (`textDocument/formatting` with import sorting/deduplication and indentation normalization).
- [x] **LSP Enhancements**: Auto-import suggestions (stdlib & workspace symbols), workspace-wide symbol rename, richer hover docs (members & defining module), signature help, references, document highlights, workspace symbols, and folding ranges.
- [x] **CLI Formatter (`shec fmt`)**: Standalone `shec fmt` subcommand (`--check`, `--stdout`, file/directory targets) sharing the canonical formatter (`selfhost/fmt.she`) with `she-lsp`.
- [x] **In-Process LSP Diagnostics**: Fast in-memory lexing/parsing/typechecking in `she-lsp` without spawning `shec` per edit.
- [x] **TLS / HTTPS & WSS (`std/http.she`, `std/ws.she`)**: Native TLS client support (`https://` and `wss://`) via dynamically loaded `libssl`.
- [x] **Full DWARF Debug Info (`-g`)**: Local variable, parameter, and struct type debug metadata for `lldb`/`gdb` alongside line tables.
- [ ] **Cross-Platform CI Matrix**: Automated build + `make bootstrap` + `make test` on macOS (arm64), Linux (x64/arm64, glibc + optional `--static` musl), and Windows (x64).
- [ ] **Expanded Fuzzing & Stress Testing**: Multi-threaded GC stress tests and deeper generics/slice/optional fuzzing.

---

## 1.0 — Stability & Ecosystem

- [ ] **Language & Stdlib Freeze**: Documented stability guarantees for syntax, semantics, C FFI ABI, and `std/*` APIs.
- [ ] **Package Management**: Lightweight dependency resolution (path/git/registry) integrated into `std/build.she`.
- [ ] **Interactive Docs & Language Guide**: Complete Language Tour & Cookbook alongside the API Reference (`shec doc` + hosted web docs).
- [ ] **Official Release Binaries**: Prebuilt `shec`, `she-lsp`, and `libshe_runtime` archives for macOS, Linux, and Windows.
