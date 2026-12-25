# The `she` Programming Language

This book is a systematic introduction and reference manual for the `she` programming language. It is divided into two parts:

- **Part I: Getting Started** covers the core language: compilation, types, control flow, functions, collections, algebraic data types, pattern matching, and error handling.
- **Part II: Advanced Features** covers generics, structural interfaces, memory and reference semantics, concurrency, metaprogramming, C interoperability, and build tooling.

For module-level reference documentation of the standard library, see the [Standard Library API Reference](../api/README.md).

---

## Part I: Getting Started

1. [Getting Started](01-getting-started.md) — Toolchain installation, compilation, the `shec` CLI, program structure, built-in functions, and comments.
2. [Variables, Types, and Operators](02-variables-and-types.md) — Declarations, constants, primitive numeric and character types, explicit conversions, operators, and tuples.
3. [Control Flow and Scope](03-control-flow.md) — Branching, iteration, loop control, lexical scoping, and deterministic cleanup with `defer`.
4. [Functions, Closures, and Modules](04-functions-and-modules.md) — Function definitions, first-class functions, closures, namespaces, Uniform Function Call Syntax (UFCS), imports, and module visibility.
5. [Strings and Collections](05-collections-and-strings.md) — UTF-8 strings, formatting, dynamic lists, fixed-size value arrays, slicing, hash maps, and sets.
6. [Structs, Enums, Unions, and Pattern Matching](06-structs-enums-and-unions.md) — Product and sum types, exhaustive `match` expressions and statements, single-arm `if`/`while` pattern binding, and `distinct` nominal types.
7. [Error Handling](07-error-handling.md) — Optionals (`?T`), error unions (`T ! E`), `try`, `catch`, error-branching patterns, and the `Error` interface.

## Part II: Advanced Features

8. [Generics, Interfaces, Embedding, and Operators](08-generics-and-interfaces.md) — Parametric polymorphism, structural interfaces, generic bounds, `using` embedding, and operator overloading (`op_*`).
9. [Memory Model, References, and Slices](09-memory-references-and-slices.md) — Garbage collection, value versus reference semantics, heap boxes (`Ref[T]`), and zero-copy mutable slices (`Slice[T]`).
10. [Concurrency and Parallelism](10-concurrency.md) — Cooperative stackful fibers (`Scope`, `Task`, `Channel`, `Mutex`) and OS-level multithreading (`Thread`, `SyncMutex`, `AtomicInt`).
11. [Metaprogramming, Attributes, and Reflection](11-metaprogramming-and-reflection.md) — Compile-time directives (`#if`, `#assert`, `#size_of`, `#embed`, `#os`, ...), AST macros (`macro fn`), interpreter limitations, attributes (`@[...]`), reflection, JSON encoding, and binary serialization.
12. [C Interoperability, Unsafe Pointers, and Tooling](12-ffi-unsafe-and-tooling.md) — `cstruct`, `extern fn`, shared libraries (`--shared`, `std/dl.she`), raw pointers (`Ptr[T]`, `@[unsafe]`), `build.she`, and the language server (`she-lsp`).
