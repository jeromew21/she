# `std/deque.she`

std/deque.she - Generic O(1) double-ended queue (`Deque[T]`) backed by a growing ring buffer

Quick start:

```she
import "std/deque.she";

dq := Deque::new[Int]();
dq.push_back(2);
dq.push_front(1);
dq.push_back(3);
first := dq.pop_front(); // 1
last := dq.pop_back();   // 3
```

```she
import "std/deque.she";
```

## Types

### `Deque[T]` (Struct)

Double-ended queue with amortized O(1) `push_front`, `push_back`, `pop_front`, and `pop_back`.

```she
Deque[T] :: struct {
    buf: [?T],
    head: Int,
    len: Int,
    cap: Int,
}
```

_Defined at [`std/deque.she:18`](https://github.com/jeromew21/she/blob/main/std/deque.she#L18)_

## Functions

### `Deque::new[T]`

Creates a new empty `Deque[T]`.

```she
fn Deque::new[T]() Deque[T]
```

_Defined at [`std/deque.she:26`](https://github.com/jeromew21/she/blob/main/std/deque.she#L26)_

### `Deque::with_capacity[T]`

Creates a new empty `Deque[T]` with at least `initial_cap` slots.

```she
fn Deque::with_capacity[T](initial_cap: Int) Deque[T]
```

_Defined at [`std/deque.she:31`](https://github.com/jeromew21/she/blob/main/std/deque.she#L31)_

### `Deque::length[T]`

Returns the number of elements in the deque.

```she
fn Deque::length[T](d: Deque[T]) Int
```

_Defined at [`std/deque.she:43`](https://github.com/jeromew21/she/blob/main/std/deque.she#L43)_

### `Deque::is_empty[T]`

Returns `true` if the deque contains no elements.

```she
fn Deque::is_empty[T](d: Deque[T]) Bool
```

_Defined at [`std/deque.she:48`](https://github.com/jeromew21/she/blob/main/std/deque.she#L48)_

### `Deque::push_back[T]`

Appends `val` to the back of the deque in amortized O(1).

```she
fn Deque::push_back[T](d: Deque[T], val: T)
```

_Defined at [`std/deque.she:69`](https://github.com/jeromew21/she/blob/main/std/deque.she#L69)_

### `Deque::push_front[T]`

Prepends `val` to the front of the deque in amortized O(1).

```she
fn Deque::push_front[T](d: Deque[T], val: T)
```

_Defined at [`std/deque.she:79`](https://github.com/jeromew21/she/blob/main/std/deque.she#L79)_

### `Deque::pop_front[T]`

Removes and returns the front element, or `null` if empty.

```she
fn Deque::pop_front[T](d: Deque[T]) ?T
```

_Defined at [`std/deque.she:89`](https://github.com/jeromew21/she/blob/main/std/deque.she#L89)_

### `Deque::pop_back[T]`

Removes and returns the back element, or `null` if empty.

```she
fn Deque::pop_back[T](d: Deque[T]) ?T
```

_Defined at [`std/deque.she:99`](https://github.com/jeromew21/she/blob/main/std/deque.she#L99)_

### `Deque::front[T]`

Peeks at the front element without removing it, or `null` if empty.

```she
fn Deque::front[T](d: Deque[T]) ?T
```

_Defined at [`std/deque.she:109`](https://github.com/jeromew21/she/blob/main/std/deque.she#L109)_

### `Deque::back[T]`

Peeks at the back element without removing it, or `null` if empty.

```she
fn Deque::back[T](d: Deque[T]) ?T
```

_Defined at [`std/deque.she:115`](https://github.com/jeromew21/she/blob/main/std/deque.she#L115)_

### `Deque::get[T]`

Returns the element at logical index `i`, or `null` if out of bounds.

```she
fn Deque::get[T](d: Deque[T], i: Int) ?T
```

_Defined at [`std/deque.she:122`](https://github.com/jeromew21/she/blob/main/std/deque.she#L122)_

### `Deque::clear[T]`

Removes all elements from the deque.

```she
fn Deque::clear[T](d: Deque[T])
```

_Defined at [`std/deque.she:128`](https://github.com/jeromew21/she/blob/main/std/deque.she#L128)_

### `Deque::to_list[T]`

Copies the deque's elements from front to back into a new `[T]`.

```she
fn Deque::to_list[T](d: Deque[T]) [T]
```

_Defined at [`std/deque.she:137`](https://github.com/jeromew21/she/blob/main/std/deque.she#L137)_
