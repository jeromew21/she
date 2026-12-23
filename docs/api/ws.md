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

_Defined at [`std/ws.she:8`](../../std/ws.she#L8)_

### `WsServer` (Struct)

```she
WsServer :: struct {
    fd: Int,
    port_num: Int,
    closed: Bool,
}
```

_Defined at [`std/ws.she:14`](../../std/ws.she#L14)_

## Functions

### `ws_mask32`

```she
fn ws_mask32(x: Int) Int
```

_Defined at [`std/ws.she:20`](../../std/ws.she#L20)_

### `ws_rotl32`

```she
fn ws_rotl32(x: Int, n: Int) Int
```

_Defined at [`std/ws.she:24`](../../std/ws.she#L24)_

### `ws_sha1_bytes`

```she
fn ws_sha1_bytes(msg: String) [Int]
```

_Defined at [`std/ws.she:31`](../../std/ws.she#L31)_

### `ws_base64`

```she
fn ws_base64(bytes: [Int]) String
```

_Defined at [`std/ws.she:118`](../../std/ws.she#L118)_

### `ws_accept_key`

```she
fn ws_accept_key(client_key: String) String
```

_Defined at [`std/ws.she:149`](../../std/ws.she#L149)_

### `ws_read_exact`

```she
fn ws_read_exact(fd: Int, count: Int) String
```

_Defined at [`std/ws.she:154`](../../std/ws.she#L154)_

### `ws_send_frame`

```she
fn ws_send_frame(ws: WsConn, opcode: Int, payload: String) Bool
```

_Defined at [`std/ws.she:166`](../../std/ws.she#L166)_

### `WsConn::send`

```she
fn WsConn::send(ws: WsConn, msg: String) Bool
```

_Defined at [`std/ws.she:201`](../../std/ws.she#L201)_

### `WsConn::close`

```she
fn WsConn::close(ws: WsConn)
```

_Defined at [`std/ws.she:205`](../../std/ws.she#L205)_

### `WsConn::recv`

```she
fn WsConn::recv(ws: WsConn) ?String
```

_Defined at [`std/ws.she:214`](../../std/ws.she#L214)_

### `Ws::connect`

```she
fn Ws::connect(url: String) WsConn ! Error
```

_Defined at [`std/ws.she:280`](../../std/ws.she#L280)_

### `WsServer::listen_addr`

```she
fn WsServer::listen_addr(host: String, port: Int) WsServer
```

_Defined at [`std/ws.she:315`](../../std/ws.she#L315)_

### `WsServer::listen`

```she
fn WsServer::listen(port: Int) WsServer
```

_Defined at [`std/ws.she:323`](../../std/ws.she#L323)_

### `WsServer::port`

```she
fn WsServer::port(srv: WsServer) Int
```

_Defined at [`std/ws.she:327`](../../std/ws.she#L327)_

### `WsServer::close`

```she
fn WsServer::close(srv: WsServer)
```

_Defined at [`std/ws.she:331`](../../std/ws.she#L331)_

### `WsServer::serve_n`

```she
fn WsServer::serve_n(srv: WsServer, count: Int, handler: fn(WsConn))
```

_Defined at [`std/ws.she:339`](../../std/ws.she#L339)_

### `WsServer::serve`

```she
fn WsServer::serve(srv: WsServer, handler: fn(WsConn))
```

_Defined at [`std/ws.she:379`](../../std/ws.she#L379)_
