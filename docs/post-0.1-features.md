# Post-0.1 Language Feature Backlog

Feature set is frozen for `0.1`. This file tracks small, elementary language gaps and quality-of-life items identified during the pre-0.1 audit to revisit in `0.2+`.

> Design note: **No string interpolation** — intentionally excluded.

---

## 1. Elementary Gaps

1. **Scientific notation float literals (`1e5`, `1.5e-3`, `2.0E+10`)**
   - `selfhost/lexer.she` currently scans `digits.digits` only; exponent notation (`e`/`E` with optional `+`/`-`) is not lexed.
2. **Trailing commas in calls, parameter lists, tuples, and type arguments**
   - Allowed in lists, structs, maps, and enums, but currently rejected in:
     - Function calls: `foo(a, b,)`
     - Function parameter lists: `fn f(a: Int, b: Int,)`
     - Tuple literals & tuple types: `(a, b,)`
     - Generic type parameters & arguments: `Foo[A, B,]`
3. **Inclusive slices (`xs[0..=3]`)**
   - `..=` is supported in `for` loops and `match` range patterns, but slice syntax in `selfhost/parser.she` currently only accepts `..`.
4. **Unicode escapes `\u{...}` in string literals**
   - Supported in `Char` literals (`'\u{1F600}'`), not yet supported in `String` literals (`"\u{1F600}"`).
5. **Remaining fixed-width integer types (`u64`, `i8`, `i16`)**
   - Currently supported primitives: `Int` (64-bit signed), `i32`, `u8`, `u16`, `u32`, `f32`, `Double`.
   - `u64` is especially useful for 64-bit bitmasks, hashing, unsigned right shifts, and C FFI; `i8`/`i16` for binary formats and C structs.
6. **Unary `+` (`+5`, `+x`)**
   - `parse_unary` currently handles `!`, `-`, and `~`, but not `+`.

---

## 2. Borderline / Quality-of-Life

- **Direct `for k, v in map` iteration** — `for` currently iterates lists, arrays, slices, strings, and integer ranges.
- **Default function parameter values** (`fn serve(port: Int = 8080)`) — structs have default field values; functions do not.
- **Struct field initializer shorthand** (`Point{ .x, .y }` as shorthand for `Point{ .x = x, .y = y }`).
- **Single-line raw strings** (`r"\d+\.\d+"`) — multiline `"""..."""` strings are already raw, so this is primarily for short regexes and paths.
