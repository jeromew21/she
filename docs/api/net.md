# `std/net.she`

std/net.she - Fiber-cooperative non-blocking TCP (`TcpListener`, `TcpStream`) and UDP (`UdpSocket`) networking

Quick start:

```she
import "std/net.she";

srv := try TcpListener::bind("127.0.0.1", 0);
defer srv.close();
cli := try TcpStream::connect("127.0.0.1", srv.port());
defer cli.close();
peer := try srv.accept();
defer peer.close();
try cli.write("hello");
msg := try peer.read(64);
```

```she
import "std/net.she";
```

## Types

### `TcpListener` (Struct)

Fiber-cooperative TCP listening socket.

```she
TcpListener :: struct {
    fd: Int,
    port_num: Int,
    closed: Bool,
}
```

_Defined at [`std/net.she:22`](https://github.com/jeromew21/she/blob/main/std/net.she#L22)_

### `TcpStream` (Struct)

Fiber-cooperative TCP stream socket. Satisfies `Reader` and `Writer`.

```she
TcpStream :: struct {
    fd: Int,
    closed: Bool,
}
```

_Defined at [`std/net.she:29`](https://github.com/jeromew21/she/blob/main/std/net.she#L29)_

### `UdpPacket` (Struct)

Received UDP datagram with payload and sender address.

```she
UdpPacket :: struct {
    data: String,
    host: String,
    port: Int,
}
```

_Defined at [`std/net.she:129`](https://github.com/jeromew21/she/blob/main/std/net.she#L129)_

### `UdpSocket` (Struct)

Non-blocking UDP socket handle.

```she
UdpSocket :: struct {
    fd: Int,
    port_num: Int,
    closed: Bool,
}
```

_Defined at [`std/net.she:136`](https://github.com/jeromew21/she/blob/main/std/net.she#L136)_

## Functions

### `TcpListener::bind`

Binds a TCP listener to `host:port` (pass `0` for an ephemeral port).

```she
fn TcpListener::bind(host: String, port: Int) TcpListener ! Error
```

_Defined at [`std/net.she:35`](https://github.com/jeromew21/she/blob/main/std/net.she#L35)_

### `TcpListener::port`

Returns the bound port number (useful when binding to port `0`).

```she
fn TcpListener::port(l: TcpListener) Int
```

_Defined at [`std/net.she:46`](https://github.com/jeromew21/she/blob/main/std/net.she#L46)_

### `TcpListener::accept`

Accepts the next incoming TCP connection, yielding the current fiber while waiting.

```she
fn TcpListener::accept(l: TcpListener) TcpStream ! Error
```

_Defined at [`std/net.she:51`](https://github.com/jeromew21/she/blob/main/std/net.she#L51)_

### `TcpListener::close`

Closes the TCP listener socket.

```she
fn TcpListener::close(l: TcpListener)
```

_Defined at [`std/net.she:64`](https://github.com/jeromew21/she/blob/main/std/net.she#L64)_

### `TcpStream::connect`

Connects to a remote TCP server at `host:port`, yielding the current fiber while connecting.

```she
fn TcpStream::connect(host: String, port: Int) TcpStream ! Error
```

_Defined at [`std/net.she:73`](https://github.com/jeromew21/she/blob/main/std/net.she#L73)_

### `TcpStream::read`

Reads up to `max_bytes` from the TCP stream. Returns `""` on EOF.

```she
fn TcpStream::read(s: TcpStream, max_bytes: Int) String ! Error
```

_Defined at [`std/net.she:83`](https://github.com/jeromew21/she/blob/main/std/net.she#L83)_

### `TcpStream::read_exact`

Reads exactly `n` bytes from the TCP stream, returning an error on premature EOF.

```she
fn TcpStream::read_exact(s: TcpStream, n: Int) String ! Error
```

_Defined at [`std/net.she:92`](https://github.com/jeromew21/she/blob/main/std/net.she#L92)_

### `TcpStream::write`

Writes `data` to the TCP stream and returns the number of bytes written.

```she
fn TcpStream::write(s: TcpStream, data: String) Int ! Error
```

_Defined at [`std/net.she:107`](https://github.com/jeromew21/she/blob/main/std/net.she#L107)_

### `TcpStream::close`

Closes the TCP stream socket.

```she
fn TcpStream::close(s: TcpStream)
```

_Defined at [`std/net.she:120`](https://github.com/jeromew21/she/blob/main/std/net.she#L120)_

### `UdpSocket::bind`

Binds a UDP socket to `host:port` (pass `0` for an ephemeral port).

```she
fn UdpSocket::bind(host: String, port: Int) UdpSocket ! Error
```

_Defined at [`std/net.she:143`](https://github.com/jeromew21/she/blob/main/std/net.she#L143)_

### `UdpSocket::open`

Opens an unbound UDP client socket.

```she
fn UdpSocket::open() UdpSocket ! Error
```

_Defined at [`std/net.she:154`](https://github.com/jeromew21/she/blob/main/std/net.she#L154)_

### `UdpSocket::port`

Returns the bound local port of the UDP socket.

```she
fn UdpSocket::port(s: UdpSocket) Int
```

_Defined at [`std/net.she:164`](https://github.com/jeromew21/she/blob/main/std/net.she#L164)_

### `UdpSocket::send`

Sends a UDP datagram to `host:port` and returns the number of bytes sent.

```she
fn UdpSocket::send(s: UdpSocket, host: String, port: Int, data: String) Int ! Error
```

_Defined at [`std/net.she:169`](https://github.com/jeromew21/she/blob/main/std/net.she#L169)_

### `UdpSocket::recv`

Receives up to `max_bytes` from the UDP socket.

```she
fn UdpSocket::recv(s: UdpSocket, max_bytes: Int) UdpPacket ! Error
```

_Defined at [`std/net.she:181`](https://github.com/jeromew21/she/blob/main/std/net.she#L181)_

### `UdpSocket::close`

Closes the UDP socket.

```she
fn UdpSocket::close(s: UdpSocket)
```

_Defined at [`std/net.she:198`](https://github.com/jeromew21/she/blob/main/std/net.she#L198)_
