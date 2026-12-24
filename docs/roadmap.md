# `she` Roadmap to 1.0

This roadmap tracks the milestones from the current self-hosted compiler to a stable **1.0** release.

---

## Completed Foundations

- **Self-Hosted Compiler (`selfhost/*.she`)**: Lexer, parser, type checker, comptime/macros, and LLVM IR codegen with fixed-point bootstrap verification (`stage-2 == stage-3`).
- **Core Type System**:
  - Value-semantic fixed-size arrays (`[T; N]`), dynamic lists (`[T]`), `Ref[T]` heap boxes, and `Slice[T]` zero-copy mutable views.
  - Generics with interface bounds (`[T: A + B]`), structural interfaces, `union` sum types, `enum`, `struct`, `cstruct`, tuples, closures, and `defer`.
  - Optionals (`?T`, `??`, `?.`), typed error propagation (`! E`, `try`, `catch`), and module-private functions (`fn helper_()` with per-module mangling and doc/LSP hiding).
- **Fast Builds & Tooling**:
  - Parallel 8-way `.ll` → `.o` compilation (`posix_spawn` / `CreateProcess`) and live Braille progress + phase timing bar.
  - Pure-`she` build system (`std/build.she`) with cross-platform target/cleanup abstractions and parallel `shec test`.
  - Language server (`build/she-lsp`), VS Code extension (`vscode-she`), and searchable API docs (`tools/docgen.she`).
- **Standard Library & Verification**:
  - 26 stdlib modules (651 public symbols) covering fibers, channels, OS threads, HTTP/WebSockets, opt-in JSON/Serde, regex, reflection, and Raylib bindings.
  - 246 regression/interaction tests + 600-program type-system fuzzer.

---

## 0.9 — Polish, Tooling & Portability

- [ ] **Incremental Build Cache**: Content-hashed `.o` module caching in `shec` and transitive import mtime tracking for `.she-cache/build_bin`.
- [ ] **Code Formatter (`shec fmt`)**: Canonical formatting for `.she` source files and `she-lsp` formatting integration.
- [ ] **LSP Enhancements**: Auto-import suggestions, rename symbol across workspace, and richer hover docs for stdlib/user types.
- [ ] **Cross-Platform CI Matrix**: Automated build + `make bootstrap` + `make test` on macOS (arm64), Linux (x64/arm64, glibc + optional `--static` musl), and Windows (x64).
- [ ] **Expanded Fuzzing & Stress Testing**: Multi-threaded GC stress tests and deeper generics/slice/optional fuzzing.

---

## 1.0 — Stability & Ecosystem

- [ ] **Language & Stdlib Freeze**: Documented stability guarantees for syntax, semantics, C FFI ABI, and `std/*` APIs.
- [ ] **Package Management**: Lightweight dependency resolution (path/git/registry) integrated into `std/build.she`.
- [ ] **Interactive Docs & Language Guide**: Complete Language Tour & Cookbook alongside the API Reference (`shec doc` + hosted web docs).
- [ ] **Official Release Binaries**: Prebuilt `shec`, `she-lsp`, and `libshe_runtime` archives for macOS, Linux, and Windows.
