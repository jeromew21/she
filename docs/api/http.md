# `std/http.she`

std/http.she - Fiber-aware HTTP/1.1 & HTTPS/TLS Keep-Alive client and server

Simple `wget`-style HTTP GET request:

```she
import "std/http.she";
import "std/fs.she";
import "std/fmt.she";

fn main() {
    res := Http::get("https://example.com") catch err {
        Fmt::printf("Request failed: %s\n", err.message());
        exit(1);
    };
    Fmt::printf("HTTP %d (%d bytes)\n", res.status, res.body.length());
    Fs::write_file("index.html", res.body) catch err {
        Fmt::printf("Failed to save file: %s\n", err.message());
        exit(1);
    };
}
```

```she
import "std/http.she";
```

## Types

### `TlsSlot` (Struct)

```she
TlsSlot :: struct {
    in_use: Bool,
    closing: Bool,
    refcount: Int,
    ssl: Int,
    ctx: Int,
    fd: Int,
}
```

_Defined at [`std/http.she:35`](https://github.com/jeromew21/she/blob/main/std/http.she#L35)_

### `HttpRequest` (Struct)

Parsed incoming HTTP/1.1 request passed to `HttpServer` handlers.

```she
HttpRequest :: struct {
    method: String,
    path: String,
    raw_path: String,
    query: Map[String, String],
    headers: Map[String, String],
    body: String,
}
```

_Defined at [`std/http.she:376`](https://github.com/jeromew21/she/blob/main/std/http.she#L376)_

### `HttpResponse` (Struct)

HTTP response returned by `Http::*` client calls or `HttpServer` handlers.

```she
HttpResponse :: struct {
    status: Int,
    headers: Map[String, String],
    body: String,
    error: String,
}
```

_Defined at [`std/http.she:386`](https://github.com/jeromew21/she/blob/main/std/http.she#L386)_

### `HttpServer` (Struct)

Fiber-aware HTTP/1.1 server listener.

```she
HttpServer :: struct {
    fd: Int,
    port_num: Int,
    closed: Bool,
}
```

_Defined at [`std/http.she:394`](https://github.com/jeromew21/she/blob/main/std/http.she#L394)_

### `HttpUrl` (Struct)

```she
HttpUrl :: struct {
    host: String,
    port: Int,
    path: String,
    is_tls: Bool,
    error: String,
}
```

_Defined at [`std/http.she:953`](https://github.com/jeromew21/she/blob/main/std/http.she#L953)_

### `HttpClient` (Struct)

```she
HttpClient :: struct {
    host: String,
    port: Int,
    fd: Int,
    is_tls: Bool,
    read_buf: String,
}
```

_Defined at [`std/http.she:1244`](https://github.com/jeromew21/she/blob/main/std/http.she#L1244)_

## Functions

### `tls_connect`

```she
fn tls_connect(host: String, port: Int) Int
```

_Defined at [`std/http.she:165`](https://github.com/jeromew21/she/blob/main/std/http.she#L165)_

### `tls_read`

```she
fn tls_read(handle: Int, max_bytes: Int) String
```

_Defined at [`std/http.she:241`](https://github.com/jeromew21/she/blob/main/std/http.she#L241)_

### `tls_write`

```she
fn tls_write(handle: Int, data: String) Int
```

_Defined at [`std/http.she:294`](https://github.com/jeromew21/she/blob/main/std/http.she#L294)_

### `tls_close`

```she
fn tls_close(handle: Int)
```

_Defined at [`std/http.she:343`](https://github.com/jeromew21/she/blob/main/std/http.she#L343)_

### `HttpResponse::make`

Constructs an `HttpResponse` with the given status code, `Content-Type`, and body.

```she
fn HttpResponse::make(status: Int, content_type: String, body: String) HttpResponse
```

_Defined at [`std/http.she:401`](https://github.com/jeromew21/she/blob/main/std/http.she#L401)_

### `HttpResponse::text`

```she
fn HttpResponse::text(status: Int, body: String) HttpResponse
```

_Defined at [`std/http.she:413`](https://github.com/jeromew21/she/blob/main/std/http.she#L413)_

### `HttpResponse::html`

```she
fn HttpResponse::html(status: Int, body: String) HttpResponse
```

_Defined at [`std/http.she:417`](https://github.com/jeromew21/she/blob/main/std/http.she#L417)_

### `HttpResponse::json`

```she
fn HttpResponse::json(status: Int, body: String) HttpResponse
```

_Defined at [`std/http.she:421`](https://github.com/jeromew21/she/blob/main/std/http.she#L421)_

### `HttpResponse::ok`

```she
fn HttpResponse::ok(body: String) HttpResponse
```

_Defined at [`std/http.she:425`](https://github.com/jeromew21/she/blob/main/std/http.she#L425)_

### `HttpResponse::is_ok`

```she
fn HttpResponse::is_ok(res: HttpResponse) Bool
```

_Defined at [`std/http.she:429`](https://github.com/jeromew21/she/blob/main/std/http.she#L429)_

### `HttpResponse::header`

```she
fn HttpResponse::header(res: HttpResponse, name: String) ?String
```

_Defined at [`std/http.she:433`](https://github.com/jeromew21/she/blob/main/std/http.she#L433)_

### `HttpRequest::header`

```she
fn HttpRequest::header(req: HttpRequest, name: String) ?String
```

_Defined at [`std/http.she:437`](https://github.com/jeromew21/she/blob/main/std/http.she#L437)_

### `http_crlf`

```she
fn http_crlf() String
```

_Defined at [`std/http.she:471`](https://github.com/jeromew21/she/blob/main/std/http.she#L471)_

### `http_io_read`

```she
fn http_io_read(fd: Int, is_tls: Bool, n: Int) String
```

_Defined at [`std/http.she:475`](https://github.com/jeromew21/she/blob/main/std/http.she#L475)_

### `http_io_write`

```she
fn http_io_write(fd: Int, is_tls: Bool, data: String) Int
```

_Defined at [`std/http.she:480`](https://github.com/jeromew21/she/blob/main/std/http.she#L480)_

### `http_io_close`

```she
fn http_io_close(fd: Int, is_tls: Bool)
```

_Defined at [`std/http.she:485`](https://github.com/jeromew21/she/blob/main/std/http.she#L485)_

### `http_read_message_buf`

```she
fn http_read_message_buf(fd: Int, is_tls: Bool, read_until_eof_if_no_len: Bool, no_body: Bool, carry: [String]) String
```

_Defined at [`std/http.she:512`](https://github.com/jeromew21/she/blob/main/std/http.she#L512)_

### `http_read_message_io`

```she
fn http_read_message_io(fd: Int, is_tls: Bool, read_until_eof_if_no_len: Bool) String
```

_Defined at [`std/http.she:663`](https://github.com/jeromew21/she/blob/main/std/http.she#L663)_

### `http_read_message`

```she
fn http_read_message(fd: Int, read_until_eof_if_no_len: Bool) String
```

_Defined at [`std/http.she:706`](https://github.com/jeromew21/she/blob/main/std/http.she#L706)_

### `http_parse_request`

```she
fn http_parse_request(raw: String) HttpRequest
```

_Defined at [`std/http.she:766`](https://github.com/jeromew21/she/blob/main/std/http.she#L766)_

### `http_parse_response`

```she
fn http_parse_response(raw: String) HttpResponse
```

_Defined at [`std/http.she:861`](https://github.com/jeromew21/she/blob/main/std/http.she#L861)_

### `http_parse_url`

```she
fn http_parse_url(url: String) HttpUrl
```

_Defined at [`std/http.she:961`](https://github.com/jeromew21/she/blob/main/std/http.she#L961)_

### `Http::request`

```she
fn Http::request(method: String, url: String, headers: Map[String, String], body: String) HttpResponse ! Error
```

_Defined at [`std/http.she:1043`](https://github.com/jeromew21/she/blob/main/std/http.she#L1043)_

### `Http::get`

Performs an HTTP/HTTPS `GET` request to `url` and returns `HttpResponse ! Error`.

```she
import "std/http.she";

res := try Http::get("https://example.com");
println(res.status, res.body);
```

```she
fn Http::get(url: String) HttpResponse ! Error
```

_Defined at [`std/http.she:1115`](https://github.com/jeromew21/she/blob/main/std/http.she#L1115)_

### `Http::post`

Performs an HTTP `POST` request with the given `Content-Type` and body.

```she
fn Http::post(url: String, content_type: String, body: String) HttpResponse ! Error
```

_Defined at [`std/http.she:1120`](https://github.com/jeromew21/she/blob/main/std/http.she#L1120)_

### `HttpServer::listen_addr`

Starts an HTTP server bound to `host:port` (pass `0` for an ephemeral port).

```she
fn HttpServer::listen_addr(host: String, port: Int) HttpServer ! Error
```

_Defined at [`std/http.she:1125`](https://github.com/jeromew21/she/blob/main/std/http.she#L1125)_

### `HttpServer::listen`

Starts an HTTP server listening on `127.0.0.1:port`.

```she
srv := try HttpServer::listen(8080);
srv.serve(fn(req: HttpRequest) HttpResponse {
    return HttpResponse::ok("hello " + req.path);
});
```

```she
fn HttpServer::listen(port: Int) HttpServer ! Error
```

_Defined at [`std/http.she:1147`](https://github.com/jeromew21/she/blob/main/std/http.she#L1147)_

### `HttpServer::port`

Returns the bound port number of `srv`.

```she
fn HttpServer::port(srv: HttpServer) Int
```

_Defined at [`std/http.she:1152`](https://github.com/jeromew21/she/blob/main/std/http.she#L1152)_

### `HttpServer::close`

Closes the HTTP server listening socket.

```she
fn HttpServer::close(srv: HttpServer)
```

_Defined at [`std/http.she:1157`](https://github.com/jeromew21/she/blob/main/std/http.she#L1157)_

### `HttpServer::accept_and_handle`

```she
fn HttpServer::accept_and_handle(srv: HttpServer, handler: fn(HttpRequest) HttpResponse) Bool
```

_Defined at [`std/http.she:1165`](https://github.com/jeromew21/she/blob/main/std/http.she#L1165)_

### `HttpServer::serve_n`

```she
fn HttpServer::serve_n(srv: HttpServer, count: Int, handler: fn(HttpRequest) HttpResponse)
```

_Defined at [`std/http.she:1184`](https://github.com/jeromew21/she/blob/main/std/http.she#L1184)_

### `HttpServer::serve`

```she
fn HttpServer::serve(srv: HttpServer, handler: fn(HttpRequest) HttpResponse)
```

_Defined at [`std/http.she:1211`](https://github.com/jeromew21/she/blob/main/std/http.she#L1211)_

### `HttpClient::new`

```she
fn HttpClient::new(base_url: String) HttpClient
```

_Defined at [`std/http.she:1252`](https://github.com/jeromew21/she/blob/main/std/http.she#L1252)_

### `HttpClient::close`

```she
fn HttpClient::close(c: HttpClient)
```

_Defined at [`std/http.she:1258`](https://github.com/jeromew21/she/blob/main/std/http.she#L1258)_

### `HttpClient::request`

```she
fn HttpClient::request(c: HttpClient, method: String, path: String, headers: Map[String, String], body: String) HttpResponse ! Error
```

_Defined at [`std/http.she:1266`](https://github.com/jeromew21/she/blob/main/std/http.she#L1266)_

### `HttpClient::get`

```she
fn HttpClient::get(c: HttpClient, path: String) HttpResponse ! Error
```

_Defined at [`std/http.she:1337`](https://github.com/jeromew21/she/blob/main/std/http.she#L1337)_

### `HttpClient::post`

```she
fn HttpClient::post(c: HttpClient, path: String, content_type: String, body: String) HttpResponse ! Error
```

_Defined at [`std/http.she:1341`](https://github.com/jeromew21/she/blob/main/std/http.she#L1341)_
