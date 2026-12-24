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
    is_tls: Bool,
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

_Defined at [`std/ws.she:15`](https://github.com/jeromew21/she/blob/main/std/ws.she#L15)_

## Functions

### `WsConn::send`

```she
fn WsConn::send(ws: WsConn, msg: String) Bool
```

_Defined at [`std/ws.she:228`](https://github.com/jeromew21/she/blob/main/std/ws.she#L228)_

### `WsConn::close`

```she
fn WsConn::close(ws: WsConn)
```

_Defined at [`std/ws.she:232`](https://github.com/jeromew21/she/blob/main/std/ws.she#L232)_

### `WsConn::recv`

```she
fn WsConn::recv(ws: WsConn) ?String
```

_Defined at [`std/ws.she:241`](https://github.com/jeromew21/she/blob/main/std/ws.she#L241)_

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

_Defined at [`std/ws.she:319`](https://github.com/jeromew21/she/blob/main/std/ws.she#L319)_

### `WsServer::listen_addr`

```she
fn WsServer::listen_addr(host: String, port: Int) WsServer
```

_Defined at [`std/ws.she:364`](https://github.com/jeromew21/she/blob/main/std/ws.she#L364)_

### `WsServer::listen`

```she
fn WsServer::listen(port: Int) WsServer
```

_Defined at [`std/ws.she:372`](https://github.com/jeromew21/she/blob/main/std/ws.she#L372)_

### `WsServer::port`

```she
fn WsServer::port(srv: WsServer) Int
```

_Defined at [`std/ws.she:376`](https://github.com/jeromew21/she/blob/main/std/ws.she#L376)_

### `WsServer::close`

```she
fn WsServer::close(srv: WsServer)
```

_Defined at [`std/ws.she:380`](https://github.com/jeromew21/she/blob/main/std/ws.she#L380)_

### `WsServer::serve_n`

```she
fn WsServer::serve_n(srv: WsServer, count: Int, handler: fn(WsConn))
```

_Defined at [`std/ws.she:388`](https://github.com/jeromew21/she/blob/main/std/ws.she#L388)_

### `WsServer::serve`

```she
fn WsServer::serve(srv: WsServer, handler: fn(WsConn))
```

_Defined at [`std/ws.she:428`](https://github.com/jeromew21/she/blob/main/std/ws.she#L428)_
