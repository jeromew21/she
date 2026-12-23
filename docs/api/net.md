# `std/net.she`

std/net.she - Fiber-cooperative non-blocking UDP sockets

```she
import "std/net.she";
```

## Types

### `UdpPacket` (Struct)

Received UDP datagram with payload and sender address.

```she
UdpPacket :: struct {
    data: String,
    host: String,
    port: Int,
}
```

_Defined at [`std/net.she:6`](../../std/net.she#L6)_

### `UdpSocket` (Struct)

Non-blocking UDP socket handle.

```she
UdpSocket :: struct {
    fd: Int,
    port_num: Int,
    closed: Bool,
}
```

_Defined at [`std/net.she:13`](../../std/net.she#L13)_

## Functions

### `UdpSocket::bind`

Binds a UDP socket to `host:port` (pass `0` for an ephemeral port).

```she
fn UdpSocket::bind(host: String, port: Int) UdpSocket ! Error
```

_Defined at [`std/net.she:20`](../../std/net.she#L20)_

### `UdpSocket::open`

Opens an unbound UDP client socket.

```she
fn UdpSocket::open() UdpSocket ! Error
```

_Defined at [`std/net.she:31`](../../std/net.she#L31)_

### `UdpSocket::port`

```she
fn UdpSocket::port(s: UdpSocket) Int
```

_Defined at [`std/net.she:40`](../../std/net.she#L40)_

### `UdpSocket::send`

```she
fn UdpSocket::send(s: UdpSocket, host: String, port: Int, data: String) Int ! Error
```

_Defined at [`std/net.she:44`](../../std/net.she#L44)_

### `UdpSocket::recv`

```she
fn UdpSocket::recv(s: UdpSocket, max_bytes: Int) ?UdpPacket
```

_Defined at [`std/net.she:55`](../../std/net.she#L55)_

### `UdpSocket::close`

```she
fn UdpSocket::close(s: UdpSocket)
```

_Defined at [`std/net.she:69`](../../std/net.she#L69)_
