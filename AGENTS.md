# `she` — Project Philosophy & Engineering Chores

This file defines the design philosophy, build conventions, and maintenance checklist for the `she` programming language repository. Always follow these rules when making changes.

---

## 1. Language Philosophy

- **Explicit, clean, and human readable.** Prefer a small set of orthogonal, obvious constructs over clever syntax sugar or hidden magic.
- **Pragmatic systems-adjacent ergonomics.** Statically typed, garbage-collected, native LLVM compilation with a small pure-C runtime (`runtime/she_runtime.c`).
  - Value semantics for `struct` and `[T; N]`, explicit heap indirection (`Ref[T]`), zero-copy mutable views (`Slice[T]`), and explicit unsafe FFI (`cstruct`, `Ptr[T]`, `@[unsafe]`).
  - Explicit error handling (`?T`, `T ! E`, `try`, `catch`, `??`, `?.`) — no hidden exceptions.
- **Friendly, actionable diagnostics.** Every compiler error should point to the exact span with a clear message, a secondary `note:` span when another declaration is involved, and a concrete `help:` suggestion for common misuse.
- **0.1 Feature Freeze.** The `0.1` language feature set is frozen. Focus on correctness, compiler/runtime stability, diagnostics, tooling, stdlib quality, and docs. Do not add new language syntax or features unless explicitly asked; record future ideas in `docs/post-0.1-features.md`.

### Features Not to Suggest
- **String interpolation / format strings** (e.g., `f"..."`, `"${x}"`) — intentionally excluded as noisy/ugly. Use `Fmt::sprintf` (`std/fmt.she`), `StringBuilder`, or explicit `+` concatenation.
- **Hidden exceptions** (`throw`/`try` stack unwinding) — use explicit `?T`, `T ! E`, `try`, `catch`, `??`, `?.`.
- **Bloated global namespace** — keep globals limited to `print`, `println`, `exit`, and `assert`; put everything else in `std/`.

---

## 2. Build System & Environment

- **CMake is the single source of truth** (`CMakeLists.txt`). Do not add a `Makefile` or parallel build scripts.
- **Build directory is `build/`.** The user's `PATH` points directly to `build/` (`build/shec` and `build/she-lsp`).
- **Do not run `cmake --install`** unless explicitly requested (keep `install(...)` rules in `CMakeLists.txt`, but leave them unused for now).

Standard commands:

```sh
cmake -B build                          # Configure (when CMakeLists.txt changes or fresh checkout)
cmake --build build                     # Build libshe_runtime.a, build/shec, build/she-lsp
cmake --build build --target bootstrap  # Verify Stage 2 == Stage 3 fixed-point LLVM IR
cmake --build build --target test       # Run full compiler & stdlib test suite
cmake --build build --target docs       # Regenerate docs/api/ from std/ and docs/book/
```

---

## 3. Required Chores When Making Changes

### Compiler (`selfhost/*.she`) or Runtime (`runtime/*`)
1. **Rebuild**: `cmake --build build`.
2. **Bootstrap verification**: Run `cmake --build build --target bootstrap` to confirm Stage 2 == Stage 3 IR equivalence.
3. **Bootstrap seed (`bootstrap/shec.ll`)**: Remember that Stage 1 builds `selfhost/*.she` using `bootstrap/shec.ll`. Never use a brand-new language feature inside `selfhost/` before updating `bootstrap/shec.ll` (and only update `bootstrap/shec.ll` intentionally when advancing the seed).
4. **Diagnostics**: Add clear, friendly error messages (and `help:` / `note:` hints) for invalid syntax or type misuse.
5. **Formatter**: If syntax changes, update `selfhost/fmt.she` so `shec fmt` handles it cleanly.

### LSP & Editor Tooling (`lsp/`, `vscode-she/`)
1. If you change syntax, tokens, diagnostics, or semantics, update `lsp/she_lsp.she` (diagnostics, hover, completions, quick-fixes, formatting) and verify `build/she-lsp` builds cleanly.
2. If you add or rename keywords/operators, update `vscode-she/` syntax highlighting grammars.

### Standard Library (`std/*.she`) & Documentation (`README.md`, `docs/`)
1. When changing public `std/` APIs or Language Book chapters (`docs/book/*.md`), regenerate the docs:
   ```sh
   cmake --build build --target docs
   ```
2. Keep `README.md` and `docs/book/` accurate whenever CLI flags, build commands, or language behavior change.
3. **Version bumps**: Keep version strings in sync across `selfhost/shec.she` (`SHEC_VERSION`), `lsp/she_lsp.she` (`serverInfo.version`), `tools/docgen.she` (`DOCS_VERSION` and `DOCS_VERSIONS_CSV` for the frontend version selector), and `vscode-she/package.json` (`version`), then regenerate docs via `cmake --build build --target docs`.

### Testing & Committing
1. Add targeted regression tests in `test/` for every bug fix or behavior change (including negative/error-message tests where appropriate).
2. Run the full suite via `cmake --build build --target test` and confirm **0 failures** before finishing.
3. **Keep commits clean**: Never stage or delete untracked personal scratch files (such as `examples/playground.she`) or build artifacts (`build/`, `.she-cache/`).
4. Keep commit messages detailed.

---

## 4. Benchmarking & Performance Testing

