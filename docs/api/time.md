# `std/time.she`

std/time.she - Monotonic / wall-clock time and sleep helpers

```she
import "std/time.she";
```

## Functions

### `Time::now_ms`

Returns the current timestamp in milliseconds.

```she
fn Time::now_ms() Int
```

_Defined at [`std/time.she:4`](../../std/time.she#L4)_

### `Time::sleep_ms`

Sleeps the current OS thread for `ms` milliseconds.

```she
fn Time::sleep_ms(ms: Int)
```

_Defined at [`std/time.she:9`](../../std/time.she#L9)_
