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

_Defined at [`std/net.she:7`](https://github.com/jeromew21/she/blob/main/std/net.she#L7)_

### `UdpSocket` (Struct)

Non-blocking UDP socket handle.

```she
UdpSocket :: struct {
    fd: Int,
    port_num: Int,
    closed: Bool,
}
```

_Defined at [`std/net.she:14`](https://github.com/jeromew21/she/blob/main/std/net.she#L14)_

## Functions

### `UdpSocket::bind`

Binds a UDP socket to `host:port` (pass `0` for an ephemeral port).

```she
import "std/net.she";

srv := try UdpSocket::bind("127.0.0.1", 0);
cli := try UdpSocket::open();
try cli.send_to("ping", "127.0.0.1", srv.port());
pkt := try srv.recv_from(1024);
print(pkt.data); // "ping"
srv.close();
cli.close();
```

```she
fn UdpSocket::bind(host: String, port: Int) UdpSocket ! Error
```

_Defined at [`std/net.she:33`](https://github.com/jeromew21/she/blob/main/std/net.she#L33)_

### `UdpSocket::open`

Opens an unbound UDP client socket.

```she
fn UdpSocket::open() UdpSocket ! Error
```

_Defined at [`std/net.she:44`](https://github.com/jeromew21/she/blob/main/std/net.she#L44)_

### `UdpSocket::port`

```she
fn UdpSocket::port(s: UdpSocket) Int
```

_Defined at [`std/net.she:53`](https://github.com/jeromew21/she/blob/main/std/net.she#L53)_

### `UdpSocket::send`

```she
fn UdpSocket::send(s: UdpSocket, host: String, port: Int, data: String) Int ! Error
```

_Defined at [`std/net.she:57`](https://github.com/jeromew21/she/blob/main/std/net.she#L57)_

### `UdpSocket::recv`

```she
fn UdpSocket::recv(s: UdpSocket, max_bytes: Int) ?UdpPacket
```

_Defined at [`std/net.she:68`](https://github.com/jeromew21/she/blob/main/std/net.she#L68)_

### `UdpSocket::close`

```she
fn UdpSocket::close(s: UdpSocket)
```

_Defined at [`std/net.she:82`](https://github.com/jeromew21/she/blob/main/std/net.she#L82)_
