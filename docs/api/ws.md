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

_Defined at [`std/ws.she:18`](https://github.com/jeromew21/she/blob/main/std/ws.she#L18)_

## Functions

### `WsConn::send`

Sends a text WebSocket frame over `ws`.

```she
fn WsConn::send(ws: WsConn, msg: String) ! Error
```

_Defined at [`std/ws.she:210`](https://github.com/jeromew21/she/blob/main/std/ws.she#L210)_

### `WsConn::close`

Sends a WebSocket close frame and closes the underlying socket.

```she
fn WsConn::close(ws: WsConn)
```

_Defined at [`std/ws.she:217`](https://github.com/jeromew21/she/blob/main/std/ws.she#L217)_

### `WsConn::recv`

Receives the next text/binary WebSocket message, or `null` on clean close.

```she
fn WsConn::recv(ws: WsConn) ?String ! Error
```

_Defined at [`std/ws.she:227`](https://github.com/jeromew21/she/blob/main/std/ws.she#L227)_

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

_Defined at [`std/ws.she:344`](https://github.com/jeromew21/she/blob/main/std/ws.she#L344)_

### `WsServer::listen_addr`

```she
fn WsServer::listen_addr(host: String, port: Int) WsServer ! Error
```

_Defined at [`std/ws.she:392`](https://github.com/jeromew21/she/blob/main/std/ws.she#L392)_

### `WsServer::listen`

```she
fn WsServer::listen(port: Int) WsServer ! Error
```

_Defined at [`std/ws.she:402`](https://github.com/jeromew21/she/blob/main/std/ws.she#L402)_

### `WsServer::port`

```she
fn WsServer::port(srv: WsServer) Int
```

_Defined at [`std/ws.she:406`](https://github.com/jeromew21/she/blob/main/std/ws.she#L406)_

### `WsServer::close`

```she
fn WsServer::close(srv: WsServer)
```

_Defined at [`std/ws.she:410`](https://github.com/jeromew21/she/blob/main/std/ws.she#L410)_

### `WsServer::serve_n`

```she
fn WsServer::serve_n(srv: WsServer, count: Int, handler: fn(WsConn))
```

_Defined at [`std/ws.she:418`](https://github.com/jeromew21/she/blob/main/std/ws.she#L418)_

### `WsServer::serve`

```she
fn WsServer::serve(srv: WsServer, handler: fn(WsConn))
```

_Defined at [`std/ws.she:461`](https://github.com/jeromew21/she/blob/main/std/ws.she#L461)_
