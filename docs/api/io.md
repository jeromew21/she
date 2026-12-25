# `std/io.she`

std/io.she - Streaming I/O interfaces (`Reader`, `Writer`), files, buffered readers/writers, and standard streams

Quick start:

```she
import "std/io.she";

f := try File::open("notes.txt");
defer f.close();
br := BufferedReader::new(f);
while true {
    line := try br.read_line();
    if line == null { break; }
    println(line ?? "");
}
```

```she
import "std/io.she";
```

## Types

### `Reader` (Interface)

Structural interface for streaming byte/string readers.
Returns an empty string (`""`) on EOF.

```she
Reader :: interface {
    fn read(self, max_bytes: Int) String ! Error;
}
```

_Defined at [`std/io.she:22`](https://github.com/jeromew21/she/blob/main/std/io.she#L22)_

### `Writer` (Interface)

Structural interface for streaming byte/string writers.
Returns the number of bytes written.

```she
Writer :: interface {
    fn write(self, data: String) Int ! Error;
}
```

_Defined at [`std/io.she:28`](https://github.com/jeromew21/she/blob/main/std/io.she#L28)_

### `File` (Struct)

Streaming file handle backed by C `FILE*`. Satisfies both `Reader` and `Writer`.

```she
File :: struct {
    handle: Ptr[u8],
    path: String,
    closed: Bool,
    owned: Bool,
}
```

_Defined at [`std/io.she:46`](https://github.com/jeromew21/she/blob/main/std/io.she#L46)_

### `MemoryReader` (Struct)

In-memory `Reader` over a `String`.

```she
MemoryReader :: struct {
    data: String,
    pos: Int,
}
```

_Defined at [`std/io.she:176`](https://github.com/jeromew21/she/blob/main/std/io.she#L176)_

### `MemoryWriter` (Struct)

In-memory `Writer` backed by a `StringBuilder`.

```she
MemoryWriter :: struct {
    sb: StringBuilder,
}
```

_Defined at [`std/io.she:202`](https://github.com/jeromew21/she/blob/main/std/io.she#L202)_

### `BufferedReader` (Struct)

Buffered line-and-chunk reader wrapping any `Reader`.

```she
BufferedReader :: struct {
    inner: Reader,
    buf: String,
    pos: Int,
    chunk_size: Int,
    eof: Bool,
}
```

_Defined at [`std/io.she:224`](https://github.com/jeromew21/she/blob/main/std/io.she#L224)_

### `BufferedWriter` (Struct)

Buffered writer wrapping any `Writer`.

```she
BufferedWriter :: struct {
    inner: Writer,
    sb: StringBuilder,
    cap: Int,
}
```

_Defined at [`std/io.she:309`](https://github.com/jeromew21/she/blob/main/std/io.she#L309)_

## Functions

### `File::open`

```she
fn File::open(path: String) File ! Error
```

_Defined at [`std/io.she:55`](https://github.com/jeromew21/she/blob/main/std/io.she#L55)_

### `File::create`

```she
fn File::create(path: String) File ! Error
```

_Defined at [`std/io.she:69`](https://github.com/jeromew21/she/blob/main/std/io.she#L69)_

### `File::append`

```she
fn File::append(path: String) File ! Error
```

_Defined at [`std/io.she:83`](https://github.com/jeromew21/she/blob/main/std/io.she#L83)_

### `File::read`

```she
fn File::read(f: File, max_bytes: Int) String ! Error
```

_Defined at [`std/io.she:97`](https://github.com/jeromew21/she/blob/main/std/io.she#L97)_

### `File::write`

```she
fn File::write(f: File, data: String) Int ! Error
```

_Defined at [`std/io.she:117`](https://github.com/jeromew21/she/blob/main/std/io.she#L117)_

### `File::flush`

```she
fn File::flush(f: File) Bool ! Error
```

_Defined at [`std/io.she:132`](https://github.com/jeromew21/she/blob/main/std/io.she#L132)_

### `File::close`

```she
fn File::close(f: File)
```

_Defined at [`std/io.she:144`](https://github.com/jeromew21/she/blob/main/std/io.she#L144)_

### `Io::stdin`

```she
fn Io::stdin() File
```

_Defined at [`std/io.she:156`](https://github.com/jeromew21/she/blob/main/std/io.she#L156)_

### `Io::stdout`

```she
fn Io::stdout() File
```

_Defined at [`std/io.she:163`](https://github.com/jeromew21/she/blob/main/std/io.she#L163)_

### `Io::stderr`

```she
fn Io::stderr() File
```

_Defined at [`std/io.she:170`](https://github.com/jeromew21/she/blob/main/std/io.she#L170)_

### `MemoryReader::new`

Creates a new `MemoryReader` positioned at the start of `data`.

```she
fn MemoryReader::new(data: String) MemoryReader
```

_Defined at [`std/io.she:182`](https://github.com/jeromew21/she/blob/main/std/io.she#L182)_

### `MemoryReader::read`

Reads up to `max_bytes` from the in-memory buffer.

```she
fn MemoryReader::read(r: MemoryReader, max_bytes: Int) String ! Error
```

_Defined at [`std/io.she:188`](https://github.com/jeromew21/she/blob/main/std/io.she#L188)_

### `MemoryWriter::new`

Creates a new empty `MemoryWriter`.

```she
fn MemoryWriter::new() MemoryWriter
```

_Defined at [`std/io.she:207`](https://github.com/jeromew21/she/blob/main/std/io.she#L207)_

### `MemoryWriter::write`

Appends `data` to the in-memory buffer and returns `data.length()`.

```she
fn MemoryWriter::write(w: MemoryWriter, data: String) Int ! Error
```

_Defined at [`std/io.she:213`](https://github.com/jeromew21/she/blob/main/std/io.she#L213)_

### `MemoryWriter::to_string`

Returns all bytes written so far as a `String`.

```she
fn MemoryWriter::to_string(w: MemoryWriter) String
```

_Defined at [`std/io.she:219`](https://github.com/jeromew21/she/blob/main/std/io.she#L219)_

### `BufferedReader::new`

Creates a `BufferedReader` with a 4 KiB read buffer.

```she
fn BufferedReader::new(r: Reader) BufferedReader
```

_Defined at [`std/io.she:233`](https://github.com/jeromew21/she/blob/main/std/io.she#L233)_

### `BufferedReader::with_capacity`

Creates a `BufferedReader` with a custom chunk size in bytes.

```she
fn BufferedReader::with_capacity(r: Reader, cap: Int) BufferedReader
```

_Defined at [`std/io.she:239`](https://github.com/jeromew21/she/blob/main/std/io.she#L239)_

### `BufferedReader::read_line`

Reads the next line (stripping trailing `\n` or `\r\n`). Returns `null` at EOF.

```she
fn BufferedReader::read_line(br: BufferedReader) ?String ! Error
```

_Defined at [`std/io.she:247`](https://github.com/jeromew21/she/blob/main/std/io.she#L247)_

### `BufferedReader::read_all`

Reads all remaining data from the `BufferedReader` until EOF.

```she
fn BufferedReader::read_all(br: BufferedReader) String ! Error
```

_Defined at [`std/io.she:291`](https://github.com/jeromew21/she/blob/main/std/io.she#L291)_

### `BufferedWriter::new`

Creates a `BufferedWriter` with a 4 KiB flush threshold.

```she
fn BufferedWriter::new(w: Writer) BufferedWriter
```

_Defined at [`std/io.she:316`](https://github.com/jeromew21/she/blob/main/std/io.she#L316)_

### `BufferedWriter::with_capacity`

Creates a `BufferedWriter` with a custom flush threshold in bytes.

```she
fn BufferedWriter::with_capacity(w: Writer, cap: Int) BufferedWriter
```

_Defined at [`std/io.she:322`](https://github.com/jeromew21/she/blob/main/std/io.she#L322)_

### `BufferedWriter::write`

Buffers `data` and flushes to the underlying `Writer` once the buffer threshold is reached.

```she
fn BufferedWriter::write(bw: BufferedWriter, data: String) Int ! Error
```

_Defined at [`std/io.she:330`](https://github.com/jeromew21/she/blob/main/std/io.she#L330)_

### `BufferedWriter::write_line`

Buffers `line` followed by `"\n"`.

```she
fn BufferedWriter::write_line(bw: BufferedWriter, line: String) Int ! Error
```

_Defined at [`std/io.she:339`](https://github.com/jeromew21/she/blob/main/std/io.she#L339)_

### `BufferedWriter::flush`

Flushes all buffered data to the underlying `Writer`.

```she
fn BufferedWriter::flush(bw: BufferedWriter) Int ! Error
```

_Defined at [`std/io.she:344`](https://github.com/jeromew21/she/blob/main/std/io.she#L344)_

### `Io::copy`

Copies all data from `src` to `dst` in 8 KiB chunks, returning total bytes copied.

```she
fn Io::copy(dst: Writer, src: Reader) Int ! Error
```

_Defined at [`std/io.she:352`](https://github.com/jeromew21/she/blob/main/std/io.she#L352)_

### `Io::read_all`

Reads all bytes from `src` into a `String` until EOF.

```she
fn Io::read_all(src: Reader) String ! Error
```

_Defined at [`std/io.she:364`](https://github.com/jeromew21/she/blob/main/std/io.she#L364)_
