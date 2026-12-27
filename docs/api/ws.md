# `std/ws.she`

std/ws.she - Cooperative RFC 6455 WebSocket client & server

```she
import "std/ws.she";
```

## Types

### `WsConn` (Struct)

WebSocket connection handle (`ws://` or `wss://`).

```she
WsConn :: struct {
    fd: Int,
    is_client: Bool,
    closed: Bool,
    is_tls: Bool,
    read_buf: String,
}
```

_Defined at [`std/ws.she:10`](https://github.com/jeromew21/she/blob/main/std/ws.she#L10)_

### `WsServer` (Struct)

WebSocket server listener.

```she
WsServer :: struct {
    fd: Int,
    port_num: Int,
    closed: Bool,
}
```

_Defined at [`std/ws.she:19`](https://github.com/jeromew21/she/blob/main/std/ws.she#L19)_

## Functions

### `WsConn::send`

Sends a text WebSocket frame over `ws`.

```she
fn WsConn::send(ws: WsConn, msg: String) ! Error
```

_Defined at [`std/ws.she:221`](https://github.com/jeromew21/she/blob/main/std/ws.she#L221)_

### `WsConn::close`

Sends a WebSocket close frame and closes the underlying socket.

```she
fn WsConn::close(ws: WsConn)
```

_Defined at [`std/ws.she:228`](https://github.com/jeromew21/she/blob/main/std/ws.she#L228)_

### `WsConn::recv`

Receives the next text/binary WebSocket message, or `null` on clean close.

```she
fn WsConn::recv(ws: WsConn) ?String ! Error
```

_Defined at [`std/ws.she:238`](https://github.com/jeromew21/she/blob/main/std/ws.she#L238)_

### `Ws::connect`

Connects to a WebSocket server at `url` (e.g. `"ws://127.0.0.1:8080/chat"`).

```she
ws := try Ws::connect("ws://127.0.0.1:8080");
try ws.send("hello");
msg := try ws.recv();
ws.close();
```

```she
fn Ws::connect(url: String) WsConn ! Error
```

_Defined at [`std/ws.she:359`](https://github.com/jeromew21/she/blob/main/std/ws.she#L359)_

### `WsServer::listen_addr`

```she
fn WsServer::listen_addr(host: String, port: Int) WsServer ! Error
```

_Defined at [`std/ws.she:411`](https://github.com/jeromew21/she/blob/main/std/ws.she#L411)_

### `WsServer::listen`

```she
fn WsServer::listen(port: Int) WsServer ! Error
```

_Defined at [`std/ws.she:421`](https://github.com/jeromew21/she/blob/main/std/ws.she#L421)_

### `WsServer::port`

```she
fn WsServer::port(srv: WsServer) Int
```

_Defined at [`std/ws.she:425`](https://github.com/jeromew21/she/blob/main/std/ws.she#L425)_

### `WsServer::close`

```she
fn WsServer::close(srv: WsServer)
```

_Defined at [`std/ws.she:429`](https://github.com/jeromew21/she/blob/main/std/ws.she#L429)_

### `WsServer::serve_n`

```she
fn WsServer::serve_n(srv: WsServer, count: Int, handler: fn(WsConn))
```

_Defined at [`std/ws.she:437`](https://github.com/jeromew21/she/blob/main/std/ws.she#L437)_

### `WsServer::serve`

```she
fn WsServer::serve(srv: WsServer, handler: fn(WsConn))
```

_Defined at [`std/ws.she:481`](https://github.com/jeromew21/she/blob/main/std/ws.she#L481)_
