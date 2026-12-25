# 8. Generics, Interfaces, Embedding, and Operators

## 8.1 Parametric Polymorphism (Generics)

Functions, structs, and unions may be parameterized over type variables enclosed in square brackets `[T, U]`. Generic definitions are **monomorphized** at compile time for each concrete set of type arguments, incurring no boxing or dynamic dispatch overhead.

```she
Pair[A, B] :: struct {
    first: A,
    second: B,
}

fn swap[A, B](p: Pair[A, B]) Pair[B, A] {
    out: Pair[B, A] = { .first = p.second, .second = p.first };
    return out;
}

fn identity[T](x: T) T {
    return x;
}

fn main() {
    p: Pair[String, Int] = { .first = "count", .second = 7 };
    q := swap(p); // type arguments inferred from `p`
    println(q.first, q.second, identity(42));
}
```

## 8.2 Structural Interfaces (`interface`)

An `interface` declares a set of method signatures. Satisfaction is **structural**: any type that provides matching `Type::method` functions satisfies the interface without an explicit `implements` declaration. Inside an interface declaration, `Self` refers to the concrete implementing type.

Values of an interface type are represented at runtime as a fat pointer (`{ data_ptr, vtable_ptr }`) enabling dynamic dispatch.

```she
Describable :: interface {
    fn describe(self) String;
}

Comparable :: interface {
    fn cmp(self, other: Self) Int;
}

Item :: struct { name: String }
fn Item::describe(it: Item) String { return it.name; }

fn print_desc(d: Describable) {
    println(d.describe());
}

fn main() {
    it: Item = { .name = "widget" };
    d: Describable = it;
    print_desc(d);
}
```

## 8.3 Generic Interface Bounds

Type parameters on functions, structs, and unions may be constrained by one or more interfaces using `[T: Iface]` or `[T: A + B]`:

```she
fn log_both[T: Describable](a: T, b: T) {
    println(a.describe(), b.describe());
}
```

Unlike an interface parameter (`fn f(x: Describable)`), a bounded generic function (`fn f[T: Describable](x: T)`) is monomorphized per concrete `T` and calls `T::describe` directly.

**Object safety:** Interfaces whose methods reference `Self` in parameter or return types (such as `Comparable` above or `Ordered` in `std/list.she`) may only be used as generic bounds (`[T: Comparable]`). Using them as dynamic fat-pointer value types (`x: Comparable`) is rejected at compile time because two dynamic values could hold different concrete types at runtime.

## 8.4 Struct Embedding (`using`)

Prefixing a struct field with `using` promotes all fields and methods of the embedded struct onto the enclosing struct, including for interface satisfaction and UFCS calls. If the enclosing struct defines a method with the same name as a promoted method, the enclosing struct's definition takes precedence.

```she
Named :: struct {
    name: String,
}

fn Named::greet(n: Named) String {
    return "Hello, " + n.name;
}

User :: struct {
    using base: Named,
    id: Int,
}

fn main() {
    u: User = { .base = { .name = "Ada" }, .id = 1 };
    println(u.name);    // promoted field
    println(u.greet()); // promoted method
}
```

## 8.5 Operator Overloading (`op_*`)

`struct` and `cstruct` types (including generic structs) may overload operators by defining namespaced `Type::op_*` methods:

| Method | Operators | Return Type |
| --- | --- | --- |
| `op_add(self, rhs)` | `+`, `+=` | Result type |
| `op_sub(self, rhs)` | `-`, `-=` | Result type |
| `op_mul(self, rhs)` | `*`, `*=` | Result type |
| `op_div(self, rhs)` | `/`, `/=` | Result type |
| `op_mod(self, rhs)` | `%`, `%=` | Result type |
| `op_neg(self)` | unary `-` | Result type |
| `op_eq(self, rhs)` | `==` | `Bool` |
| `op_neq(self, rhs)` | `!=` | `Bool` |
| `op_cmp(self, rhs)` | `<`, `<=`, `>`, `>=` | `Int` (`< 0`, `0`, `> 0`) |

Defining `op_cmp` also satisfies the `Ordered` interface in `std/list.she`, enabling `.sort()`, `.min()`, and `.max()` on lists of that type.

```she
Vec2 :: struct {
    x: Double,
    y: Double,
}

fn Vec2::op_add(a: Vec2, b: Vec2) Vec2 {
    out: Vec2 = { .x = a.x + b.x, .y = a.y + b.y };
    return out;
}

fn Vec2::op_neg(a: Vec2) Vec2 {
    out: Vec2 = { .x = -a.x, .y = -a.y };
    return out;
}
```

---

Previous: [Chapter 7 — Error Handling](07-error-handling.md) | Next: [Chapter 9 — Memory Model, References, and Slices](09-memory-references-and-slices.md)
