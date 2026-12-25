# `std/csv.she`

std/csv.she - RFC 4180 CSV / TSV parser and serializer

Quick start:

```she
import "std/csv.she";

rows := try Csv::parse("name,score\nAda,99\nGrace,100\n");
records := try Csv::parse_with_headers("name,score\nAda,99\n");
text := Csv::stringify(rows);
```

```she
import "std/csv.she";
```

## Types

### `Csv` (Struct)

Namespace for CSV parsing and serialization.

```she
Csv :: struct {}
```

_Defined at [`std/csv.she:18`](https://github.com/jeromew21/she/blob/main/std/csv.she#L18)_

## Functions

### `Csv::parse_delim`

Parses CSV text using custom single-byte delimiter `delim` (e.g. `","` or `"\t"`).

```she
fn Csv::parse_delim(src: String, delim: String) [[String]] ! Error
```

_Defined at [`std/csv.she:21`](https://github.com/jeromew21/she/blob/main/std/csv.she#L21)_

### `Csv::parse`

Parses comma-separated RFC 4180 CSV text into rows of string fields.

```she
fn Csv::parse(src: String) [[String]] ! Error
```

_Defined at [`std/csv.she:99`](https://github.com/jeromew21/she/blob/main/std/csv.she#L99)_

### `Csv::parse_with_headers`

Parses CSV text using the first row as column headers, returning a list of `Map[String, String]` records.

```she
fn Csv::parse_with_headers(src: String) [Map[String, String]] ! Error
```

_Defined at [`std/csv.she:104`](https://github.com/jeromew21/she/blob/main/std/csv.she#L104)_

### `Csv::stringify_delim`

Serializes rows of strings into CSV text using a custom delimiter.

```she
fn Csv::stringify_delim(rows: [[String]], delim: String) String
```

_Defined at [`std/csv.she:148`](https://github.com/jeromew21/she/blob/main/std/csv.she#L148)_

### `Csv::stringify`

Serializes rows of strings into standard comma-separated RFC 4180 CSV text.

```she
fn Csv::stringify(rows: [[String]]) String
```

_Defined at [`std/csv.she:163`](https://github.com/jeromew21/she/blob/main/std/csv.she#L163)_
