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

_Defined at [`std/time.she:4`](https://github.com/jeromew21/she/blob/main/std/time.she#L4)_

## Functions

### `Time::now_ms`

Returns the current timestamp in milliseconds.

```she
fn Time::now_ms() Int
```

_Defined at [`std/time.she:15`](https://github.com/jeromew21/she/blob/main/std/time.she#L15)_

### `Time::sleep_ms`

Sleeps the current OS thread for `ms` milliseconds.

```she
fn Time::sleep_ms(ms: Int)
```

_Defined at [`std/time.she:20`](https://github.com/jeromew21/she/blob/main/std/time.she#L20)_

### `Time::from_unix_ms`

Converts a Unix timestamp in milliseconds to a UTC `DateTime`.

```she
fn Time::from_unix_ms(unix_ms: Int) DateTime
```

_Defined at [`std/time.she:53`](https://github.com/jeromew21/she/blob/main/std/time.she#L53)_

### `Time::to_unix_ms`

Converts a UTC `DateTime` to a Unix timestamp in milliseconds.

```she
fn Time::to_unix_ms(dt: DateTime) Int
```

_Defined at [`std/time.she:88`](https://github.com/jeromew21/she/blob/main/std/time.she#L88)_

### `Time::now_utc`

Returns the current UTC `DateTime`.

```she
fn Time::now_utc() DateTime
```

_Defined at [`std/time.she:105`](https://github.com/jeromew21/she/blob/main/std/time.she#L105)_

### `Time::format_iso`

Formats `dt` as ISO-8601 UTC (`YYYY-MM-DDTHH:MM:SSZ`).

```she
fn Time::format_iso(dt: DateTime) String
```

_Defined at [`std/time.she:110`](https://github.com/jeromew21/she/blob/main/std/time.she#L110)_

### `Time::format_iso_ms`

Formats `dt` as ISO-8601 UTC with milliseconds (`YYYY-MM-DDTHH:MM:SS.mmmZ`).

```she
fn Time::format_iso_ms(dt: DateTime) String
```

_Defined at [`std/time.she:115`](https://github.com/jeromew21/she/blob/main/std/time.she#L115)_

### `Time::parse_iso`

Parses an ISO-8601 date/time (`YYYY-MM-DD` or `YYYY-MM-DDTHH:MM:SS[.mmm][Z]`).

```she
import "std/time.she";

dt := try Time::parse_iso("2026-12-23T14:30:00Z");
print(Time::format_iso(dt));
```

```she
fn Time::parse_iso(s: String) DateTime ! String
```

_Defined at [`std/time.she:142`](https://github.com/jeromew21/she/blob/main/std/time.she#L142)_
