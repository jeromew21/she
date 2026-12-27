# 5. Strings and Collections

## 5.1 Strings (`String`)

A `String` is an immutable UTF-8 byte sequence. Strings support concatenation (`+`), structural equality (`==`, `!=`), byte length (`.length()`), slicing (`[start..end]`, `[start..=end]`, `[..end]`, `[..=end]`, `[start..]`), Unicode escapes (`"\u{1F600}"`), single-line raw literals (`r"\d+\.\d+"`), and multiline dedented literals (`"""..."""`).

```she
import "std/str.she";
import "std/fmt.she";

fn main() {
    doc := """
        First line
        Second line
        """;

    s := "abcdef";
    println(s[1..4]); // "bcd"
    println(s[..3]);  // "abc"
    println(s[4..]);  // "ef"

    tokens := "alpha,beta,gamma".split(",");
    println(tokens.join(" / "));

    // Type-checked formatting
    summary := Fmt::sprintf("count=%d ratio=%.2f ok=%b", tokens.length(), 0.75, true);
    Fmt::printf("%s\n%s\n", doc, summary);
}
```

`std/str.she` provides parsing (`Int::parse`, `Double::parse`), searching (`index_of`, `contains`, `starts_with`, `ends_with`), case conversion (`to_upper`, `to_lower`), trimming (`trim`), character access (`char_at` returning `Char`, `byte_at` returning `Int`, and `s[i]` returning a 1-byte `String`), and `String::from_int` / `String::from_double` / `String::from_bool` / `String::from_char`.

`Fmt::printf` and `Fmt::sprintf` (`std/fmt.she`) are verified at compile time against format specifiers of the form `%[flags][width][.precision]verb`:

| Feature | Examples | Supported Verbs |
|---|---|---|
| Strings & chars | `%s`, `%10s` (right-align), `%-10s` (left-align), `%c` | `%s`, `%c` |
| Integers | `%d`, `%i`, `%u`, `%x`, `%X`, `%o`, `%05d` (zero-pad), `%-6d` (left-align), `%+d` (sign), `%#x` (`0x` prefix) | `%d`, `%i`, `%u`, `%x`, `%X`, `%o` |
| Floats & decimal places | `%.2f`, `%8.2f` (width + precision), `%-8.2f`, `%08.2f`, `%+.2f`, `%.4e`, `%.3g` | `%f`, `%F`, `%g`, `%G`, `%e`, `%E` |
| Booleans & universal debug | `%b`, `%v` (any type in `she` syntax), `%#v` (pretty multi-line), `%%` (literal `%`) | `%b`, `%v`, `%%` |

### Building Strings Efficiently (`StringBuilder`)

Repeated `+` concatenation in a loop allocates a new string on every iteration (O(n²)). Use `StringBuilder` from `std/str.she` to accumulate chunks in O(1) per append and materialize the result with a single exact-size allocation in `.to_string()`:

```she
import "std/str.she";

fn main() {
    sb := StringBuilder::new();
    for i in 1..4 {
        if !sb.is_empty() { sb.push(", "); }
        sb.push("item=");
        sb.push_int(i);
    }
    sb.push_line("");
    println(sb.len(), sb.to_string());
}
```

`StringBuilder` provides `push`, `push_line`, `push_char`, `push_byte`, `push_int`, `push_double`, `push_bool`, `push_repeat`, `len`, `is_empty`, `clear`, and `to_string`.

## 5.2 Dynamic Lists (`[T]`)

A dynamic list `[T]` is a heap-allocated, growable sequence of elements of type `T`. Lists have **reference semantics**: assigning a list to another variable aliases the same underlying list.

```she
import "std/list.she";

fn main() {
    xs: [Int] = [3, 1, 4];
    xs.append(1);
    xs.append(5);
    println(xs.length()); // 5
    println(xs[0]);       // 3

    sub := xs[1..4];      // new list [1, 4, 1]
    inc := xs[1..=3];     // inclusive slicing ([1..=3], [..=3]) is also supported
    xs.sort();            // in-place sort via Ordered
    println(xs);

    doubled := xs.map(fn(x: Int) Int { return x * 2; });
    evens := doubled.filter(fn(x: Int) Bool { return x % 4 == 0; });
    println(evens);
}
```

Lists perform runtime bounds checks on indexing (`xs[i]`). `std/list.she` provides `clone`, `first`, `last`, `pop`, `index_of`, `contains`, `reverse`, `sub_list`, `map`, `filter`, `reduce`, `any`, `all`, `sort`, `sort_by`, `min`, `max`, and `sum`.

## 5.3 Fixed-Size Arrays (`[T; N]`)

A fixed-size array `[T; N]` stores `N` elements inline, where `N` is a compile-time constant integer expression. Unlike `[T]`, fixed-size arrays have **value semantics**: assignment and parameter passing copy all `N` elements.

```she
DIM: const = 3;

fn main() {
    a: [Int; 4] = [10, 20, 30, 40];
    zeros := [0; 4];                // repeat initializer: [0, 0, 0, 0]
    buf: [u8; 64];                  // zero-initialized
    c: [Int; DIM + 1] = [1; DIM + 1];

    b := a;
    b[0] = 99;
    println(a[0], b[0], a == b);    // 10 99 false

    // Slicing produces a dynamic list [T] (both `..` and inclusive `..=` are supported)
    sl: [Int] = a[1..3];            // [20, 30]
    println(sl.length(), c.length());
}
```

Fixed-size arrays can be nested (`[[Int; 2]; 2]`) and embedded inline inside `struct` and `cstruct` definitions without extra heap indirection.

## 5.4 Hash Maps (`Map[K, V]`)

`std/map.she` implements an open-addressing hash map `Map[K, V]`. Maps can be constructed with `Map{ ... }` literals (with key/value types inferred from entries or expected type, or written explicitly as `Map[K, V]{ ... }`) or `Map::new[K, V]()`. Lookup (`m.get(key)`) returns an optional `?V`.

```she
import "std/map.she";

fn main() {
    ages := Map{ "ada": 36, "grace": 85 };
    empty := Map[String, Int]{};
    ages.set("alan", 41);

    if age := ages.get("ada") {
        println(age); // 36
    }

    println(empty.len(), ages.has("alan")); // 0 true
    for k in ages.keys() {
        println(k, ages.get(k) ?? 0);
    }
}
```

## 5.5 Sets (`Set[T]`)

`std/set.she` provides a generic hash set `Set[T]` supporting `add`, `has`, `remove`, `len`, `unite`, `intersect`, and `diff`.

```she
import "std/set.she";

fn main() {
    a := Set::new[Int]();
    a.add(1);
    a.add(2);

    b := Set::new[Int]();
    b.add(2);
    b.add(3);

    u := a.unite(b);
    println(u.len(), u.has(3)); // 3 true
}
```

---

Previous: [Chapter 4 — Functions, Closures, and Modules](04-functions-and-modules.md) | Next: [Chapter 6 — Structs, Enums, Unions, and Pattern Matching](06-structs-enums-and-unions.md)
