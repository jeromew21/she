# `std/ws.she`

std/ws.she - Cooperative RFC 6455 WebSocket client & server

```she
import "std/ws.she";
```

## Types

### `WsConn` (Struct)

```she
WsConn :: struct {
    fd: Int,
    is_client: Bool,
    closed: Bool,
}
```

_Defined at [`std/ws.she:8`](https://github.com/jeromew21/she/blob/main/std/ws.she#L8)_

### `WsServer` (Struct)

```she
WsServer :: struct {
    fd: Int,
    port_num: Int,
    closed: Bool,
}
```

_Defined at [`std/ws.she:14`](https://github.com/jeromew21/she/blob/main/std/ws.she#L14)_

## Functions

### `WsConn::send`

```she
fn WsConn::send(ws: WsConn, msg: String) Bool
```

_Defined at [`std/ws.she:201`](https://github.com/jeromew21/she/blob/main/std/ws.she#L201)_

### `WsConn::close`

```she
fn WsConn::close(ws: WsConn)
```

_Defined at [`std/ws.she:205`](https://github.com/jeromew21/she/blob/main/std/ws.she#L205)_

### `WsConn::recv`

```she
fn WsConn::recv(ws: WsConn) ?String
```

_Defined at [`std/ws.she:214`](https://github.com/jeromew21/she/blob/main/std/ws.she#L214)_

### `Ws::connect`

Connects to a WebSocket server at `url` (e.g. `"ws://127.0.0.1:8080/chat"`).

```she
ws := try Ws::connect("ws://127.0.0.1:8080");
try ws.send_text("hello");
msg := try ws.recv_text();
ws.close();
```

```she
fn Ws::connect(url: String) WsConn ! Error
```

_Defined at [`std/ws.she:288`](https://github.com/jeromew21/she/blob/main/std/ws.she#L288)_

### `WsServer::listen_addr`

```she
fn WsServer::listen_addr(host: String, port: Int) WsServer
```

_Defined at [`std/ws.she:323`](https://github.com/jeromew21/she/blob/main/std/ws.she#L323)_

### `WsServer::listen`

```she
fn WsServer::listen(port: Int) WsServer
```

_Defined at [`std/ws.she:331`](https://github.com/jeromew21/she/blob/main/std/ws.she#L331)_

### `WsServer::port`

```she
fn WsServer::port(srv: WsServer) Int
```

_Defined at [`std/ws.she:335`](https://github.com/jeromew21/she/blob/main/std/ws.she#L335)_

### `WsServer::close`

```she
fn WsServer::close(srv: WsServer)
```

_Defined at [`std/ws.she:339`](https://github.com/jeromew21/she/blob/main/std/ws.she#L339)_

### `WsServer::serve_n`

```she
fn WsServer::serve_n(srv: WsServer, count: Int, handler: fn(WsConn))
```

_Defined at [`std/ws.she:347`](https://github.com/jeromew21/she/blob/main/std/ws.she#L347)_

### `WsServer::serve`

```she
fn WsServer::serve(srv: WsServer, handler: fn(WsConn))
```

_Defined at [`std/ws.she:387`](https://github.com/jeromew21/she/blob/main/std/ws.she#L387)_
