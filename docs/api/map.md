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

### `Map::length[K, V]`

Returns the number of entries in `m`.

```she
fn Map::length[K, V](m: Map[K, V]) Int
```

_Defined at [`std/map.she:38`](https://github.com/jeromew21/she/blob/main/std/map.she#L38)_

### `Map::len[K, V]`

Alias for `Map::length`.

```she
fn Map::len[K, V](m: Map[K, V]) Int
```

_Defined at [`std/map.she:43`](https://github.com/jeromew21/she/blob/main/std/map.she#L43)_

### `Map::is_empty[K, V]`

Returns `true` if `m` contains no entries.

```she
fn Map::is_empty[K, V](m: Map[K, V]) Bool
```

_Defined at [`std/map.she:48`](https://github.com/jeromew21/she/blob/main/std/map.she#L48)_

### `Map::set[K, V]`

```she
fn Map::set[K, V](m: Map[K, V], key: K, val: V)
```

_Defined at [`std/map.she:112`](https://github.com/jeromew21/she/blob/main/std/map.she#L112)_

### `Map::has[K, V]`

```she
fn Map::has[K, V](m: Map[K, V], key: K) Bool
```

_Defined at [`std/map.she:165`](https://github.com/jeromew21/she/blob/main/std/map.she#L165)_

### `Map::get[K, V]`

```she
fn Map::get[K, V](m: Map[K, V], key: K) ?V
```

_Defined at [`std/map.she:169`](https://github.com/jeromew21/she/blob/main/std/map.she#L169)_

### `Map::delete[K, V]`

```she
fn Map::delete[K, V](m: Map[K, V], key: K) Bool
```

_Defined at [`std/map.she:184`](https://github.com/jeromew21/she/blob/main/std/map.she#L184)_

### `Map::clear[K, V]`

Removes all entries from `m`.

```she
fn Map::clear[K, V](m: Map[K, V])
```

_Defined at [`std/map.she:195`](https://github.com/jeromew21/she/blob/main/std/map.she#L195)_

### `Map::keys[K, V]`

Returns a list of all active keys in `m`.

```she
fn Map::keys[K, V](m: Map[K, V]) [K]
```

_Defined at [`std/map.she:207`](https://github.com/jeromew21/she/blob/main/std/map.she#L207)_

### `Map::values[K, V]`

Returns a list of all active values in `m`.

```she
fn Map::values[K, V](m: Map[K, V]) [V]
```

_Defined at [`std/map.she:218`](https://github.com/jeromew21/she/blob/main/std/map.she#L218)_