> Benchmarks are run on-demand or before cutting a new minor release (e.g., `0.1`, `0.2`), rather than on every commit.

### 1. Cross-Language Runtime Benchmarks (Max Optimization)
Measure full process wall-clock time as the **median of 5 runs after 1 warmup run** across all 5 toolchains at maximum release optimization:

- **`she`**: `shec build -O3` (LLVM + ThinLTO)
- **C++**: `clang++ -O3`
- **Rust**: `rustc -C opt-level=3 -C lto=thin`
- **Go**: `go build`
- **Java**: `javac` + `java` (includes JVM startup & JIT warmup)

#### Standard Workloads
1. **`fib(45)`** — recursive scalar compute
2. **`sieve(10,000,000 × 200)`** — Sieve of Eratosthenes (both `[Bool]` and `Ptr[u8]` in `she`)
3. **`tree(depth 15 × 2000)`** — ~131M heap-allocated nodes (GC & allocator throughput)
4. **`log_agg(30,000,000)`** — string splitting, parsing, and `Map[String, Int]` aggregation

Record compiler/runtime versions, host hardware/OS, and compare against the prior release baseline.

### 2. Compiler Throughput
Measure both **clean** (with `.she-cache/` removed) and **incremental** compile times for:
- Self-hosting the compiler (`selfhost/shec.she`)
- Building the language server (`lsp/she_lsp.she`)

### 3. Runtime & GC Stress
Stress-test allocation-heavy workloads (`[T]`, `Map`, `String` / `StringBuilder`, `Ref[T]`, fibers/channels) and check throughput, GC pause times, and peak RSS.

### 4. LSP Responsiveness
Check `build/she-lsp` startup time and incremental diagnostic latency on large files (`selfhost/analyzer.she`, `selfhost/codegen.she`).

### 5. In-Language Micro-Benchmarks (`std/testing.she`)
For isolated micro-benchmarks in `she`, use `Bench::run(name, warmup, iterations, body)`:

```she
import "std/testing.she";

res := Bench::run("my_op", 100, 10000, fn() {
    // workload
});
println(res.name, res.total_ms, "ms,", res.ns_per_op, "ns/op");
```

### 6. Baseline Comparison
Compare all results against the prior release baseline and flag/investigate any significant regressions before tagging.

---

## 5. Fuzz & Security Testing (On-Demand & Minor Releases Only)

> Run on-demand or before cutting a new minor release (e.g., `0.1`, `0.2`), rather than on every commit.

1. **Combinatorial Feature Interaction Fuzzing ($n$ choose $k$)**:
   - Systematically test $\binom{n}{k}$ combinations of orthogonal language features together (e.g., generics + bounds, interfaces, `distinct`, `const`, `?T`/`?.`/`??`, `T ! E`/`try`/`catch`, `Ref[T]`, `Slice[T]`, `[T; N]`, closures, `defer`, `match` guards/ranges, `for` loops, compound assignments) to catch parser, analyzer, and LLVM codegen edge cases (`test/*_interactions.she`, `test/n7_core_features_fuzz.she`).
2. **Type-System & Human-Error Fuzzing (Crucial)**:
   - Fuzz realistic, human-like mistakes — wrong argument counts/types, unsatisfied interface bounds, mutating `const` bindings, unhandled `?T` or `T ! E`, invalid `Slice`/`Ref` conversions, bad `match` exhaustiveness, and broken syntax.
   - Verify `shec` and `she-lsp` **never crash, hang, or emit invalid LLVM IR**, and always produce clean, accurate diagnostics (exact caret span, `note:`, and `help:`).
3. **Malformed-Input & Lexer/Parser/LSP Fuzzing**:
   - Feed mutated/corrupted `.she` inputs (unclosed blocks/strings/comments, deep nesting, invalid UTF-8, oversized literals, truncated files) into `shec`, `shec fmt`, and `she-lsp` to confirm graceful recovery without crashes, infinite loops, or OOMs.
4. **Runtime & Stdlib Security Fuzzing**:
   - Fuzz `runtime/she_runtime.c` and untrusted-input modules (`std/json.she`, `std/regex.she`, `std/http.she`, `std/path.she`, `std/str.she`) for bounds safety, integer overflows, path traversal, and GC/memory safety (compile runtime with `-fsanitize=address,undefined` when investigating C-level issues).

---

## 6. Repository Map

| Path | Purpose |
| --- | --- |
| `selfhost/` | Self-hosted compiler (`lexer.she`, `ast.she`, `parser.she`, `analyzer.she`, `comptime.she`, `codegen.she`, `fmt.she`, `shec.she`) |
| `runtime/` | Pure-C runtime library (`she_runtime.c`, GC, threads, sockets, TLS, platform shims) |
| `bootstrap/` | Checked-in Stage-0 LLVM IR (`shec.ll`) used to bootstrap `build/shec` |
| `std/` | Standard library modules |
| `lsp/` | Language server (`she_lsp.she`, `lsp_io.c`) built to `build/she-lsp` |
| `test/` | Regression tests (`run_tests.sh`) and fuzzers |
| `docs/` | Language Book (`docs/book/`), generated API docs (`docs/api/`), `roadmap.md`, `post-0.1-features.md` |
| `tools/` | Documentation generator (`docgen.she`) and helper tooling |
| `vscode-she/` | VS Code extension and TextMate grammar |
