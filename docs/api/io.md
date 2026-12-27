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

_Defined at [`std/io.she:187`](https://github.com/jeromew21/she/blob/main/std/io.she#L187)_

### `MemoryWriter` (Struct)

In-memory `Writer` backed by a `StringBuilder`.

```she
MemoryWriter :: struct {
    sb: StringBuilder,
}
```

_Defined at [`std/io.she:213`](https://github.com/jeromew21/she/blob/main/std/io.she#L213)_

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

_Defined at [`std/io.she:235`](https://github.com/jeromew21/she/blob/main/std/io.she#L235)_

### `BufferedWriter` (Struct)

Buffered writer wrapping any `Writer`.

```she
BufferedWriter :: struct {
    inner: Writer,
    sb: StringBuilder,
    cap: Int,
}
```

_Defined at [`std/io.she:324`](https://github.com/jeromew21/she/blob/main/std/io.she#L324)_

## Functions

### `File::open`

```she
fn File::open(path: String) File ! Error
```

_Defined at [`std/io.she:65`](https://github.com/jeromew21/she/blob/main/std/io.she#L65)_

### `File::create`

```she
fn File::create(path: String) File ! Error
```

_Defined at [`std/io.she:79`](https://github.com/jeromew21/she/blob/main/std/io.she#L79)_

### `File::append`

```she
fn File::append(path: String) File ! Error
```

_Defined at [`std/io.she:93`](https://github.com/jeromew21/she/blob/main/std/io.she#L93)_

### `File::read`

```she
fn File::read(f: File, max_bytes: Int) String ! Error
```

_Defined at [`std/io.she:107`](https://github.com/jeromew21/she/blob/main/std/io.she#L107)_

### `File::write`

```she
fn File::write(f: File, data: String) Int ! Error
```

_Defined at [`std/io.she:129`](https://github.com/jeromew21/she/blob/main/std/io.she#L129)_

### `File::flush`

```she
fn File::flush(f: File) ! Error
```

_Defined at [`std/io.she:144`](https://github.com/jeromew21/she/blob/main/std/io.she#L144)_

### `File::close`

```she
fn File::close(f: File)
```

_Defined at [`std/io.she:155`](https://github.com/jeromew21/she/blob/main/std/io.she#L155)_

### `Io::stdin`

```she
fn Io::stdin() File
```

_Defined at [`std/io.she:167`](https://github.com/jeromew21/she/blob/main/std/io.she#L167)_

### `Io::stdout`

```she
fn Io::stdout() File
```

_Defined at [`std/io.she:174`](https://github.com/jeromew21/she/blob/main/std/io.she#L174)_

### `Io::stderr`

```she
fn Io::stderr() File
```

_Defined at [`std/io.she:181`](https://github.com/jeromew21/she/blob/main/std/io.she#L181)_

### `MemoryReader::new`

Creates a new `MemoryReader` positioned at the start of `data`.

```she
fn MemoryReader::new(data: String) MemoryReader
```

_Defined at [`std/io.she:193`](https://github.com/jeromew21/she/blob/main/std/io.she#L193)_

### `MemoryReader::read`

Reads up to `max_bytes` from the in-memory buffer.

```she
fn MemoryReader::read(r: MemoryReader, max_bytes: Int) String ! Error
```

_Defined at [`std/io.she:199`](https://github.com/jeromew21/she/blob/main/std/io.she#L199)_

### `MemoryWriter::new`

Creates a new empty `MemoryWriter`.

```she
fn MemoryWriter::new() MemoryWriter
```

_Defined at [`std/io.she:218`](https://github.com/jeromew21/she/blob/main/std/io.she#L218)_

### `MemoryWriter::write`

Appends `data` to the in-memory buffer and returns `data.length()`.

```she
fn MemoryWriter::write(w: MemoryWriter, data: String) Int ! Error
```

_Defined at [`std/io.she:224`](https://github.com/jeromew21/she/blob/main/std/io.she#L224)_

### `MemoryWriter::to_string`

Returns all bytes written so far as a `String`.

```she
fn MemoryWriter::to_string(w: MemoryWriter) String
```

_Defined at [`std/io.she:230`](https://github.com/jeromew21/she/blob/main/std/io.she#L230)_

### `BufferedReader::new`

Creates a `BufferedReader` with a 4 KiB read buffer.

```she
fn BufferedReader::new(r: Reader) BufferedReader
```

_Defined at [`std/io.she:244`](https://github.com/jeromew21/she/blob/main/std/io.she#L244)_

### `BufferedReader::with_capacity`

Creates a `BufferedReader` with a custom chunk size in bytes.

```she
fn BufferedReader::with_capacity(r: Reader, cap: Int) BufferedReader
```

_Defined at [`std/io.she:250`](https://github.com/jeromew21/she/blob/main/std/io.she#L250)_

### `BufferedReader::read_line`

Reads the next line (stripping trailing `\n` or `\r\n`). Returns `null` at EOF.

```she
fn BufferedReader::read_line(br: BufferedReader) ?String ! Error
```

_Defined at [`std/io.she:258`](https://github.com/jeromew21/she/blob/main/std/io.she#L258)_

### `BufferedReader::read_all`

Reads all remaining data from the `BufferedReader` until EOF.

```she
fn BufferedReader::read_all(br: BufferedReader) String ! Error
```

_Defined at [`std/io.she:306`](https://github.com/jeromew21/she/blob/main/std/io.she#L306)_

### `BufferedWriter::new`

Creates a `BufferedWriter` with a 4 KiB flush threshold.

```she
fn BufferedWriter::new(w: Writer) BufferedWriter
```

_Defined at [`std/io.she:331`](https://github.com/jeromew21/she/blob/main/std/io.she#L331)_

### `BufferedWriter::with_capacity`

Creates a `BufferedWriter` with a custom flush threshold in bytes.

```she
fn BufferedWriter::with_capacity(w: Writer, cap: Int) BufferedWriter
```

_Defined at [`std/io.she:337`](https://github.com/jeromew21/she/blob/main/std/io.she#L337)_

### `BufferedWriter::write`

Buffers `data` and flushes to the underlying `Writer` once the buffer threshold is reached.

```she
fn BufferedWriter::write(bw: BufferedWriter, data: String) Int ! Error
```

_Defined at [`std/io.she:345`](https://github.com/jeromew21/she/blob/main/std/io.she#L345)_

### `BufferedWriter::write_line`

Buffers `line` followed by `"\n"`.

```she
fn BufferedWriter::write_line(bw: BufferedWriter, line: String) Int ! Error
```

_Defined at [`std/io.she:354`](https://github.com/jeromew21/she/blob/main/std/io.she#L354)_

### `BufferedWriter::flush`

Flushes all buffered data to the underlying `Writer`.

```she
fn BufferedWriter::flush(bw: BufferedWriter) Int ! Error
```

_Defined at [`std/io.she:364`](https://github.com/jeromew21/she/blob/main/std/io.she#L364)_

### `BufferedWriter::close`

Flushes any remaining buffered data and closes `BufferedWriter` (does not close underlying `Writer` unless it supports it).

```she
fn BufferedWriter::close(bw: BufferedWriter) ! Error
```

_Defined at [`std/io.she:373`](https://github.com/jeromew21/she/blob/main/std/io.she#L373)_

### `Io::copy`

Copies all data from `src` to `dst` in 8 KiB chunks, returning total bytes copied.

```she
fn Io::copy(dst: Writer, src: Reader) Int ! Error
```

_Defined at [`std/io.she:378`](https://github.com/jeromew21/she/blob/main/std/io.she#L378)_

### `Io::read_all`

Reads all bytes from `src` into a `String` until EOF.

```she
fn Io::read_all(src: Reader) String ! Error
```

_Defined at [`std/io.she:400`](https://github.com/jeromew21/she/blob/main/std/io.she#L400)_
