# `std/encoding.she`

std/encoding.she - Base64 (standard & URL-safe), Hex, and URL percent-encoding / query string helpers

Quick start:

```she
import "std/encoding.she";

b64 := Base64::encode("hello world");
raw := try Base64::decode(b64);
hex := Hex::encode("she");
q := Url::parse_query("name=Ada+Lovelace&lang=she");
```

```she
import "std/encoding.she";
```

## Functions

### `Base64::encode_bytes`

Encodes a byte list (`0..255`) using standard Base64 with `=` padding.

```she
fn Base64::encode_bytes(bytes: [Int]) String
```

_Defined at [`std/encoding.she:126`](https://github.com/jeromew21/she/blob/main/std/encoding.she#L126)_

### `Base64::encode`

Encodes a string using standard Base64 with `=` padding.

```she
fn Base64::encode(s: String) String
```

_Defined at [`std/encoding.she:131`](https://github.com/jeromew21/she/blob/main/std/encoding.she#L131)_

### `Base64::decode_bytes`

Decodes a standard Base64 string into a list of byte values (`0..255`).

```she
fn Base64::decode_bytes(s: String) [Int] ! Error
```

_Defined at [`std/encoding.she:136`](https://github.com/jeromew21/she/blob/main/std/encoding.she#L136)_

### `Base64::decode`

Decodes a standard Base64 string into a `String`.

```she
fn Base64::decode(s: String) String ! Error
```

_Defined at [`std/encoding.she:141`](https://github.com/jeromew21/she/blob/main/std/encoding.she#L141)_

### `Base64::encode_url_bytes`

Encodes a byte list using URL-safe Base64 (`-` and `_`, unpadded).

```she
fn Base64::encode_url_bytes(bytes: [Int]) String
```

_Defined at [`std/encoding.she:147`](https://github.com/jeromew21/she/blob/main/std/encoding.she#L147)_

### `Base64::encode_url`

Encodes a string using URL-safe Base64 (`-` and `_`, unpadded).

```she
fn Base64::encode_url(s: String) String
```

_Defined at [`std/encoding.she:152`](https://github.com/jeromew21/she/blob/main/std/encoding.she#L152)_

### `Base64::decode_url_bytes`

Decodes a URL-safe Base64 string into a list of byte values (`0..255`).

```she
fn Base64::decode_url_bytes(s: String) [Int] ! Error
```

_Defined at [`std/encoding.she:157`](https://github.com/jeromew21/she/blob/main/std/encoding.she#L157)_

### `Base64::decode_url`

Decodes a URL-safe Base64 string into a `String`.

```she
fn Base64::decode_url(s: String) String ! Error
```

_Defined at [`std/encoding.she:162`](https://github.com/jeromew21/she/blob/main/std/encoding.she#L162)_

### `Hex::encode_bytes`

Encodes a byte list (`0..255`) as lowercase hexadecimal.

```she
fn Hex::encode_bytes(bytes: [Int]) String
```

_Defined at [`std/encoding.she:175`](https://github.com/jeromew21/she/blob/main/std/encoding.she#L175)_

### `Hex::encode`

Encodes a string's UTF-8 bytes as lowercase hexadecimal.

```she
fn Hex::encode(s: String) String
```

_Defined at [`std/encoding.she:187`](https://github.com/jeromew21/she/blob/main/std/encoding.she#L187)_

### `Hex::decode_bytes`

Decodes a hexadecimal string into a list of byte values (`0..255`).

```she
fn Hex::decode_bytes(s: String) [Int] ! Error
```

_Defined at [`std/encoding.she:192`](https://github.com/jeromew21/she/blob/main/std/encoding.she#L192)_

### `Hex::decode`

Decodes a hexadecimal string into a `String`.

```she
fn Hex::decode(s: String) String ! Error
```

_Defined at [`std/encoding.she:211`](https://github.com/jeromew21/she/blob/main/std/encoding.she#L211)_

### `Url::encode`

Percent-encodes `s` per RFC 3986 (leaving unreserved characters untouched).

```she
fn Url::encode(s: String) String
```

_Defined at [`std/encoding.she:224`](https://github.com/jeromew21/she/blob/main/std/encoding.she#L224)_

### `Url::decode`

Decodes a percent-encoded string (also converting `+` to space).

```she
fn Url::decode(s: String) String ! Error
```

_Defined at [`std/encoding.she:241`](https://github.com/jeromew21/she/blob/main/std/encoding.she#L241)_

### `Url::parse_query`

Parses a URL query string (with or without leading `?`) into a `Map[String, String]`.

```she
fn Url::parse_query(query: String) Map[String, String] ! Error
```

_Defined at [`std/encoding.she:270`](https://github.com/jeromew21/she/blob/main/std/encoding.she#L270)_

### `Url::build_query`

Serializes a `Map[String, String]` into a URL-encoded query string (`k1=v1&k2=v2`).

```she
fn Url::build_query(params: Map[String, String]) String
```

_Defined at [`std/encoding.she:293`](https://github.com/jeromew21/she/blob/main/std/encoding.she#L293)_
