# 7. Error Handling

`she` does not use exceptions. Recoverable absence and failure are represented explicitly in the type system through two constructs: **optionals (`?T`)** and **error unions (`T ! E`)**.

## 7.1 Optionals (`?T`)

An optional `?T` holds either a value of type `T` or `null`. Non-optional types cannot be `null`.

### Null-Coalescing (`??`)

`opt ?? fallback` evaluates to the unwrapped `T` if `opt != null`, or evaluates and returns `fallback` otherwise (short-circuiting):

```she
maybe_port: ?Int = null;
port := maybe_port ?? 8080;
```

### Safe Unwrapping with `if v := opt`

```she
fn print_port(maybe_port: ?Int) {
    if port := maybe_port {
        println("configured port:", port);
    } else {
        println("using default port");
    }
}
```

### Optional Chaining (`?.`)

The `?.` operator accesses a field, tuple element, or method on an optional value `?T`, short-circuiting to `null` if the receiver is `null` and returning `?R` otherwise:

```she
Node :: struct {
    val: Int,
    next: ?Node,
}

fn second_val(head: ?Node) Int {
    return head?.next?.val ?? -1;
}
```

`?.` works on optional structs, tuples (`opt_pair?.1`), dynamic lists (`opt_xs?.length()`), slices, pointers (`opt_p?.is_null()`), and chained UFCS method calls (`opt_v?.scale(2)?.sum()`).

### Optional Call Lifting (`f?(x)`)

A function `f(T) R` may be lifted over an optional argument `?T` with `f?(opt)`, producing `?R` (`null` if `opt` is `null`, otherwise `f(unwrapped)`):

```she
fn double(n: Int) Int { return n * 2; }

x: ?Int = 21;
y: ?Int = double?(x); // 42
```

## 7.2 Error Unions (`T ! E`)

An error union `T ! E` represents either a success value of type `T` or an error value of type `E`. A fallible function that returns no value on success writes `! E` (equivalent to `Void ! E`).

```she
fn divide(a: Int, b: Int) Int ! String {
    if b == 0 {
        return "division by zero";
    }
    return a / b;
}

fn check_non_negative(n: Int) ! String {
    if n < 0 {
        return "value must be non-negative";
    }
}
```

The compiler enforces that an error-union return value cannot be silently discarded; it must be propagated with `try`, handled with `catch`, or inspected with `if` pattern binding.

## 7.3 Propagating Errors with `try`

Inside a function whose return type is an error union `U ! E2` (where `E` is assignable to `E2`, such as a concrete error struct satisfying the `Error` interface), `try expr` unwraps `T` on success or immediately returns the error (running any active `defer` blocks):

```she
import "std/error.she";
import "std/fs.she";
import "std/str.she";

fn read_port(path: String) Int ! Error {
    raw := try Fs::read_file(path);
    return try Int::parse(raw.trim());
}
```

## 7.4 Handling Errors with `catch`

`catch` handles an error union inline in two forms:

1. **Fallback expression**: `expr catch default_val` produces `default_val` if `expr` fails.
2. **Error block**: `expr catch err { ... }` binds the error to `err` and executes the block (which must diverge via `return`, `break`, `continue`, or `exit` when `expr` produces a non-`Void` value; for `Void ! E` expressions, the block may fall through).

```she
banner := Fs::read_file("banner.txt") catch "default";

port := read_port("port.txt") catch err {
    println("failed to read port:", err.message());
    return;
};
```

## 7.5 Branching on Success and Error (`if` / `else err`)

Error unions integrate directly with pattern-binding `if` statements:

- **Handle both success and error**:
  ```she
  if port := read_port("port.txt") {
      println("port:", port);
  } else err {
      println("error:", err.message());
  }
  ```
- **Handle only the error branch** (especially concise for `! E` functions):
  ```she
  if !err := Fs::write_file("out.txt", "data") {
      println("write failed:", err.message());
      return;
  }
  ```
- **Discard a `Void` ok value while binding the error**:
  ```she
  if _ := check_non_negative(-1) {
      println("ok");
  } else err {
      println("invalid:", err);
  }
  ```

## 7.6 Standard Errors (`std/error.she`)

`std/error.she` defines the `Error` interface and `ErrorBase` struct used across the standard library (`std/fs.she`, `std/http.she`, `std/json.she`, `std/str.she`). Custom error types typically embed `ErrorBase` via `using` (covered in [Chapter 8](08-generics-and-interfaces.md)) so they automatically satisfy `Error`:

```she
import "std/error.she";

ParseError :: struct {
    using base: ErrorBase,
    line: Int,
}
```

---

Previous: [Chapter 6 — Structs, Enums, Unions, and Pattern Matching](06-structs-enums-and-unions.md) | Next: [Part II, Chapter 8 — Generics, Interfaces, Embedding, and Operators](08-generics-and-interfaces.md)
