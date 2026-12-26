# `she` Roadmap to 1.0

This roadmap tracks what is already built and the remaining milestones on the path to a stable **1.0** release.

---

## Completed Foundations

- **Self-Hosted Compiler (`selfhost/*.she`)**: Lexer, parser, type checker, comptime/macros, and LLVM IR codegen with fixed-point bootstrap verification (`stage-2 == stage-3`).
- **Core Type System**:
  - Value-semantic fixed-size arrays (`[T; N]`), dynamic lists (`[T]`), `Ref[T]` heap boxes, `Slice[T]` zero-copy mutable views, and `Ptr[T]` raw pointers (with `@[unsafe]` warnings, `@[inline]`, and `@[link_name]`).
  - Generics with interface bounds (`[T: A + B]`), structural interfaces (with strict `Self` object safety), `distinct` nominal types (`@[arithmetic]`), `union` sum types, `enum`, `struct`, `cstruct`, tuples, closures, and `defer`.
  - Optionals (`?T`, `??`, `?.`), typed error propagation (`T ! Error`, `try`, `catch`), postfix `const` qualifiers, and module-private functions (`private fn` with per-module mangling and doc/LSP hiding).
  - Compile-time directives (`#if`, `#assert`, `#size_of`, `#align_of`, `#offset_of`, `#type_name`, `#os`, `#arch`, `#is_debug`, `#env`, `#env_or`, `#embed`, `#embed_bytes`, `#file`, `#line`, `#col`, `#func`, `#error`, `#warning`), AST macros (`macro fn`) with compile-time `Reflect::*` and `--emit-macros`, and opt-in `@[default]` struct defaults.
  - Native hot-reloading (`--shared`, `@[export]`, `std/dl.she`).
- **Fast Builds, Debugging & Tooling**:
  - Parallel 8-way `.ll` → `.o` compilation (`posix_spawn` / `CreateProcess`), content-hashed `.o` incremental build cache (`.she-cache/obj/`), and transitive import mtime tracking.
  - Pure-`she` build system (`std/build.she`) with cross-platform target/cleanup abstractions and parallel `shec test`.
  - Canonical formatter (`shec fmt`, shared with `she-lsp` via `selfhost/fmt.she`).
  - Language server (`build/she-lsp` with in-process diagnostics, formatting, auto-imports, workspace rename, hover docs, signature help, references, folding), VS Code extension (`vscode-she`), full DWARF debug info (`-g`), and searchable API docs & Language Book (`tools/docgen.she`).
- **Standard Library & Verification**:
  - 42 stdlib modules (1007 public symbols) covering matrices/vectors (`std/mat.she`, `std/vec.she`), fibers, channels, OS threads, HTTP/HTTPS/WebSockets/WSS (native TLS via `libssl`), `Pulse` web framework (`std/pulse.she`), opt-in JSON/Serde, async `Logger` (`std/log.she`), regex, reflection, dynamic loading (`std/dl.she`), and Raylib bindings.
  - 319+ compiler, stdlib, interaction, and fuzz tests (`test/run_tests.sh`) with fixed-point bootstrap verification.
- **0.1 Release & 0.2 Development**: The `0.1.0` Language Book & API docs are frozen (`docs/api/0.1.0/`); `0.2.0` adds `--emit-macros`, compile-time `Reflect::*` in macros, `@[default]`, and `--static` musl Linux builds.
- **Cross-Platform CI/CD & Releases**: GitHub Actions CI across macOS, Linux (x64 glibc clang + musl static), and Windows (x64 Ninja + clang) with bootstrap verification, ASan/UBSan smoke tests, and automated GitHub Release uploads on passing CI (`latest`) and `v*` tags.

---

## Planned for 1.0

- [x] **Cross-Platform CI Matrix**: Automated build + `cmake --build build --target bootstrap` + `cmake --build build --target test` on macOS, Linux (x64 glibc + `--static` musl), and Windows (x64).
- [x] **Expanded Fuzzing & Stress Testing**: Multi-threaded GC stress tests (`test/gc_multithread_stress.she`, `test/conc_78_gc_under_threads.she`) and deeper generics/slice/optional fuzzing (`test/generics_slice_opt_fuzz.she`, `test/n7_core_features_fuzz.she`).
- [ ] **Language & Stdlib Stability Guarantees**: Documented stability guarantees for syntax, semantics, C FFI ABI, and `std/*` APIs (building on the `0.1` freeze).
- [ ] **Package Management**: Lightweight dependency resolution (path/git/registry) integrated into `std/build.she`.
- [x] **Interactive Docs & Language Guide**: Complete Language Book (`docs/book/`), searchable API Reference (`docs/api/index.html` via `cmake --build build --target docs`), versioned snapshots (`0.1.0` / `0.2.0`), and GitHub Pages hosting (`docs/index.html`).
- [ ] **WebAssembly & Emscripten Target (`--target=emscripten` / WASI)**: 32-bit/64-bit Wasm LLVM codegen, Wasm-safe GC root scanning, and browser builds (including Raylib/WebGL demos and an in-browser playground).
- [x] **Official Release Binaries**: Prebuilt `shec`, `she-lsp`, and `libshe_runtime` archives for macOS, Linux (glibc + musl static), and Windows uploaded automatically to GitHub Releases.
