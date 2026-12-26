# Post-0.1 Language Feature Backlog

Feature set was frozen for `0.1`. All accepted post-0.1 quality-of-life items have been implemented in `0.2.0`:

## Shipped in `0.2.0`
- **Scientific notation float literals** (`1e5`, `1.5e-3`, `2.0E+10`)
- **Trailing commas** in function calls, parameter lists, tuples, and generic type arguments
- **Inclusive slices** (`xs[0..=3]`, `xs[..=2]`)
- **Unicode escapes `\u{...}` in string literals** (`"\u{1F600}"`)
- **Remaining fixed-width integer types** (`u64`, `i8`, `i16`)
- **Direct `for k, v in map` iteration** (and `for k in map`)
- **Single-line raw strings** (`r"\d+\.\d+"`)

## Rejected / Excluded
- **String interpolation** — intentionally excluded.
- **Unary `+`** — intentionally excluded.
- **Default function parameter values** — intentionally excluded.
- **Struct field initializer shorthand** — intentionally excluded.
