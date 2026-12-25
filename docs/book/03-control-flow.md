# 3. Control Flow and Scope

Control-flow constructs in `she` require braces `{ ... }` around their bodies and strictly require `Bool` conditions (except for pattern-binding forms introduced in [Chapter 6](06-structs-enums-and-unions.md)).

## 3.1 Conditional Branching (`if` / `else`)

```she
fn classify(n: Int) String {
    if n < 0 {
        return "negative";
    } else if n == 0 {
        return "zero";
    } else {
        return "positive";
    }
}
```

Non-boolean expressions such as `if n { ... }` or `if opt { ... }` are compile-time errors. Numeric values must be compared explicitly (`n != 0`), and optionals must be checked (`opt != null`) or unwrapped via pattern binding (`if v := opt`).

## 3.2 Loops

### `while` Loops

A `while` loop repeats its body as long as its `Bool` condition evaluates to `true`:

```she
i := 0;
while i < 5 {
    println(i);
    i += 1;
}
```

### `for` Loops

`for` iterates over half-open integer ranges (`start..end`, where `end` is exclusive), dynamic lists (`[T]`), fixed-size arrays (`[T; N]`), slices (`Slice[T]`), `Ref[[T; N]]`, and UTF-8 strings (`String`, yielding single-character strings):

```she
// Half-open range: 0, 1, 2, 3, 4
for i in 0..5 {
    println(i);
}

// Element iteration
xs := [10, 20, 30];
for x in xs {
    println(x);
}

// Index-and-element iteration
for idx, x in xs {
    println(idx, x);
}
```

### `break` and `continue`

`break` exits the innermost enclosing loop; `continue` advances immediately to the next iteration. Using either outside a loop or inside a `defer` body is a compile-time error.

## 3.3 Lexical Scoping

Every `{ ... }` block introduces a new lexical scope. Variables declared inside a block are inaccessible after the block terminates. Inner scopes may shadow bindings from enclosing scopes.

## 3.4 Deterministic Cleanup with `defer`

A `defer` statement schedules a statement or block to execute when its enclosing lexical scope exits. Deferred statements execute in **Last-In, First-Out (LIFO)** order regardless of how the scope is exited: normal fallthrough, `return`, `try` error propagation, `break`, or `continue`.

```she
fn process() {
    println("enter");
    defer println("exit 1");
    {
        defer println("inner cleanup");
        println("inner work");
    } // "inner cleanup" runs here
    defer {
        println("exit 2");
    }
    println("outer work");
}
// Output:
// enter
// inner work
// inner cleanup
// outer work
// exit 2
// exit 1
```

Because `defer` runs on early `return` and `try`, resource cleanup (such as closing file descriptors, unlocking mutexes, or freeing raw `Ptr[T]` allocations) can be placed immediately after acquisition.

---

Previous: [Chapter 2 — Variables, Types, and Operators](02-variables-and-types.md) | Next: [Chapter 4 — Functions, Closures, and Modules](04-functions-and-modules.md)
