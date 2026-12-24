# `std/fmt.she`

std/fmt.she - Type-checked formatted printing and string formatting

```she
import "std/fmt.she";
```

## Functions

### `Fmt::printf`

Prints a formatted string to standard output.

Supports `%s` (String), `%d` (Int/u8/u16), `%f` (Double), `%b` (Bool),
`%c` (Char), `%v` (any scalar), and `%%`.

```she
import "std/fmt.she";

Fmt::printf("hello %s (%d)\n", "world", 42);
```

```she
fn Fmt::printf(fmt: String)
```

_Defined at [`std/fmt.she:13`](https://github.com/jeromew21/she/blob/main/std/fmt.she#L13)_

### `Fmt::sprintf`

Formats values according to `fmt` and returns the resulting `String`.

Supports `%s` (String), `%d` (Int/u8/u16), `%f` (Double), `%b` (Bool),
`%c` (Char), `%v` (any scalar), and `%%`.

```she
import "std/fmt.she";

msg := Fmt::sprintf("%s=%d", "count", 3);
```

```she
fn Fmt::sprintf(fmt: String) String
```

_Defined at [`std/fmt.she:27`](https://github.com/jeromew21/she/blob/main/std/fmt.she#L27)_
