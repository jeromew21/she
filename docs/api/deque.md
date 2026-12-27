# `std/deque.she`

std/deque.she - Generic O(1) double-ended queue (`Deque[T]`)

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
Note: `T` must be a non-optional type (since `pop_front`/`pop_back`/`get` return `?T`).

```she
Deque[T] :: struct {
    front_buf: [T],
    back_buf: [T],
}
```

_Defined at [`std/deque.she:19`](https://github.com/jeromew21/she/blob/main/std/deque.she#L19)_

## Functions

### `Deque::new[T]`

Creates a new empty `Deque[T]`.

```she
fn Deque::new[T]() Deque[T]
```

_Defined at [`std/deque.she:25`](https://github.com/jeromew21/she/blob/main/std/deque.she#L25)_

### `Deque::with_capacity[T]`

Creates a new empty `Deque[T]` (capacity hint kept for API compatibility).

```she
fn Deque::with_capacity[T](initial_cap: Int) Deque[T]
```

_Defined at [`std/deque.she:31`](https://github.com/jeromew21/she/blob/main/std/deque.she#L31)_

### `Deque::length[T]`

Returns the number of elements in the deque.

```she
fn Deque::length[T](d: Deque[T]) Int
```

_Defined at [`std/deque.she:36`](https://github.com/jeromew21/she/blob/main/std/deque.she#L36)_

### `Deque::len[T]`

Returns the number of elements in the deque (alias for `Deque::length`).

```she
fn Deque::len[T](d: Deque[T]) Int
```

_Defined at [`std/deque.she:41`](https://github.com/jeromew21/she/blob/main/std/deque.she#L41)_

### `Deque::is_empty[T]`

Returns `true` if the deque contains no elements.

```she
fn Deque::is_empty[T](d: Deque[T]) Bool
```

_Defined at [`std/deque.she:46`](https://github.com/jeromew21/she/blob/main/std/deque.she#L46)_

### `Deque::push_back[T]`

Appends `val` to the back of the deque in amortized O(1).

```she
fn Deque::push_back[T](d: Deque[T], val: T)
```

_Defined at [`std/deque.she:75`](https://github.com/jeromew21/she/blob/main/std/deque.she#L75)_

### `Deque::push_front[T]`

Prepends `val` to the front of the deque in amortized O(1).

```she
fn Deque::push_front[T](d: Deque[T], val: T)
```

_Defined at [`std/deque.she:80`](https://github.com/jeromew21/she/blob/main/std/deque.she#L80)_

### `Deque::pop_front[T]`

Removes and returns the front element, or `null` if empty.

```she
fn Deque::pop_front[T](d: Deque[T]) ?T
```

_Defined at [`std/deque.she:85`](https://github.com/jeromew21/she/blob/main/std/deque.she#L85)_

### `Deque::pop_back[T]`

Removes and returns the back element, or `null` if empty.

```she
fn Deque::pop_back[T](d: Deque[T]) ?T
```

_Defined at [`std/deque.she:95`](https://github.com/jeromew21/she/blob/main/std/deque.she#L95)_

### `Deque::front[T]`

Peeks at the front element without removing it, or `null` if empty.

```she
fn Deque::front[T](d: Deque[T]) ?T
```

_Defined at [`std/deque.she:105`](https://github.com/jeromew21/she/blob/main/std/deque.she#L105)_

### `Deque::back[T]`

Peeks at the back element without removing it, or `null` if empty.

```she
fn Deque::back[T](d: Deque[T]) ?T
```

_Defined at [`std/deque.she:113`](https://github.com/jeromew21/she/blob/main/std/deque.she#L113)_

### `Deque::get[T]`

Returns the element at logical index `i`, or `null` if out of bounds.

```she
fn Deque::get[T](d: Deque[T], i: Int) ?T
```

_Defined at [`std/deque.she:121`](https://github.com/jeromew21/she/blob/main/std/deque.she#L121)_

### `Deque::clear[T]`

Removes all elements from the deque.

```she
fn Deque::clear[T](d: Deque[T])
```

_Defined at [`std/deque.she:132`](https://github.com/jeromew21/she/blob/main/std/deque.she#L132)_

### `Deque::to_list[T]`

Copies the deque's elements from front to back into a new `[T]`.

```she
fn Deque::to_list[T](d: Deque[T]) [T]
```

_Defined at [`std/deque.she:138`](https://github.com/jeromew21/she/blob/main/std/deque.she#L138)_
