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

```she
m := Map::new[String, Int]();
m.set("apples", 3);
count := m.get("apples") ?? 0;
```

```she
fn Map::new[K, V]() Map[K, V]
```

_Defined at [`std/map.she:22`](https://github.com/jeromew21/she/blob/main/std/map.she#L22)_

### `Map::len[K, V]`

```she
fn Map::len[K, V](m: Map[K, V]) Int
```

_Defined at [`std/map.she:35`](https://github.com/jeromew21/she/blob/main/std/map.she#L35)_

### `Map::set[K, V]`

```she
fn Map::set[K, V](m: Map[K, V], key: K, val: V)
```

_Defined at [`std/map.she:99`](https://github.com/jeromew21/she/blob/main/std/map.she#L99)_

### `Map::has[K, V]`

```she
fn Map::has[K, V](m: Map[K, V], key: K) Bool
```

_Defined at [`std/map.she:152`](https://github.com/jeromew21/she/blob/main/std/map.she#L152)_

### `Map::get[K, V]`

```she
fn Map::get[K, V](m: Map[K, V], key: K) ?V
```

_Defined at [`std/map.she:156`](https://github.com/jeromew21/she/blob/main/std/map.she#L156)_

### `Map::delete[K, V]`

```she
fn Map::delete[K, V](m: Map[K, V], key: K) Bool
```

_Defined at [`std/map.she:171`](https://github.com/jeromew21/she/blob/main/std/map.she#L171)_

### `Map::keys[K, V]`

```she
fn Map::keys[K, V](m: Map[K, V]) [K]
```

_Defined at [`std/map.she:181`](https://github.com/jeromew21/she/blob/main/std/map.she#L181)_
