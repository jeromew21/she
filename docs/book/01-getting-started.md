# 1. Getting Started

`she` is a statically typed, garbage-collected, compiled programming language. The self-hosted compiler (`shec`) translates `.she` source files into LLVM Intermediate Representation (LLVM IR), invokes Clang to compile and optimize that IR, and links the result against a C runtime (`libshe_runtime.a`) to produce a native executable or shared library.

## 1.1 Building the Toolchain

The compiler requires `cmake` and `clang` (on Windows, `cl.exe` does not compile LLVM IR in `bootstrap/shec.ll`). CMake builds `libshe_runtime.a`, `shec`, and `she-lsp` into `build/`:

```sh
cmake -B build
cmake --build build
```

Add `build/` to your `PATH` so `shec` and `she-lsp` are available directly. Additional targets:

```sh
cmake --build build --target bootstrap  # Verifies Stage 2 and Stage 3 emit identical LLVM IR
cmake --build build --target test       # Runs the compiler and standard library test suite
cmake --build build --target docs       # Generates API docs into docs/api/
```

## 1.2 Writing and Running a Program

A `she` source file contains top-level declarations and executable statements. Programs may define a `main` function or execute statements at top level; defining an explicit `fn main()` is recommended for multi-file programs.

Create a file named `hello.she`:

```she
fn main() {
    println("Hello, world.");
}
```

Compile and execute it in one step:

```sh
shec run hello.she
```

Or compile to a standalone native binary:

```sh
shec build hello.she -o hello
./hello
```

## 1.3 Compiler CLI Reference

| Command / Flag | Behavior |
| --- | --- |
| `shec run <file.she>` | Compiles `<file.she>` to a temporary binary and executes it. |
| `shec build <file.she> -o <out>` | Compiles `<file.she>` to native binary `<out>` (defaults to `-O2`). |
| `-O0`, `-O1`, `-O2`, `-O3` | Selects the LLVM optimization level (`-O2` and `-O3` enable ThinLTO). |
| `-g` | Emits DWARF debug information (source lines, locals, parameters, structs). |
| `--emit-ll` | Writes the generated LLVM IR to `<out>.ll` instead of linking. |
| `--emit-macros` | Prints expanded `macro fn` AST results during compilation. |
| `--static` | Links statically (uses `musl-gcc` on Linux). |
| `--shared` | Links a dynamic library (`.dylib`, `.so`, or `.dll`). |
| `-q`, `--quiet` | Suppresses build progress output. |
| `--error-format=json` | Emits compiler diagnostics as single-line JSON records. |
| `--color=auto\|always\|never` | Controls ANSI diagnostic coloring (respects `NO_COLOR`). |
| `shec fmt <file.she\|dir>` | Formats `.she` source files canonically (`--check`, `--stdout`). |
| `shec build` / `shec test` | Invokes the project `build.she` script in the current directory. |

Additional C source files and linker flags may be appended after `-o <out>`:

```sh
shec build app.she -o app helper.c -lm
```

## 1.4 Global Built-in Functions

Only four functions are available globally without an `import` statement:

| Function | Signature | Semantics |
| --- | --- | --- |
| `print` | `fn print(vals: Any...)` | Writes one or more values to standard output without a trailing newline. |
| `println` | `fn println(vals: Any...)` | Writes one or more values to standard output followed by a newline. |
| `exit` | `fn exit(code: Int)` | Terminates the process immediately with exit status `code`. |
| `assert` | `fn assert(cond: Bool, msg?: String)` | Checks `cond` at runtime; writes `file:line` and optional `msg` to stderr and exits with code 1 on failure. |

All other facilities—including string parsing, formatted output, file I/O, maps, and concurrency—reside in the standard library under `std/` and must be explicitly imported.

## 1.5 Comments

`she` supports three comment forms:

```she
// Single-line comment

/// Documentation comment attached to the immediately following declaration.
/// Extracted by the documentation generator (`cmake --build build --target docs`) and LSP hover.

/* Block comment.
   /* Block comments nest arbitrarily. */
   Still inside the outer comment. */
```

---

Next: [Chapter 2 — Variables, Types, and Operators](02-variables-and-types.md)
