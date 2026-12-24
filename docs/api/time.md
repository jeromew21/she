# `std/time.she`

std/time.she - Monotonic / wall-clock time, sleep, and UTC calendar DateTime helpers

```she
import "std/time.she";
```

## Types

### `DateTime` (Struct)

```she
DateTime :: struct {
    year: Int,
    month: Int,
    day: Int,
    hour: Int,
    minute: Int,
    second: Int,
    ms: Int,
}
```

_Defined at [`std/time.she:5`](https://github.com/jeromew21/she/blob/main/std/time.she#L5)_

## Functions

### `Time::now_ms`

Returns the current timestamp in milliseconds.

```she
fn Time::now_ms() Int
```

_Defined at [`std/time.she:16`](https://github.com/jeromew21/she/blob/main/std/time.she#L16)_

### `Time::sleep_ms`

Sleeps the current OS thread for `ms` milliseconds.

```she
fn Time::sleep_ms(ms: Int)
```

_Defined at [`std/time.she:21`](https://github.com/jeromew21/she/blob/main/std/time.she#L21)_

### `Time::from_unix_ms`

Converts a Unix timestamp in milliseconds to a UTC `DateTime`.

```she
fn Time::from_unix_ms(unix_ms: Int) DateTime
```

_Defined at [`std/time.she:54`](https://github.com/jeromew21/she/blob/main/std/time.she#L54)_

### `Time::to_unix_ms`

Converts a UTC `DateTime` to a Unix timestamp in milliseconds.

```she
fn Time::to_unix_ms(dt: DateTime) Int
```

_Defined at [`std/time.she:89`](https://github.com/jeromew21/she/blob/main/std/time.she#L89)_

### `Time::now_utc`

Returns the current UTC `DateTime`.

```she
fn Time::now_utc() DateTime
```

_Defined at [`std/time.she:106`](https://github.com/jeromew21/she/blob/main/std/time.she#L106)_

### `Time::format_iso`

Formats `dt` as ISO-8601 UTC (`YYYY-MM-DDTHH:MM:SSZ`).

```she
fn Time::format_iso(dt: DateTime) String
```

_Defined at [`std/time.she:111`](https://github.com/jeromew21/she/blob/main/std/time.she#L111)_

### `Time::format_iso_ms`

Formats `dt` as ISO-8601 UTC with milliseconds (`YYYY-MM-DDTHH:MM:SS.mmmZ`).

```she
fn Time::format_iso_ms(dt: DateTime) String
```

_Defined at [`std/time.she:116`](https://github.com/jeromew21/she/blob/main/std/time.she#L116)_

### `Time::parse_iso`

Parses an ISO-8601 date/time (`YYYY-MM-DD` or `YYYY-MM-DDTHH:MM:SS[.mmm][Z]`).

```she
import "std/time.she";

dt := try Time::parse_iso("2026-12-23T14:30:00Z");
print(Time::format_iso(dt));
```

```she
fn Time::parse_iso(s: String) DateTime ! Error
```

_Defined at [`std/time.she:143`](https://github.com/jeromew21/she/blob/main/std/time.she#L143)_
