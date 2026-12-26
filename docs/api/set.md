# `std/set.she`

std/set.she - Generic hash set `Set[T]` backed by `Map[T, Bool]` (supports UFCS via `Set::*`)

```she
import "std/set.she";
```

## Types

### `Set[T]` (Struct)

```she
Set[T] :: struct {
    map: Map[T, Bool],
}
```

_Defined at [`std/set.she:5`](https://github.com/jeromew21/she/blob/main/std/set.she#L5)_

## Functions

### `Set::new[T]`

Creates an empty hash set `Set[T]`.

```she
s := Set::new[String]();
s.add("alpha");
if s.has("alpha") { println(s.len()); }
```

```she
fn Set::new[T]() Set[T]
```

_Defined at [`std/set.she:16`](https://github.com/jeromew21/she/blob/main/std/set.she#L16)_

### `Set::from_list[T]`

```she
fn Set::from_list[T](xs: [T]) Set[T]
```

_Defined at [`std/set.she:20`](https://github.com/jeromew21/she/blob/main/std/set.she#L20)_

### `Set::length[T]`

Returns the number of elements in `s`.

```she
fn Set::length[T](s: Set[T]) Int
```

_Defined at [`std/set.she:29`](https://github.com/jeromew21/she/blob/main/std/set.she#L29)_

### `Set::len[T]`

Alias for `Set::length`.

```she
fn Set::len[T](s: Set[T]) Int
```

_Defined at [`std/set.she:34`](https://github.com/jeromew21/she/blob/main/std/set.she#L34)_

### `Set::is_empty[T]`

```she
fn Set::is_empty[T](s: Set[T]) Bool
```

_Defined at [`std/set.she:38`](https://github.com/jeromew21/she/blob/main/std/set.she#L38)_

### `Set::add[T]`

```she
fn Set::add[T](s: Set[T], val: T)
```

_Defined at [`std/set.she:42`](https://github.com/jeromew21/she/blob/main/std/set.she#L42)_

### `Set::has[T]`

```she
fn Set::has[T](s: Set[T], val: T) Bool
```

_Defined at [`std/set.she:46`](https://github.com/jeromew21/she/blob/main/std/set.she#L46)_

### `Set::remove[T]`

```she
fn Set::remove[T](s: Set[T], val: T) Bool
```

_Defined at [`std/set.she:50`](https://github.com/jeromew21/she/blob/main/std/set.she#L50)_

### `Set::clear[T]`

```she
fn Set::clear[T](s: Set[T])
```

_Defined at [`std/set.she:54`](https://github.com/jeromew21/she/blob/main/std/set.she#L54)_

### `Set::to_list[T]`

```she
fn Set::to_list[T](s: Set[T]) [T]
```

_Defined at [`std/set.she:58`](https://github.com/jeromew21/she/blob/main/std/set.she#L58)_

### `Set::unite[T]`

```she
fn Set::unite[T](a: Set[T], b: Set[T]) Set[T]
```

_Defined at [`std/set.she:62`](https://github.com/jeromew21/she/blob/main/std/set.she#L62)_

### `Set::intersect[T]`

```she
fn Set::intersect[T](a: Set[T], b: Set[T]) Set[T]
```

_Defined at [`std/set.she:73`](https://github.com/jeromew21/she/blob/main/std/set.she#L73)_

### `Set::diff[T]`

```she
fn Set::diff[T](a: Set[T], b: Set[T]) Set[T]
```

_Defined at [`std/set.she:83`](https://github.com/jeromew21/she/blob/main/std/set.she#L83)_
