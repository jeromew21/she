# `std/cli.she`

std/cli.she - Command-line flag, subcommand, and `@[flag]` / `@[arg]` reflection-based argument parser

Quick start:

```she
import "std/cli.she";
import "std/os.she";

ServerArgs :: struct {
    @[flag = "port", short = "p", help = "Port to listen on"]
    port: Int = 8080,
    @[flag = "verbose", short = "v", help = "Enable verbose logging"]
    verbose: Bool = false,
}

cfg: ServerArgs = {};
cfg = try Cli::bind(Os::args()[1..], cfg);
```

```she
import "std/cli.she";
```

## Types

### `FlagDef` (Struct)

Flag definition registered on a `FlagSet`.

```she
FlagDef :: struct {
    name: String,
    short_name: String,
    kind: String, // "str", "int", "bool"
    help: String,
    default_val: String,
    required: Bool,
}
```

_Defined at [`std/cli.she:26`](https://github.com/jeromew21/she/blob/main/std/cli.she#L26)_

### `FlagSet` (Struct)

Imperative CLI flag and positional argument parser.

```she
FlagSet :: struct {
    prog_name: String,
    description: String,
    defs: [FlagDef],
    values: Map[String, String],
    positionals: [String],
    seen: Map[String, Bool],
}
```

_Defined at [`std/cli.she:36`](https://github.com/jeromew21/she/blob/main/std/cli.she#L36)_

### `Cli` (Struct)

Namespace for reflection-based CLI struct binding.

```she
Cli :: struct {}
```

_Defined at [`std/cli.she:252`](https://github.com/jeromew21/she/blob/main/std/cli.she#L252)_

## Functions

### `FlagSet::new`

Creates a new `FlagSet` for a program or subcommand.

```she
fn FlagSet::new(prog_name: String, description: String) FlagSet
```

_Defined at [`std/cli.she:46`](https://github.com/jeromew21/she/blob/main/std/cli.she#L46)_

### `FlagSet::str_flag`

Registers a string flag (e.g. `--host` / `-h`).

```she
fn FlagSet::str_flag(fs: FlagSet, name: String, short_name: String, default_val: String, help: String)
```

_Defined at [`std/cli.she:59`](https://github.com/jeromew21/she/blob/main/std/cli.she#L59)_

### `FlagSet::int_flag`

Registers an integer flag (e.g. `--port` / `-p`).

```she
fn FlagSet::int_flag(fs: FlagSet, name: String, short_name: String, default_val: Int, help: String)
```

_Defined at [`std/cli.she:66`](https://github.com/jeromew21/she/blob/main/std/cli.she#L66)_

### `FlagSet::bool_flag`

Registers a boolean flag (e.g. `--verbose` / `-v`).

```she
fn FlagSet::bool_flag(fs: FlagSet, name: String, short_name: String, default_val: Bool, help: String)
```

_Defined at [`std/cli.she:74`](https://github.com/jeromew21/she/blob/main/std/cli.she#L74)_

### `FlagSet::parse`

Parses a list of arguments (pass `Os::args()[1..]` to skip the executable name).

```she
fn FlagSet::parse(fs: FlagSet, argv: [String]) Bool ! Error
```

_Defined at [`std/cli.she:94`](https://github.com/jeromew21/she/blob/main/std/cli.she#L94)_

### `FlagSet::get_str`

Returns the parsed string value of flag `name`.

```she
fn FlagSet::get_str(fs: FlagSet, name: String) String
```

_Defined at [`std/cli.she:183`](https://github.com/jeromew21/she/blob/main/std/cli.she#L183)_

### `FlagSet::get_int`

Returns the parsed integer value of flag `name`.

```she
fn FlagSet::get_int(fs: FlagSet, name: String) Int
```

_Defined at [`std/cli.she:188`](https://github.com/jeromew21/she/blob/main/std/cli.she#L188)_

### `FlagSet::get_bool`

Returns the parsed boolean value of flag `name`.

```she
fn FlagSet::get_bool(fs: FlagSet, name: String) Bool
```

_Defined at [`std/cli.she:193`](https://github.com/jeromew21/she/blob/main/std/cli.she#L193)_

### `FlagSet::was_set`

Returns true if flag `name` was explicitly supplied on the command line.

```she
fn FlagSet::was_set(fs: FlagSet, name: String) Bool
```

_Defined at [`std/cli.she:199`](https://github.com/jeromew21/she/blob/main/std/cli.she#L199)_

### `FlagSet::args`

Returns all positional arguments collected during `parse`.

```she
fn FlagSet::args(fs: FlagSet) [String]
```

_Defined at [`std/cli.she:204`](https://github.com/jeromew21/she/blob/main/std/cli.she#L204)_

### `FlagSet::usage`

Generates a formatted `--help` usage string for the `FlagSet`.

```she
fn FlagSet::usage(fs: FlagSet) String
```

_Defined at [`std/cli.she:209`](https://github.com/jeromew21/she/blob/main/std/cli.she#L209)_

### `Cli::bind[T]`

Binds CLI flags and positional arguments into struct `out` using `@[flag]`, `@[short]`, `@[arg]`, and `@[required]` attributes.
Pass `argv` without the executable name (or slice `Os::args()[1..]`).

```she
fn Cli::bind[T](argv: [String], out: T) T ! Error
```

_Defined at [`std/cli.she:256`](https://github.com/jeromew21/she/blob/main/std/cli.she#L256)_

### `Cli::bind_args[T]`

Convenience wrapper for `Cli::bind(Os::args()[1..], out)`.

```she
fn Cli::bind_args[T](out: T) T ! Error
```

_Defined at [`std/cli.she:390`](https://github.com/jeromew21/she/blob/main/std/cli.she#L390)_

### `Cli::usage[T]`

Generates a `--help` usage string from a struct's `@[flag]`, `@[short]`, `@[arg]`, and `@[help]` attributes.

```she
fn Cli::usage[T](prog_name: String, description: String) String
```

_Defined at [`std/cli.she:399`](https://github.com/jeromew21/she/blob/main/std/cli.she#L399)_
