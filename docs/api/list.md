# `std/list.she`

std/list.she - Generic and numeric list utilities (supports UFCS via `List::*`)

```she
import "std/list.she";
```

## Functions

### `List::append[T]`

Appends `val` to the end of `xs`.

```she
fn List::append[T](xs: [T], val: T)
```

_Defined at [`std/list.she:4`](../../std/list.she#L4)_

### `List::delete[T]`

Deletes the element at index `idx` from `xs`.

```she
fn List::delete[T](xs: [T], idx: Int)
```

_Defined at [`std/list.she:9`](../../std/list.she#L9)_

### `List::length[T]`

Returns the number of elements in `xs`.

```she
fn List::length[T](xs: [T]) Int
```

_Defined at [`std/list.she:14`](../../std/list.she#L14)_

### `List::clone[T]`

Returns a shallow copy of `xs`.

```she
fn List::clone[T](xs: [T]) [T]
```

_Defined at [`std/list.she:19`](../../std/list.she#L19)_

### `List::first[T]`

Returns the first element of `xs`, or `null` if empty.

```she
fn List::first[T](xs: [T]) ?T
```

_Defined at [`std/list.she:28`](../../std/list.she#L28)_

### `List::last[T]`

Returns the last element of `xs`, or `null` if empty.

```she
fn List::last[T](xs: [T]) ?T
```

_Defined at [`std/list.she:34`](../../std/list.she#L34)_

### `List::pop[T]`

Removes and returns the last element of `xs`, or `null` if empty.

```she
fn List::pop[T](xs: [T]) ?T
```

_Defined at [`std/list.she:41`](../../std/list.she#L41)_

### `List::index_of[T]`

Returns the index of the first element equal to `val`, or `-1` if not found.

```she
fn List::index_of[T](xs: [T], val: T) Int
```

_Defined at [`std/list.she:50`](../../std/list.she#L50)_

### `List::contains[T]`

Returns `true` if `xs` contains an element equal to `val`.

```she
fn List::contains[T](xs: [T], val: T) Bool
```

_Defined at [`std/list.she:61`](../../std/list.she#L61)_

### `List::reverse[T]`

Returns a new list with the elements of `xs` in reverse order.

```she
fn List::reverse[T](xs: [T]) [T]
```

_Defined at [`std/list.she:66`](../../std/list.she#L66)_

### `List::slice[T]`

Returns a sub-list of `xs` from `start` (inclusive) to `end` (exclusive).

```she
fn List::slice[T](xs: [T], start: Int, end: Int) [T]
```

_Defined at [`std/list.she:77`](../../std/list.she#L77)_

### `List::map[T, U]`

Transforms each element of `xs` using `f` and returns a new list.

```she
fn List::map[T, U](xs: [T], f: fn(T) U) [U]
```

_Defined at [`std/list.she:93`](../../std/list.she#L93)_

### `List::filter[T]`

Returns a new list containing only elements for which `pred` returns `true`.

```she
fn List::filter[T](xs: [T], pred: fn(T) Bool) [T]
```

_Defined at [`std/list.she:102`](../../std/list.she#L102)_

### `List::reduce[T, U]`

Folds `xs` from left to right starting at `init` using `f(acc, elem)`.

```she
fn List::reduce[T, U](xs: [T], init: U, f: fn(U, T) U) U
```

_Defined at [`std/list.she:113`](../../std/list.she#L113)_

### `List::any[T]`

Returns `true` if `pred` returns `true` for at least one element of `xs`.

```she
fn List::any[T](xs: [T], pred: fn(T) Bool) Bool
```

_Defined at [`std/list.she:122`](../../std/list.she#L122)_

### `List::all[T]`

Returns `true` if `pred` returns `true` for all elements of `xs`.

```she
fn List::all[T](xs: [T], pred: fn(T) Bool) Bool
```

_Defined at [`std/list.she:130`](../../std/list.she#L130)_

### `list_qsort_by[T]`

```she
fn list_qsort_by[T](xs: [T], lo: Int, hi: Int, cmp: fn(T, T) Int)
```

_Defined at [`std/list.she:137`](../../std/list.she#L137)_

### `List::sort_by[T]`

Returns a sorted copy of `xs` using comparator `cmp(a, b)` (<0 if a<b, 0 if a==b, >0 if a>b).

```she
fn List::sort_by[T](xs: [T], cmp: fn(T, T) Int) [T]
```

_Defined at [`std/list.she:158`](../../std/list.she#L158)_

### `List::sum`

Returns the sum of all integers in `xs`.

```she
fn List::sum(xs: [Int]) Int
```

_Defined at [`std/list.she:168`](../../std/list.she#L168)_

### `List::product`

Returns the product of all integers in `xs`.

```she
fn List::product(xs: [Int]) Int
```

_Defined at [`std/list.she:177`](../../std/list.she#L177)_

### `List::min_int`

Returns the minimum integer in `xs`, or `null` if empty.

```she
fn List::min_int(xs: [Int]) ?Int
```

_Defined at [`std/list.she:186`](../../std/list.she#L186)_

### `List::max_int`

Returns the maximum integer in `xs`, or `null` if empty.

```she
fn List::max_int(xs: [Int]) ?Int
```

_Defined at [`std/list.she:199`](../../std/list.she#L199)_

### `List::join`

Joins a list of strings with `sep` between elements.

```she
fn List::join(parts: [String], sep: String) String
```

_Defined at [`std/list.she:212`](../../std/list.she#L212)_

### `List::range`

Returns a list of integers `[start, start+1, ..., end-1]`.

```she
fn List::range(start: Int, end: Int) [Int]
```

_Defined at [`std/list.she:225`](../../std/list.she#L225)_

### `list_qsort_int`

```she
fn list_qsort_int(xs: [Int], lo: Int, hi: Int)
```

_Defined at [`std/list.she:235`](../../std/list.she#L235)_

### `List::sort_int`

Returns a sorted copy of `xs` in ascending order.

```she
fn List::sort_int(xs: [Int]) [Int]
```

_Defined at [`std/list.she:256`](../../std/list.she#L256)_
