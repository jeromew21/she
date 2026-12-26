# `std/list.she`

std/list.she - Generic and numeric list utilities (supports UFCS via `List::*`)

```she
import "std/list.she";
```

## Types

### `Ordered` (Interface)

Structural ordering trait (`op_cmp` returns `< 0`, `0`, or `> 0`, and enables `<`, `<=`, `>`, `>=` on structs).

```she
Ordered :: interface {
    fn op_cmp(self, other: Self) Int;
}
```

_Defined at [`std/list.she:217`](https://github.com/jeromew21/she/blob/main/std/list.she#L217)_

## Functions

### `List::append[T]`

Appends `val` to the end of `xs`.

```she
fn List::append[T](xs: [T], val: T)
```

_Defined at [`std/list.she:4`](https://github.com/jeromew21/she/blob/main/std/list.she#L4)_

### `List::delete[T]`

Deletes the element at index `idx` from `xs`.

```she
fn List::delete[T](xs: [T], idx: Int)
```

_Defined at [`std/list.she:9`](https://github.com/jeromew21/she/blob/main/std/list.she#L9)_

### `List::length[T]`

Returns the number of elements in `xs`.

```she
fn List::length[T](xs: [T]) Int
```

_Defined at [`std/list.she:14`](https://github.com/jeromew21/she/blob/main/std/list.she#L14)_

### `List::is_empty[T]`

Returns `true` if `xs` has no elements.

```she
fn List::is_empty[T](xs: [T]) Bool
```

_Defined at [`std/list.she:19`](https://github.com/jeromew21/she/blob/main/std/list.she#L19)_

### `List::clear[T]`

Removes all elements from `xs`.

```she
fn List::clear[T](xs: [T])
```

_Defined at [`std/list.she:24`](https://github.com/jeromew21/she/blob/main/std/list.she#L24)_

### `List::clone[T]`

Returns a shallow copy of `xs`.

```she
fn List::clone[T](xs: [T]) [T]
```

_Defined at [`std/list.she:31`](https://github.com/jeromew21/she/blob/main/std/list.she#L31)_

### `List::filled[T]`

Returns a new list of length `n` filled with `val`.

```she
fn List::filled[T](n: Int, val: T) [T]
```

_Defined at [`std/list.she:40`](https://github.com/jeromew21/she/blob/main/std/list.she#L40)_

### `List::first[T]`

Returns the first element of `xs`, or `null` if empty.

```she
fn List::first[T](xs: [T]) ?T
```

_Defined at [`std/list.she:51`](https://github.com/jeromew21/she/blob/main/std/list.she#L51)_

### `List::last[T]`

Returns the last element of `xs`, or `null` if empty.

```she
fn List::last[T](xs: [T]) ?T
```

_Defined at [`std/list.she:57`](https://github.com/jeromew21/she/blob/main/std/list.she#L57)_

### `List::pop[T]`

Removes and returns the last element of `xs`, or `null` if empty.

```she
fn List::pop[T](xs: [T]) ?T
```

_Defined at [`std/list.she:64`](https://github.com/jeromew21/she/blob/main/std/list.she#L64)_

### `List::index_of[T]`

Returns the index of the first element equal to `val`, or `-1` if not found.

```she
fn List::index_of[T](xs: [T], val: T) Int
```

_Defined at [`std/list.she:73`](https://github.com/jeromew21/she/blob/main/std/list.she#L73)_

### `List::contains[T]`

Returns `true` if `xs` contains an element equal to `val`.

```she
fn List::contains[T](xs: [T], val: T) Bool
```

_Defined at [`std/list.she:84`](https://github.com/jeromew21/she/blob/main/std/list.she#L84)_

### `List::reverse[T]`

Returns a new list with the elements of `xs` in reverse order.

```she
fn List::reverse[T](xs: [T]) [T]
```

_Defined at [`std/list.she:89`](https://github.com/jeromew21/she/blob/main/std/list.she#L89)_

### `List::sub_list[T]`

Returns a copied sub-list of `xs` from `start` (inclusive) to `end` (exclusive).

```she
fn List::sub_list[T](xs: [T], start: Int, end: Int) [T]
```

_Defined at [`std/list.she:100`](https://github.com/jeromew21/she/blob/main/std/list.she#L100)_

### `List::map[T, U]`

Transforms each element of `xs` using `f` and returns a new list.

```she
fn List::map[T, U](xs: [T], f: fn(T) U) [U]
```

_Defined at [`std/list.she:116`](https://github.com/jeromew21/she/blob/main/std/list.she#L116)_

### `List::filter[T]`

Returns a new list containing only elements for which `pred` returns `true`.

```she
evens := [1, 2, 3, 4].filter(fn(x: Int) Bool { return x % 2 == 0; });
```

```she
fn List::filter[T](xs: [T], pred: fn(T) Bool) [T]
```

_Defined at [`std/list.she:129`](https://github.com/jeromew21/she/blob/main/std/list.she#L129)_

### `List::reduce[T, U]`

Folds `xs` from left to right starting at `init` using `f(acc, elem)`.

```she
fn List::reduce[T, U](xs: [T], init: U, f: fn(U, T) U) U
```

_Defined at [`std/list.she:140`](https://github.com/jeromew21/she/blob/main/std/list.she#L140)_

### `List::any[T]`

Returns `true` if `pred` returns `true` for at least one element of `xs`.

```she
fn List::any[T](xs: [T], pred: fn(T) Bool) Bool
```

_Defined at [`std/list.she:149`](https://github.com/jeromew21/she/blob/main/std/list.she#L149)_

### `List::all[T]`

Returns `true` if `pred` returns `true` for all elements of `xs`.

```she
fn List::all[T](xs: [T], pred: fn(T) Bool) Bool
```

_Defined at [`std/list.she:157`](https://github.com/jeromew21/she/blob/main/std/list.she#L157)_

### `List::sort_by[T]`

Returns a sorted copy of `xs` using comparator `cmp(a, b)` (<0 if a<b, 0 if a==b, >0 if a>b).

```she
desc := [3, 1, 2].sort_by(fn(a: Int, b: Int) Int { return b - a; });
```

```she
fn List::sort_by[T](xs: [T], cmp: fn(T, T) Int) [T]
```

_Defined at [`std/list.she:189`](https://github.com/jeromew21/she/blob/main/std/list.she#L189)_

### `List::sum`

Returns the sum of all integers in `xs`.

```she
fn List::sum(xs: [Int]) Int
```

_Defined at [`std/list.she:199`](https://github.com/jeromew21/she/blob/main/std/list.she#L199)_

### `List::product`

Returns the product of all integers in `xs`.

```she
fn List::product(xs: [Int]) Int
```

_Defined at [`std/list.she:208`](https://github.com/jeromew21/she/blob/main/std/list.she#L208)_

### `Int::op_cmp`

```she
fn Int::op_cmp(a: Int, b: Int) Int
```

_Defined at [`std/list.she:221`](https://github.com/jeromew21/she/blob/main/std/list.she#L221)_

### `Double::op_cmp`

```she
fn Double::op_cmp(a: Double, b: Double) Int
```

_Defined at [`std/list.she:227`](https://github.com/jeromew21/she/blob/main/std/list.she#L227)_

### `Char::op_cmp`

```she
fn Char::op_cmp(a: Char, b: Char) Int
```

_Defined at [`std/list.she:233`](https://github.com/jeromew21/she/blob/main/std/list.she#L233)_

### `String::op_cmp`

```she
fn String::op_cmp(a: String, b: String) Int
```

_Defined at [`std/list.she:241`](https://github.com/jeromew21/she/blob/main/std/list.she#L241)_

### `List::min[T: Ordered]`

Returns the minimum element in `xs`, or `null` if empty.

```she
m := [3, 1, 2].min() ?? 0; // 1
s := ["b", "a"].min() ?? ""; // "a"
```

```she
fn List::min[T: Ordered](xs: [T]) ?T
```

_Defined at [`std/list.she:260`](https://github.com/jeromew21/she/blob/main/std/list.she#L260)_

### `List::max[T: Ordered]`

Returns the maximum element in `xs`, or `null` if empty.

```she
m := [3, 1, 2].max() ?? 0; // 3
```

```she
fn List::max[T: Ordered](xs: [T]) ?T
```

_Defined at [`std/list.she:277`](https://github.com/jeromew21/she/blob/main/std/list.she#L277)_

### `List::join`

Joins a list of strings with `sep` between elements.

```she
fn List::join(parts: [String], sep: String) String
```

_Defined at [`std/list.she:290`](https://github.com/jeromew21/she/blob/main/std/list.she#L290)_

### `List::range`

Returns a list of integers `[start, start+1, ..., end-1]`.

```she
fn List::range(start: Int, end: Int) [Int]
```

_Defined at [`std/list.she:295`](https://github.com/jeromew21/she/blob/main/std/list.she#L295)_

### `List::sort[T: Ordered]`

Returns a sorted copy of `xs` in ascending order (works on `Int`, `Double`, `String`, `Char`, and custom `Ordered` types).

```she
nums := [3, 1, 2].sort();       // [1, 2, 3]
words := ["b", "a"].sort();     // ["a", "b"]
```

```she
fn List::sort[T: Ordered](xs: [T]) [T]
```

_Defined at [`std/list.she:331`](https://github.com/jeromew21/she/blob/main/std/list.she#L331)_
