# `std/heap.she`

std/heap.she - Generic binary min-heap / priority queue (`Heap[T: Ordered]`)

Quick start:

```she
import "std/heap.she";

h := Heap::new[Int]();
h.push(30);
h.push(10);
h.push(20);
smallest := h.pop(); // 10
```

```she
import "std/heap.she";
```

## Types

### `Heap[T: Ordered]` (Struct)

Generic binary min-heap for any type implementing `Ordered` (including `Int`, `Double`, `String`, `Char`, and custom structs with `op_cmp`).

```she
Heap[T: Ordered] :: struct {
    data: [T],
}
```

_Defined at [`std/heap.she:17`](https://github.com/jeromew21/she/blob/main/std/heap.she#L17)_

## Functions

### `Heap::new[T: Ordered]`

Creates a new empty min-heap.

```she
fn Heap::new[T: Ordered]() Heap[T]
```

_Defined at [`std/heap.she:22`](https://github.com/jeromew21/she/blob/main/std/heap.she#L22)_

### `Heap::from_list[T: Ordered]`

Builds a min-heap from an existing list in O(n log n).

```she
fn Heap::from_list[T: Ordered](items: [T]) Heap[T]
```

_Defined at [`std/heap.she:28`](https://github.com/jeromew21/she/blob/main/std/heap.she#L28)_

### `Heap::length[T: Ordered]`

Returns the number of elements in the heap.

```she
fn Heap::length[T: Ordered](h: Heap[T]) Int
```

_Defined at [`std/heap.she:37`](https://github.com/jeromew21/she/blob/main/std/heap.she#L37)_

### `Heap::len[T: Ordered]`

Returns the number of elements in the heap (alias for `Heap::length`).

```she
fn Heap::len[T: Ordered](h: Heap[T]) Int
```

_Defined at [`std/heap.she:42`](https://github.com/jeromew21/she/blob/main/std/heap.she#L42)_

### `Heap::is_empty[T: Ordered]`

Returns `true` if the heap is empty.

```she
fn Heap::is_empty[T: Ordered](h: Heap[T]) Bool
```

_Defined at [`std/heap.she:47`](https://github.com/jeromew21/she/blob/main/std/heap.she#L47)_

### `Heap::peek[T: Ordered]`

Peeks at the minimum element without removing it, or `null` if empty.

```she
fn Heap::peek[T: Ordered](h: Heap[T]) ?T
```

_Defined at [`std/heap.she:52`](https://github.com/jeromew21/she/blob/main/std/heap.she#L52)_

### `Heap::push[T: Ordered]`

Inserts `val` into the heap in O(log n).

```she
fn Heap::push[T: Ordered](h: Heap[T], val: T)
```

_Defined at [`std/heap.she:58`](https://github.com/jeromew21/she/blob/main/std/heap.she#L58)_

### `Heap::pop[T: Ordered]`

Removes and returns the minimum element in O(log n), or `null` if empty.

```she
fn Heap::pop[T: Ordered](h: Heap[T]) ?T
```

_Defined at [`std/heap.she:75`](https://github.com/jeromew21/she/blob/main/std/heap.she#L75)_

### `Heap::clear[T: Ordered]`

Removes all elements from the heap.

```she
fn Heap::clear[T: Ordered](h: Heap[T])
```

_Defined at [`std/heap.she:109`](https://github.com/jeromew21/she/blob/main/std/heap.she#L109)_

### `Heap::drain_sorted[T: Ordered]`

Drains the heap into a newly sorted ascending `[T]`.

```she
fn Heap::drain_sorted[T: Ordered](h: Heap[T]) [T]
```

_Defined at [`std/heap.she:114`](https://github.com/jeromew21/she/blob/main/std/heap.she#L114)_
