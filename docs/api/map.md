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

_Defined at [`std/map.she:5`](../../std/map.she#L5)_

## Functions

### `Map::new[K, V]`

```she
fn Map::new[K, V]() Map[K, V]
```

_Defined at [`std/map.she:13`](../../std/map.she#L13)_

### `Map::len[K, V]`

```she
fn Map::len[K, V](m: Map[K, V]) Int
```

_Defined at [`std/map.she:26`](../../std/map.she#L26)_

### `map_rehash[K, V]`

```she
fn map_rehash[K, V](m: Map[K, V])
```

_Defined at [`std/map.she:30`](../../std/map.she#L30)_

### `Map::set[K, V]`

```she
fn Map::set[K, V](m: Map[K, V], key: K, val: V)
```

_Defined at [`std/map.she:59`](../../std/map.she#L59)_

### `map_find_bucket[K, V]`

```she
fn map_find_bucket[K, V](m: Map[K, V], key: K) Int
```

_Defined at [`std/map.she:94`](../../std/map.she#L94)_

### `Map::has[K, V]`

```she
fn Map::has[K, V](m: Map[K, V], key: K) Bool
```

_Defined at [`std/map.she:106`](../../std/map.she#L106)_

### `Map::get[K, V]`

```she
fn Map::get[K, V](m: Map[K, V], key: K) ?V
```

_Defined at [`std/map.she:110`](../../std/map.she#L110)_

### `Map::get_or[K, V]`

```she
fn Map::get_or[K, V](m: Map[K, V], key: K, fallback: V) V
```

_Defined at [`std/map.she:116`](../../std/map.she#L116)_

### `Map::delete[K, V]`

```she
fn Map::delete[K, V](m: Map[K, V], key: K) Bool
```

_Defined at [`std/map.she:122`](../../std/map.she#L122)_

### `Map::keys[K, V]`

```she
fn Map::keys[K, V](m: Map[K, V]) [K]
```

_Defined at [`std/map.she:132`](../../std/map.she#L132)_
