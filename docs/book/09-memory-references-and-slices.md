# 9. Memory Model, References, and Slices

## 9.1 Garbage Collection

`she` uses a stop-the-world conservative mark-and-sweep garbage collector backed by 64 KB size-class slabs and an inline bump-pointer fast path for small allocations. Managed heap objects—strings, dynamic lists, `struct` instances, tagged unions, closures, and `Ref[T]` boxes—are reclaimed automatically once unreachable from stack frames, registers, and globals.

Explicit collection and allocation diagnostics are available in `std/sys.she`:

```she
import "std/sys.she";

Gc::collect();
live := Gc::count();
```

## 9.2 Value Semantics vs. Reference Semantics

Understanding which types copy on assignment and which alias is essential when mutating state:

| Category | Types | Assignment / Parameter Semantics |
| --- | --- | --- |
| **Value types** | Primitives (`Int`, `Double`, `Bool`, `Char`, ...), `enum`, tuples `(A, B)`, fixed-size arrays `[T; N]`, `cstruct` | Copied by value. Mutating a copy does not affect the original. |
| **Reference types** | `struct`, `[T]` (dynamic list), `union`, `String` (immutable), `Ref[T]`, `Slice[T]`, closures | Pointer copied. Mutating fields or elements is visible through all aliases. |

A `distinct` type inherits the value or reference semantics of its underlying type.

### Representation Notes
- Optional pointer-backed types (`?String`, `?struct`, `?[T]`, `?union`, `?Ref[T]`, `?Slice[T]`, `?fn(...)`) use a null pointer sentinel with zero size overhead. Optional value types (`?Int`, `?Double`, `?cstruct`) use a tagged `{ i1, T }` pair.
- Tagged unions unbox payloads of size `<= 8` bytes directly into the 16-byte `{ i64 tag, payload }` cell; unit variants are emitted as static constants.
- Dynamic lists (`[T]`) use a 32-byte inline small-buffer optimization (SBO) before allocating a heap backing array.

## 9.3 Heap References (`Ref[T]`)

Because scalar primitives and fixed-size arrays `[T; N]` have value semantics, `Ref::new(val)` allocates a GC-managed heap box of type `Ref[T]` for shared mutable access via `.val`:

```she
counter := Ref::new(0);
inc := fn() { counter.val += 1; };
inc();
println(counter.val); // 1
```

For `Ref[[T; N]]`, indexing (`r[i]`), `.length()`, and `for i, v in r` operate directly on the boxed array without copying it. Inferred repeat initialization `[_; N]` zero-initializes the array directly in place:

```she
buf: Ref[[Int; 4]] = Ref::new([_; 4]);
buf[0] = 10;
buf[1] = 20;
println(buf.length(), buf[0] + buf[1]); // 4 30
```

## 9.4 Zero-Copy Mutable Slices (`Slice[T]`)

`Slice[T]` is a bounds-checked, zero-copy mutable view into either a `Ref[[T; N]]` or a dynamic list `[T]`.

- `x.view(start, end)` creates a `Slice[T]` covering `[start, end)`.
- `x.as_slice()` creates a `Slice[T]` covering all elements of `x`.
- `s[i]` reads or writes element `i` in place; `s[a..b]` produces a sub-slice; `s.to_list()` copies elements into a new `[T]`.
- Slices backed by a dynamic list `[T]` reference the list header rather than a raw data pointer, so they remain valid even if `list.append(...)` triggers backing-array reallocation.
- Both `Ref[T const]` and `Slice[T const]` enforce read-only element access at compile time and cannot be implicitly converted to mutable `Ref[T]` or `Slice[T]`.

```she
import "std/list.she";

fn zero_range(s: Slice[Int]) {
    for i in 0..s.length() {
        s[i] = 0;
    }
}

fn main() {
    xs := [1, 2, 3, 4, 5];
    mid := xs.view(1, 4);
    xs.append(6);      // may reallocate `xs`; `mid` remains valid
    zero_range(mid);
    println(xs);       // [1, 0, 0, 0, 5, 6]
}
```

---

Previous: [Chapter 8 — Generics, Interfaces, Embedding, and Operators](08-generics-and-interfaces.md) | Next: [Chapter 10 — Concurrency and Parallelism](10-concurrency.md)
