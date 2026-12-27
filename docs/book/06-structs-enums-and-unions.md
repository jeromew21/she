# 6. Structs, Enums, Unions, and Pattern Matching

## 6.1 Structs (`struct`)

A `struct` defines a named product type with typed fields and optional default values. Structs are heap-allocated reference types (for C-ABI value structs, see `cstruct` in [Chapter 12](12-ffi-unsafe-and-tooling.md)).

Struct literals use designated field initializers, either typed (`Point{.x = 3, .y = 4}`, `Point{}`, `Box[Int]{.val = 42}`) or anonymous when the target type is known (`p: Point = { .x = 3, .y = 4 }`). Any field with a default value may be omitted.

```she
Point :: struct {
    x: Int = 0,
    y: Int = 0,
}

fn Point::norm_sq(p: Point) Int {
    return p.x * p.x + p.y * p.y;
}

fn main() {
    origin := Point{};
    p := Point{.x = 3, .y = 4};
    q: Point = { .x = 1, .y = 2 };
    println(origin.x, p.norm_sq(), q); // 0 25 Point { .x = 1, .y = 2 }
}
```

## 6.2 Enumerations (`enum`)

An `enum` defines a finite set of named integer constants. Discriminants start at `0` by default or may be assigned explicitly.

```she
Key :: enum {
    Space = 32,
    Esc   = 256,
    Enter = 257,
}

fn main() {
    k := Key::Enter;
    code := k as Int;                 // 257
    parsed: ?Key = Key::from_int(code);
    if v := parsed {
        println(v == Key::Enter);     // true
    }
}
```

`Enum::from_int(n)` is generated automatically for every enum and returns `?Enum`, yielding `null` if `n` does not correspond to a defined variant.

## 6.3 Tagged Unions (`union`)

A `union` defines a tagged sum type whose variants may carry either a single typed payload or no payload (unit variants).

```she
Shape :: union {
    Empty,
    Circle: Int,
    Rect: (Int, Int),
}
```

Variants are constructed via `UnionType::Variant(payload)` or `UnionType::UnitVariant`:

```she
a: Shape = Shape::Circle(10);
b: Shape = Shape::Rect((4, 5));
c: Shape = Shape::Empty;
```

## 6.4 Exhaustive Pattern Matching (`match`)

`match` branches on unions, enums, `Int`, `Char`, `String`, and `Bool`. It may be used as either a statement or an expression. The compiler enforces exhaustiveness and rejects duplicate arms.

- Union and enum variants may be written either qualified (`Shape::Circle(r)`) or unqualified (`Circle(r)`).
- Multiple patterns may be combined with `|`.
- Integer (`Int`, `i8`, `i16`, `i32`, `u8`, `u16`, `u32`, `u64`) and `Char` arms support inclusive (`..=`) and half-open (`..`) range patterns such as `'a'..='z'`, `0..60`, or `0x00..=0x7F`.
- Arms may attach a boolean guard with `if <cond>`.
- `_` matches any remaining value.

```she
fn area(s: Shape) Int {
    return match s {
        Shape::Circle(r) if r > 0 => r * r * 3,
        Circle(_)                 => 0,
        Rect(dims)                => dims.0 * dims.1,
        Empty                     => 0,
    };
}

fn classify_char(c: Char) String {
    return match c {
        'a'..='z' | 'A'..='Z' => "letter",
        '0'..='9'             => "digit",
        _                     => "other",
    };
}

fn classify_code(n: Int) String {
    return match n {
        0           => "none",
        1..=3       => "low",
        x if x > 10 => "high",
        _           => "medium",
    };
}
```

## 6.5 Single-Arm Pattern Binding (`if` and `while`)

When only one variant, optional value, error state, or struct shape is of interest, `if <pattern> := <expr>` and `while <pattern> := <expr>` bind matched components directly without writing a full `match` block.

### Supported Pattern Forms

| Subject Type | Pattern Syntax | Semantics |
| --- | --- | --- |
| `?T` | `if v := opt` | Enters `then` if `opt != null`, binding `v: T`. |
| `T ! E` | `if v := res { ... } else err { ... }` | Enters `then` on ok (`v: T`); enters `else` on error (`err: E`). |
| `T ! E` | `if !e := res` | Enters `then` on error, binding `e: E`. |
| `union` | `if Circle(r) := s` / `if Shape::Empty := s` | Enters `then` if tag matches, binding payload if present (`_` discards). |
| `struct` / `cstruct` | `if { .x = x, .y = 0 } := pt` | Matches literal/expression fields via `==` and binds identifier fields. |

### Optional Guards (`and <expr>`)

Any pattern header may append `and <bool_expr>`, which can reference variables bound by the pattern:

```she
if Circle(r) := s and r > 5 {
    println("large circle:", r);
}

if { .x = x, .y = 0 } := pt and x > 0 {
    println("positive x-axis:", x);
}
```

Note: `else <err_ident>` is disallowed when an `and` guard is present, because control may reach the `else` branch even when the subject held an `ok` value whose guard evaluated to `false`.

### Pattern Loops (`while <pattern> := <expr>`)

The same syntax works in `while` loops for pulling values from optionals, error unions, or tagged unions until the pattern fails to match:

```she
while item := queue.pop() {
    process(item);
}
```

## 6.6 Distinct Types (`distinct`)

A `distinct` declaration defines a zero-overhead nominal type that shares the exact runtime representation of an underlying type while remaining incompatible with it under type checking:

```she
UserId :: distinct Int;

@[arithmetic]
Kilometers :: distinct Double;

@[arithmetic]
Miles :: distinct Double;

fn Kilometers::to_miles(k: Kilometers) Miles {
    return ((k as Double) * 0.621371) as Miles;
}
```

- **Conversions**: Implicit conversions between a distinct type and its underlying type (or between two distinct types) are rejected. Explicit conversion between a distinct type and its immediate underlying type uses `as` (`10.0 as Kilometers`, `k as Double`) and compiles to a no-op.
- **Equality, Methods, and Interfaces**: `==` and `!=` work automatically on values of the same distinct type. Distinct types support namespaced methods (`Kilometers::to_miles`), UFCS, structural interfaces, optionals (`?UserId`), and hashing (`Map[UserId, V]`).
- **Explicit Arithmetic Opt-In (`@[arithmetic]`)**: By default, arithmetic, ordering, and bitwise operators are disabled so identifier types such as `UserId` cannot be accidentally added or compared with `<`. Annotating a numeric distinct type with `@[arithmetic]` enables same-type `+`, `-`, `*`, `/`, `%`, compound assignments, unary `-`, `<`/`<=`/`>`/`>=`, and (for integer underlying types) bitwise operators. Mixing distinct types (`Kilometers + Miles` or `Kilometers + Double`) remains a compile-time error.

## 6.7 Type Aliases (`type`)

Unlike `distinct`, a transparent type alias (`Name :: type TargetType;`) introduces a shorthand name that is completely interchangeable with its target type — no `as` cast is required. Type aliases also support generic type parameters:

```she
Handler :: type fn(Int) Int;
Pair[T] :: type (T, T);
StrMap[V] :: type Map[String, V];

fn apply(h: Handler, p: Pair[Int]) Int {
    return h(p.0) + h(p.1);
}
```

Cyclic type aliases (`A :: type B; B :: type A;`) are rejected at compile time.

---

Previous: [Chapter 5 — Strings and Collections](05-collections-and-strings.md) | Next: [Chapter 7 — Error Handling](07-error-handling.md)
