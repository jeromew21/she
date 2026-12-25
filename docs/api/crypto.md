# `std/crypto.she`

std/crypto.she - Cryptographic hashing (SHA-256, SHA-512, HMAC-SHA256), OS CSPRNG, UUID v4, and constant-time compare

Quick start:

```she
import "std/crypto.she";

digest := Sha256::hash_hex("hello");
mac := HmacSha256::sign_hex("secret", "payload");
id := try Crypto::uuid_v4();
```

```she
import "std/crypto.she";
```

## Functions

### `Sha256::hash_bytes`

Computes the 32-byte SHA-256 digest of a byte list (`0..255`).

```she
fn Sha256::hash_bytes(data: [Int]) [Int]
```

_Defined at [`std/crypto.she:50`](https://github.com/jeromew21/she/blob/main/std/crypto.she#L50)_

### `Sha256::hash`

Computes the 32-byte SHA-256 digest of a `String`.

```she
fn Sha256::hash(s: String) [Int]
```

_Defined at [`std/crypto.she:132`](https://github.com/jeromew21/she/blob/main/std/crypto.she#L132)_

### `Sha256::hash_hex`

Computes the 64-character lowercase hexadecimal SHA-256 digest of a `String`.

```she
fn Sha256::hash_hex(s: String) String
```

_Defined at [`std/crypto.she:139`](https://github.com/jeromew21/she/blob/main/std/crypto.she#L139)_

### `Sha512::hash_bytes`

Computes the 64-byte SHA-512 digest of a byte list (`0..255`).

```she
fn Sha512::hash_bytes(data: [Int]) [Int]
```

_Defined at [`std/crypto.she:179`](https://github.com/jeromew21/she/blob/main/std/crypto.she#L179)_

### `Sha512::hash`

Computes the 64-byte SHA-512 digest of a `String`.

```she
fn Sha512::hash(s: String) [Int]
```

_Defined at [`std/crypto.she:263`](https://github.com/jeromew21/she/blob/main/std/crypto.she#L263)_

### `Sha512::hash_hex`

Computes the 128-character lowercase hexadecimal SHA-512 digest of a `String`.

```she
fn Sha512::hash_hex(s: String) String
```

_Defined at [`std/crypto.she:270`](https://github.com/jeromew21/she/blob/main/std/crypto.she#L270)_

### `HmacSha256::sign_bytes`

Computes the 32-byte HMAC-SHA256 authentication code for `key` and `msg` byte lists.

```she
fn HmacSha256::sign_bytes(key: [Int], msg: [Int]) [Int]
```

_Defined at [`std/crypto.she:275`](https://github.com/jeromew21/she/blob/main/std/crypto.she#L275)_

### `HmacSha256::sign_hex`

Computes the lowercase hexadecimal HMAC-SHA256 digest of `msg` with `key`.

```she
fn HmacSha256::sign_hex(key: String, msg: String) String
```

_Defined at [`std/crypto.she:297`](https://github.com/jeromew21/she/blob/main/std/crypto.she#L297)_

### `Crypto::random_bytes`

```she
fn Crypto::random_bytes(n: Int) [Int] ! Error
```

_Defined at [`std/crypto.she:307`](https://github.com/jeromew21/she/blob/main/std/crypto.she#L307)_

### `Crypto::uuid_v4`

Generates a random RFC 4122 version 4 UUID string (`xxxxxxxx-xxxx-4xxx-yxxx-xxxxxxxxxxxx`).

```she
fn Crypto::uuid_v4() String ! Error
```

_Defined at [`std/crypto.she:330`](https://github.com/jeromew21/she/blob/main/std/crypto.she#L330)_

### `Crypto::constant_time_eq`

Compares two strings in constant time with respect to their contents (safe against timing attacks).

```she
fn Crypto::constant_time_eq(a: String, b: String) Bool
```

_Defined at [`std/crypto.she:339`](https://github.com/jeromew21/she/blob/main/std/crypto.she#L339)_
