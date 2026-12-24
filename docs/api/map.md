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
    meta: [Int],
}
```

_Defined at [`std/map.she:5`](https://github.com/jeromew21/she/blob/main/std/map.she#L5)_

## Functions

### `Map::new[K, V]`

Creates a new empty hash map `Map[K, V]`.

```she
m := Map::new[String, Int]();
m.set("apples", 3);
count := m.get("apples") ?? 0;
```

```she
fn Map::new[K, V]() Map[K, V]
```

_Defined at [`std/map.she:20`](https://github.com/jeromew21/she/blob/main/std/map.she#L20)_

### `Map::len[K, V]`

```she
fn Map::len[K, V](m: Map[K, V]) Int
```

_Defined at [`std/map.she:33`](https://github.com/jeromew21/she/blob/main/std/map.she#L33)_

### `Map::set[K, V]`

```she
fn Map::set[K, V](m: Map[K, V], key: K, val: V)
```

_Defined at [`std/map.she:66`](https://github.com/jeromew21/she/blob/main/std/map.she#L66)_

### `Map::has[K, V]`

```she
fn Map::has[K, V](m: Map[K, V], key: K) Bool
```

_Defined at [`std/map.she:113`](https://github.com/jeromew21/she/blob/main/std/map.she#L113)_

### `Map::get[K, V]`

```she
fn Map::get[K, V](m: Map[K, V], key: K) ?V
```

_Defined at [`std/map.she:117`](https://github.com/jeromew21/she/blob/main/std/map.she#L117)_

### `Map::delete[K, V]`

```she
fn Map::delete[K, V](m: Map[K, V], key: K) Bool
```

_Defined at [`std/map.she:123`](https://github.com/jeromew21/she/blob/main/std/map.she#L123)_

### `Map::keys[K, V]`

```she
fn Map::keys[K, V](m: Map[K, V]) [K]
```

_Defined at [`std/map.she:133`](https://github.com/jeromew21/she/blob/main/std/map.she#L133)_
