# 4. Functions, Closures, and Modules

## 4.1 Function Declarations

Functions are declared with `fn`. Parameter types are always annotated. Functions that return a value specify the return type after the parameter list; functions that return `Void` omit the return type.

```she
fn add(a: Int, b: Int) Int {
    return a + b;
}

fn log_value(x: Int) {
    println(x);
}
```

The analyzer verifies that all control-flow paths in a non-void function terminate with a `return` statement.

## 4.2 First-Class Functions and Closures

Functions are first-class values with type `fn(ParamTypes...) ReturnType` (or `fn(ParamTypes...)` for void functions). Anonymous function literals may capture variables from enclosing lexical scopes **by reference**, allowing mutable shared state across calls:

```she
fn make_accumulator(initial: Int) fn(Int) Int {
    sum := initial;
    return fn(delta: Int) Int {
        sum += delta;
        return sum;
    };
}

fn apply(x: Int, f: fn(Int) Int) Int {
    return f(x);
}

fn main() {
    acc := make_accumulator(10);
    println(apply(5, acc)); // 15
    println(apply(3, acc)); // 18
}
```

Captured variables are automatically heap-allocated in a closure environment cell by the compiler so they outlive the stack frame in which they were declared.

## 4.3 Namespaces (`::`) and Uniform Function Call Syntax (UFCS)

Any function may be placed in a namespace using `Namespace::name`. Namespaces serve three roles:

1. **Module or type static functions**: `Map::new[String, Int]()`, `Fs::read_file(path)`, `Point::origin()`.
2. **Methods on a type**: a namespaced function `Type::method` whose first parameter has type `Type`.
3. **Enum and union constructors**: `Color::Red`, `Shape::Circle(10)`.

**Uniform Function Call Syntax (UFCS)** allows any namespaced function `T::f(x, a, b)` whose namespace matches the receiver type `T` to be invoked as `x.f(a, b)`. Free (unnamespaced) functions are not resolved via dot syntax.

```she
import "std/str.she";

Point :: struct {
    x: Int,
    y: Int,
}

fn Point::origin() Point {
    p: Point = { .x = 0, .y = 0 };
    return p;
}

fn Point::translate(p: Point, dx: Int, dy: Int) Point {
    out: Point = { .x = p.x + dx, .y = p.y + dy };
    return out;
}

fn main() {
    p := Point::origin().translate(3, 4);
    println(p.x, p.y); // 3 4

    // Built-in types use the same mechanism (`String::trim`, `String::split`, `List::join`)
    parts := "  a,b,c  ".trim().split(",");
    println(parts.join(" | "));
}
```

## 4.4 Modules, Imports, and Visibility

Source files are imported with `import "path/to/file.she";`. Standard library modules are imported relative to the `std/` root (for example, `import "std/fs.she";`), while project modules are resolved relative to the importing file or project root.

### Visibility Rules

- **Functions**: public by default; mark with `private fn` to restrict visibility to the defining file. Private functions are mangled per module so distinct files may define identically named helpers without symbol collisions.
- **Top-level globals**: file-private by default; mark with `public` to export.

```she
private fn helper(x: Int) Int {
    return x * 2;
}

fn compute(x: Int) Int {
    return helper(x) + 1;
}
```

### Opening Namespaces with `using`

`import` loads a module while keeping its symbols under their namespace prefix (e.g. `Fmt::printf`, `Math::clamp`). To bring symbols from a namespace into unqualified scope, use `using` at file scope or inside any block. There are two forms:

- **Wildcard (`using Namespace;`)**: brings **all** public symbols from `Namespace` into unqualified scope (equivalent to importing `Namespace::*`).
- **Selective (`using Namespace::{ a, b };`)**: brings only the listed symbols into unqualified scope.

```she
import "std/fmt.she";
import "std/math.she";

using Fmt;                      // wildcard (file-wide): brings all Fmt::* symbols into scope
using Math::{ clamp, abs };     // selective: brings only clamp and abs into scope

fn normalize(x: Int) Int {
    using Math;                 // wildcard (block-scoped): only active inside normalize
    return clamp(abs(x), 0, 100);
}
```

- File-level `using` applies only to the file where it appears and does not leak to importers.
- Block-level `using` is lexically scoped and ends at the closing `}`.
- Local variables and explicit declarations shadow `using`-imported names.
- If two active `using` declarations in the same scope provide the same unqualified name, the compiler reports an ambiguity error and asks you to qualify it (e.g. `A::foo` vs `B::foo`).

---

Previous: [Chapter 3 — Control Flow and Scope](03-control-flow.md) | Next: [Chapter 5 — Strings and Collections](05-collections-and-strings.md)
