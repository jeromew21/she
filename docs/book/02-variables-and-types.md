# 2. Variables, Types, and Operators

`she` is statically typed: every variable, parameter, and expression has a known type at compile time. There are no implicit narrowing conversions and no implicit truthiness conversions in conditions.

## 2.1 Variable Declarations and Constants

Variables are introduced either with type inference (`:=`) or with an explicit type annotation (`: Type = expr`).

```she
count := 42;             // inferred as Int
ratio: Double = 0.75;    // explicit type annotation
total: Int = 0;          // explicit type with initial value
```

Compile-time constants are declared with `: const = <expr>` or with a postfix `const` qualifier `: Type const = <expr>`. Constants cannot be reassigned and may be used in fixed-size array lengths and other constant contexts.

```she
BUFFER_SIZE: const = 1024;
PI_APPROX: Double const = 3.1415926535;
```

### Read-Only `const` Qualifiers

The postfix `const` qualifier also applies to container elements, tuple slots, struct fields, references/slices, and raw pointers (`[T const]`, `(A, B const)`, `field: T const`, `Ref[T const]`, `Slice[T const]`, `Ptr[T const]`):

```she
xs: [Int const] = [1, 2, 3]; // `xs` may be reassigned, but `xs[0] = 9` and `xs.append(4)` are rejected
pair: (Int, Int const) = (1, 2);
pair.0 = 9;                  // ok; `pair.1 = 9` is a compile-time error
```

A read-only container or pointer (`[T const]`, `Ref[T const]`, `Slice[T const]`, `Ptr[T const]`) cannot be passed where a mutable one (`[T]`, `Ref[T]`, `Slice[T]`, `Ptr[T]`) is expected, though mutable `Ptr[T]` coerces implicitly to `Ptr[T const]`.

Top-level global variables are **file-private** by default. Prefixing a global declaration with `public` exports it to importing modules:

```she
internal_counter := 0;       // visible only in this file
public max_retries: const = 5;
```

## 2.2 Primitive Types

| Type | Width / Representation | Description |
| --- | --- | --- |
| `Int` | 64-bit signed integer | Default integer type for integer literals. |
| `i8`, `i16`, `i32` | 8 / 16 / 32-bit signed | Fixed-width signed integers (useful for binary formats and C FFI). |
| `u8`, `u16`, `u32`, `u64` | 8 / 16 / 32 / 64-bit unsigned | Fixed-width unsigned integers. |
| `f32` | 32-bit IEEE 754 | Single-precision floating-point number. |
| `Double` | 64-bit IEEE 754 | Default type for floating-point literals. |
| `Bool` | 1-byte (`true` / `false`) | Boolean value; required by `if`, `while`, `and`, `or`, `!`. |
| `Char` | 32-bit Unicode scalar value | Character literal (`'a'`, `'\n'`, `'\u{00E9}'`). |
| `String` | Immutable UTF-8 byte sequence | String literal (`"text"`). |
| `Void` | Zero-sized unit type | Absence of a value (omitted on void function signatures). |

### Numeric, Character, and Byte Literals

- Integer literals support decimal (`1_000_000`), hexadecimal (`0xFF`, `0X10_00`), binary (`0b1010_0101`), and octal (`0o755`) forms, with optional `_` digit separators.
- Floating-point literals support `_` digit separators (`3.141_592`, `1_000.50`) and scientific exponent notation (`1e5`, `1.5e-3`, `2.0E+10`).
- Double-quoted strings support `\n`, `\t`, `\r`, `\0`, `\"`, `\\`, `\xHH`, and Unicode escapes `\u{1F600}`. Single-line raw strings (`r"\d+\.\d+"`) treat backslashes literally.
- Single-quoted literals (`'a'`, `'\n'`, `'\x41'`, `'\u{03BB}'`) have type `Char`.
- Byte literals prefixed with `b` (`b'a'`, `b'\n'`, `b'\xFF'`) have type `u8`.

```she
mask := 0xFF_00;
flags: u8 = 0b1010_0101;
perms := 0o755;
million := 1_000_000;
pi := 3.141_592;
ch: Char = '\u{03BB}';
code: Int = ch as Int;
letter: Char = 65 as Char; // 'A'
byte: u8 = b'\x7F';
```

## 2.3 Explicit Type Conversions (`as`)

Numeric types, `Char`, `Bool`, and `enum` values are converted explicitly using the `as` operator:

```she
n: Int = 7;
d: Double = n as Double;
f: f32 = d as f32;
b: u8 = (n & 255) as u8;
```

Narrower integers (`i8`, `i16`, `i32`, `u8`, `u16`, `u32`) implicitly widen to `Int` (and `u8`, `u16`, `u32` widen to `u64`). Narrowing conversions (`Int` to `i32`), `u64` <-> `Int`, `Int` <-> `Double`, and mixed-width/sign integer binary operations where neither operand widens to the other (for example, `u64 + Int` or `i8 + u8`) are rejected without an explicit `as` cast.

## 2.4 Operators

### Arithmetic and Compound Assignment
`+`, `-`, `*`, `/`, `%`, unary `-`, and compound assignments `+=`, `-=`, `*=`, `/=`, `%=`.

### Comparison
`==`, `!=`, `<`, `<=`, `>`, `>=`. Comparisons produce `Bool`. Structural equality (`==`, `!=`) is supported on primitives, strings, enums, fixed-size arrays, tuples, and structs.

### Logical Operators
Logical conjunction, disjunction, and negation use `and`, `or`, and `!`. Both `and` and `or` short-circuit left-to-right and require `Bool` operands.

### Bitwise Operators
`&` (AND), `|` (OR), `^` (XOR), `~` (bitwise NOT), `<<` (left shift), `>>` (right shift), and compound assignments `&=`, `|=`, `^=`, `<<=`, `>>=`.

Bitwise operators work on `Int`, `i8`, `i16`, `i32`, `u8`, `u16`, `u32`, and `u64`. Right shift (`>>`, `>>=`) is logical (zero-filling) on unsigned types (`u8`, `u16`, `u32`, `u64`) and arithmetic (sign-extending) on signed types (`Int`, `i8`, `i16`, `i32`).

```she
mask := (1 << 4) | (1 << 1);
mask &= ~2;

b: u8 = 0x80;
b >>= 1;        // 0x40 (logical shift on unsigned u8)
b |= 0b0000_0011;
```

## 2.5 Tuples and Destructuring

A tuple groups a fixed sequence of heterogeneous values. Elements are accessed by zero-based index (`.0`, `.1`, ...) or unpacked via destructuring declarations.

```she
fn divmod(a: Int, b: Int) (Int, Int) {
    return (a / b, a % b);
}

pair := divmod(17, 5);
println(pair.0, pair.1); // 3 2

q, r := divmod(17, 5);
println(q, r);           // 3 2

_, rem := divmod(17, 5); // `_` discards an unwanted element
```

---

Previous: [Chapter 1 — Getting Started](01-getting-started.md) | Next: [Chapter 3 — Control Flow and Scope](03-control-flow.md)
