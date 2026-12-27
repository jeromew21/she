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

_Defined at [`std/ws.she:9`](https://github.com/jeromew21/she/blob/main/std/ws.she#L9)_

### `WsServer` (Struct)

```she
WsServer :: struct {
    fd: Int,
    port_num: Int,
    closed: Bool,
}
```

_Defined at [`std/ws.she:16`](https://github.com/jeromew21/she/blob/main/std/ws.she#L16)_

## Functions

### `WsConn::send`

```she
fn WsConn::send(ws: WsConn, msg: String) ! Error
```

_Defined at [`std/ws.she:207`](https://github.com/jeromew21/she/blob/main/std/ws.she#L207)_

### `WsConn::close`

```she
fn WsConn::close(ws: WsConn)
```

_Defined at [`std/ws.she:213`](https://github.com/jeromew21/she/blob/main/std/ws.she#L213)_

### `WsConn::recv`

```she
fn WsConn::recv(ws: WsConn) ?String ! Error
```

_Defined at [`std/ws.she:222`](https://github.com/jeromew21/she/blob/main/std/ws.she#L222)_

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

_Defined at [`std/ws.she:339`](https://github.com/jeromew21/she/blob/main/std/ws.she#L339)_

### `WsServer::listen_addr`

```she
fn WsServer::listen_addr(host: String, port: Int) WsServer ! Error
```

_Defined at [`std/ws.she:387`](https://github.com/jeromew21/she/blob/main/std/ws.she#L387)_

### `WsServer::listen`

```she
fn WsServer::listen(port: Int) WsServer ! Error
```

_Defined at [`std/ws.she:397`](https://github.com/jeromew21/she/blob/main/std/ws.she#L397)_

### `WsServer::port`

```she
fn WsServer::port(srv: WsServer) Int
```

_Defined at [`std/ws.she:401`](https://github.com/jeromew21/she/blob/main/std/ws.she#L401)_

### `WsServer::close`

```she
fn WsServer::close(srv: WsServer)
```

_Defined at [`std/ws.she:405`](https://github.com/jeromew21/she/blob/main/std/ws.she#L405)_

### `WsServer::serve_n`

```she
fn WsServer::serve_n(srv: WsServer, count: Int, handler: fn(WsConn))
```

_Defined at [`std/ws.she:413`](https://github.com/jeromew21/she/blob/main/std/ws.she#L413)_

### `WsServer::serve`

```she
fn WsServer::serve(srv: WsServer, handler: fn(WsConn))
```

_Defined at [`std/ws.she:456`](https://github.com/jeromew21/she/blob/main/std/ws.she#L456)_
