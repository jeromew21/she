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

### `Set::len[T]`

```she
fn Set::len[T](s: Set[T]) Int
```

_Defined at [`std/set.she:28`](https://github.com/jeromew21/she/blob/main/std/set.she#L28)_

### `Set::is_empty[T]`

```she
fn Set::is_empty[T](s: Set[T]) Bool
```

_Defined at [`std/set.she:32`](https://github.com/jeromew21/she/blob/main/std/set.she#L32)_

### `Set::add[T]`

```she
fn Set::add[T](s: Set[T], val: T)
```

_Defined at [`std/set.she:36`](https://github.com/jeromew21/she/blob/main/std/set.she#L36)_

### `Set::has[T]`

```she
fn Set::has[T](s: Set[T], val: T) Bool
```

_Defined at [`std/set.she:40`](https://github.com/jeromew21/she/blob/main/std/set.she#L40)_

### `Set::remove[T]`

```she
fn Set::remove[T](s: Set[T], val: T) Bool
```

_Defined at [`std/set.she:44`](https://github.com/jeromew21/she/blob/main/std/set.she#L44)_

### `Set::clear[T]`

```she
fn Set::clear[T](s: Set[T])
```

_Defined at [`std/set.she:48`](https://github.com/jeromew21/she/blob/main/std/set.she#L48)_

### `Set::to_list[T]`

```she
fn Set::to_list[T](s: Set[T]) [T]
```

_Defined at [`std/set.she:52`](https://github.com/jeromew21/she/blob/main/std/set.she#L52)_

### `Set::unite[T]`

```she
fn Set::unite[T](a: Set[T], b: Set[T]) Set[T]
```

_Defined at [`std/set.she:56`](https://github.com/jeromew21/she/blob/main/std/set.she#L56)_

### `Set::intersect[T]`

```she
fn Set::intersect[T](a: Set[T], b: Set[T]) Set[T]
```

_Defined at [`std/set.she:67`](https://github.com/jeromew21/she/blob/main/std/set.she#L67)_

### `Set::diff[T]`

```she
fn Set::diff[T](a: Set[T], b: Set[T]) Set[T]
```

_Defined at [`std/set.she:77`](https://github.com/jeromew21/she/blob/main/std/set.she#L77)_
