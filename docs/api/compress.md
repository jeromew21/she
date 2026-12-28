# `std/compress.she`

std/compress.she - Pure-she RFC 1951 DEFLATE, RFC 1952 GZIP, RFC 1950 ZLIB, CRC-32, and Adler-32

Quick start:

```she
import "std/compress.she";

gz := Gzip::compress("hello hello hello world");
raw := try Gzip::decompress(gz);
crc := Crc32::checksum("hello");
```

```she
import "std/compress.she";
```

## Types

### `Crc32` (Struct)

Namespace for IEEE 802.3 CRC-32 checksums.

```she
Crc32 :: struct {}
```

_Defined at [`std/compress.she:17`](https://github.com/jeromew21/she/blob/main/std/compress.she#L17)_

### `Adler32` (Struct)

Namespace for Adler-32 checksums (used by ZLIB).

```she
Adler32 :: struct {}
```

_Defined at [`std/compress.she:20`](https://github.com/jeromew21/she/blob/main/std/compress.she#L20)_

### `Deflate` (Struct)

Namespace for RFC 1951 raw DEFLATE compression/decompression.

```she
Deflate :: struct {}
```

_Defined at [`std/compress.she:23`](https://github.com/jeromew21/she/blob/main/std/compress.she#L23)_

### `Gzip` (Struct)

Namespace for RFC 1952 GZIP compression/decompression.

```she
Gzip :: struct {}
```

_Defined at [`std/compress.she:26`](https://github.com/jeromew21/she/blob/main/std/compress.she#L26)_

### `Zlib` (Struct)

Namespace for RFC 1950 ZLIB compression/decompression.

```she
Zlib :: struct {}
```

_Defined at [`std/compress.she:29`](https://github.com/jeromew21/she/blob/main/std/compress.she#L29)_

### `BitWriter` (Struct)

```she
BitWriter :: struct {
    out: [Int],
    buf: Int,
    nbits: Int,
}
```

_Defined at [`std/compress.she:86`](https://github.com/jeromew21/she/blob/main/std/compress.she#L86)_

### `BitReader` (Struct)

```she
BitReader :: struct {
    data: [Int],
    pos: Int,
    buf: Int,
    nbits: Int,
}
```

_Defined at [`std/compress.she:126`](https://github.com/jeromew21/she/blob/main/std/compress.she#L126)_

### `HuffTable` (Struct)

```she
HuffTable :: struct {
    counts: [Int],
    symbols: [Int],
    max_bits: Int,
}
```

_Defined at [`std/compress.she:168`](https://github.com/jeromew21/she/blob/main/std/compress.she#L168)_

## Functions

### `Crc32::checksum_bytes`

Computes the IEEE 802.3 CRC-32 checksum of a byte list (`0..255`).

```she
fn Crc32::checksum_bytes(data: [Int]) u32
```

_Defined at [`std/compress.she:32`](https://github.com/jeromew21/she/blob/main/std/compress.she#L32)_

### `Crc32::checksum`

Computes the IEEE 802.3 CRC-32 checksum of a `String`.

```she
fn Crc32::checksum(s: String) u32
```

_Defined at [`std/compress.she:49`](https://github.com/jeromew21/she/blob/main/std/compress.she#L49)_

### `Adler32::checksum_bytes`

Computes the Adler-32 checksum of a byte list (`0..255`).

```she
fn Adler32::checksum_bytes(data: [Int]) u32
```

_Defined at [`std/compress.she:56`](https://github.com/jeromew21/she/blob/main/std/compress.she#L56)_

### `Adler32::checksum`

Computes the Adler-32 checksum of a `String`.

```she
fn Adler32::checksum(s: String) u32
```

_Defined at [`std/compress.she:67`](https://github.com/jeromew21/she/blob/main/std/compress.she#L67)_

### `Deflate::compress_bytes`

Compresses a byte list (`0..255`) using RFC 1951 raw DEFLATE (LZ77 + fixed Huffman coding).

```she
fn Deflate::compress_bytes(data: [Int]) [Int]
```

_Defined at [`std/compress.she:265`](https://github.com/jeromew21/she/blob/main/std/compress.she#L265)_

### `Deflate::decompress_bytes`

Decompresses an RFC 1951 raw DEFLATE byte list (supports stored, fixed Huffman, and dynamic Huffman blocks).
Returns an error if the decompressed output exceeds 64 MiB.

```she
fn Deflate::decompress_bytes(data: [Int]) [Int] ! Error
```

_Defined at [`std/compress.she:343`](https://github.com/jeromew21/she/blob/main/std/compress.she#L343)_

### `Gzip::compress_bytes`

Compresses a byte list into an RFC 1952 GZIP container.

```she
fn Gzip::compress_bytes(data: [Int]) [Int]
```

_Defined at [`std/compress.she:472`](https://github.com/jeromew21/she/blob/main/std/compress.she#L472)_

### `Gzip::compress`

Compresses a `String` into an RFC 1952 GZIP byte string.

```she
fn Gzip::compress(s: String) String
```

_Defined at [`std/compress.she:490`](https://github.com/jeromew21/she/blob/main/std/compress.she#L490)_

### `Gzip::decompress_bytes`

Decompresses an RFC 1952 GZIP byte list and verifies its CRC-32 checksum.

```she
fn Gzip::decompress_bytes(data: [Int]) [Int] ! Error
```

_Defined at [`std/compress.she:495`](https://github.com/jeromew21/she/blob/main/std/compress.she#L495)_

### `Gzip::decompress`

Decompresses an RFC 1952 GZIP byte string into a `String`.

```she
fn Gzip::decompress(gz: String) String ! Error
```

_Defined at [`std/compress.she:539`](https://github.com/jeromew21/she/blob/main/std/compress.she#L539)_

### `Zlib::compress_bytes`

Compresses a byte list into an RFC 1950 ZLIB container.

```she
fn Zlib::compress_bytes(data: [Int]) [Int]
```

_Defined at [`std/compress.she:545`](https://github.com/jeromew21/she/blob/main/std/compress.she#L545)_

### `Zlib::compress`

Compresses a `String` into an RFC 1950 ZLIB byte string.

```she
fn Zlib::compress(s: String) String
```

_Defined at [`std/compress.she:558`](https://github.com/jeromew21/she/blob/main/std/compress.she#L558)_

### `Zlib::decompress_bytes`

Decompresses an RFC 1950 ZLIB byte list and verifies its Adler-32 checksum.

```she
fn Zlib::decompress_bytes(data: [Int]) [Int] ! Error
```

_Defined at [`std/compress.she:563`](https://github.com/jeromew21/she/blob/main/std/compress.she#L563)_

### `Zlib::decompress`

Decompresses an RFC 1950 ZLIB byte string into a `String`.

```she
fn Zlib::decompress(z: String) String ! Error
```

_Defined at [`std/compress.she:590`](https://github.com/jeromew21/she/blob/main/std/compress.she#L590)_
