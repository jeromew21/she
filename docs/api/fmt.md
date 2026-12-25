# `std/fmt.she`

std/fmt.she - Type-checked formatted printing and string formatting

Format specifiers follow `%[flags][width][.precision]verb` and are verified at compile time:

- **Verbs**: `%s` (`String`), `%c` (`Char`/`u8`), `%d`/`%i`/`%u`/`%x`/`%X`/`%o` (`Int`/`u8`/`u16`),
  `%f`/`%F`/`%g`/`%G`/`%e`/`%E` (`Double`), `%b` (`Bool`), `%v` (any type in `she` debug syntax),
  `%#v` (pretty multi-line debug), and `%%` (literal `%`).
- **Width & alignment**: `%10s` / `%8d` / `%8.2f` (right-aligned), `%-10s` / `%-6d` / `%-8.2f` (left-aligned),
  `%05d` / `%08.2f` (zero-padded).
- **Decimal precision**: `%.2f`, `%.4e`, `%.3g`, `%8.2f` (for floating-point verbs).
- **Signs & prefixes**: `%+d` / `%+.2f` (always show sign), `% d` (leading space for positives),
  `%#x` / `%#X` / `%#o` (`0x`/`0X`/`0` base prefix).

```she
import "std/fmt.she";
```

## Functions

### `Fmt::sprintf_impl`

```she
fn Fmt::sprintf_impl(fmt: String, argc: Int, raw_argv: Ptr[u8]) String
```

_Defined at [`std/fmt.she:126`](https://github.com/jeromew21/she/blob/main/std/fmt.she#L126)_

### `Fmt::printf_impl`

```she
fn Fmt::printf_impl(fmt: String, argc: Int, raw_argv: Ptr[u8])
```

_Defined at [`std/fmt.she:407`](https://github.com/jeromew21/she/blob/main/std/fmt.she#L407)_

### `Fmt::printf`

Prints a formatted string to standard output.

Supports `%s`, `%c`, `%d`/`%i`/`%u`/`%x`/`%X`/`%o`, `%f`/`%F`/`%g`/`%G`/`%e`/`%E`,
`%b`, `%v` (any type in `she` debug syntax), `%#v` (pretty multi-line debug), and `%%`,
with width/alignment (`%10s`, `%-10s`, `%05d`), signs (`%+d`), base prefixes (`%#x`),
and decimal precision (`%.2f`, `%8.2f`).

```she
import "std/fmt.she";

Fmt::printf("%-10s %05d %8.2f\n", "total", 42, 3.14159);
```

```she
fn Fmt::printf(fmt: String)
```

_Defined at [`std/fmt.she:426`](https://github.com/jeromew21/she/blob/main/std/fmt.she#L426)_

### `Fmt::sprintf`

Formats values according to `fmt` and returns the resulting `String`.

Supports `%s`, `%c`, `%d`/`%i`/`%u`/`%x`/`%X`/`%o`, `%f`/`%F`/`%g`/`%G`/`%e`/`%E`,
`%b`, `%v` (any type in `she` debug syntax), `%#v` (pretty multi-line debug), and `%%`,
with width/alignment (`%10s`, `%-10s`, `%05d`), signs (`%+d`), base prefixes (`%#x`),
and decimal precision (`%.2f`, `%8.2f`).

```she
import "std/fmt.she";

msg := Fmt::sprintf("%-8s = %6.2f", "pi", 3.14159);
```

```she
fn Fmt::sprintf(fmt: String) String
```

_Defined at [`std/fmt.she:442`](https://github.com/jeromew21/she/blob/main/std/fmt.she#L442)_

### `Fmt::debug[T]`

Formats any value `val` into its compact `she` debug representation (e.g. `Point { .x = 3, .y = 4 }`).

```she
fn Fmt::debug[T](val: T) String
```

_Defined at [`std/fmt.she:447`](https://github.com/jeromew21/she/blob/main/std/fmt.she#L447)_

### `Fmt::pretty[T]`

Formats any value `val` into an indented multi-line `she` debug representation.

```she
fn Fmt::pretty[T](val: T) String
```

_Defined at [`std/fmt.she:452`](https://github.com/jeromew21/she/blob/main/std/fmt.she#L452)_
