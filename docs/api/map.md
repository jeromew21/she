# `std/map.she`

std/map.she - Generic open-addressing HashMap `Map[K, V]` (supports UFCS via `Map::*`)

```she
import "std/map.she";
```

## Types

### `Map[K, V]` (Struct)

```she
Map[K, V] :: struct {
    keys: [K],
    vals: [V],
    alive: [Bool],
    buckets: [Int],
    len_val: Int,
    cap_val: Int,
    used_val: Int,
}
```

_Defined at [`std/map.she:5`](https://github.com/jeromew21/she/blob/main/std/map.she#L5)_

## Functions

### `Map::new[K, V]`

Creates a new empty hash map `Map[K, V]`.

Maps can also be constructed directly with `Map{ ... }` literals:

```she
m := Map{ "apples": 3, "oranges": 5 };
empty := Map[String, Int]{};
count := m.get("apples") ?? 0;
```

```she
fn Map::new[K, V]() Map[K, V]
```

_Defined at [`std/map.she:24`](https://github.com/jeromew21/she/blob/main/std/map.she#L24)_

### `Map::len[K, V]`

```she
fn Map::len[K, V](m: Map[K, V]) Int
```

_Defined at [`std/map.she:37`](https://github.com/jeromew21/she/blob/main/std/map.she#L37)_

### `Map::set[K, V]`

```she
fn Map::set[K, V](m: Map[K, V], key: K, val: V)
```

_Defined at [`std/map.she:101`](https://github.com/jeromew21/she/blob/main/std/map.she#L101)_

### `Map::has[K, V]`

```she
fn Map::has[K, V](m: Map[K, V], key: K) Bool
```

_Defined at [`std/map.she:154`](https://github.com/jeromew21/she/blob/main/std/map.she#L154)_

### `Map::get[K, V]`

```she
fn Map::get[K, V](m: Map[K, V], key: K) ?V
```

_Defined at [`std/map.she:158`](https://github.com/jeromew21/she/blob/main/std/map.she#L158)_

### `Map::delete[K, V]`

```she
fn Map::delete[K, V](m: Map[K, V], key: K) Bool
```

_Defined at [`std/map.she:173`](https://github.com/jeromew21/she/blob/main/std/map.she#L173)_

### `Map::keys[K, V]`

```she
fn Map::keys[K, V](m: Map[K, V]) [K]
```

_Defined at [`std/map.she:183`](https://github.com/jeromew21/she/blob/main/std/map.she#L183)_
