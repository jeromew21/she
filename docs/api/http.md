# `std/http.she`

std/http.she - Fiber-aware HTTP/1.1 & HTTPS/TLS Keep-Alive client and server

Simple `wget`-style HTTP GET request:

```she
import "std/http.she";
import "std/fs.she";
import "std/fmt.she";

fn main() {
    res := try Http::get("https://example.com");
    if res.error != "" {
        Fmt::printf("Request failed: %s\n", res.error);
        exit(1);
    }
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

_Defined at [`std/http.she:36`](https://github.com/jeromew21/she/blob/main/std/http.she#L36)_

### `HttpRequest` (Struct)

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

_Defined at [`std/http.she:359`](https://github.com/jeromew21/she/blob/main/std/http.she#L359)_

### `HttpResponse` (Struct)

```she
HttpResponse :: struct {
    status: Int,
    headers: Map[String, String],
    body: String,
    error: String,
}
```

_Defined at [`std/http.she:368`](https://github.com/jeromew21/she/blob/main/std/http.she#L368)_

### `HttpServer` (Struct)

```she
HttpServer :: struct {
    fd: Int,
    port_num: Int,
    closed: Bool,
}
```

_Defined at [`std/http.she:375`](https://github.com/jeromew21/she/blob/main/std/http.she#L375)_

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

_Defined at [`std/http.she:877`](https://github.com/jeromew21/she/blob/main/std/http.she#L877)_

### `HttpClient` (Struct)

```she
HttpClient :: struct {
    host: String,
    port: Int,
    fd: Int,
    is_tls: Bool,
}
```

_Defined at [`std/http.she:1157`](https://github.com/jeromew21/she/blob/main/std/http.she#L1157)_

## Functions

### `tls_connect`

```she
fn tls_connect(host: String, port: Int) Int
```

_Defined at [`std/http.she:166`](https://github.com/jeromew21/she/blob/main/std/http.she#L166)_

### `tls_read`

```she
fn tls_read(handle: Int, max_bytes: Int) String
```

_Defined at [`std/http.she:242`](https://github.com/jeromew21/she/blob/main/std/http.she#L242)_

### `tls_write`

```she
fn tls_write(handle: Int, data: String) Int
```

_Defined at [`std/http.she:286`](https://github.com/jeromew21/she/blob/main/std/http.she#L286)_

### `tls_close`

```she
fn tls_close(handle: Int)
```

_Defined at [`std/http.she:327`](https://github.com/jeromew21/she/blob/main/std/http.she#L327)_

### `HttpResponse::make`

```she
fn HttpResponse::make(status: Int, content_type: String, body: String) HttpResponse
```

_Defined at [`std/http.she:381`](https://github.com/jeromew21/she/blob/main/std/http.she#L381)_

### `HttpResponse::text`

```she
fn HttpResponse::text(status: Int, body: String) HttpResponse
```

_Defined at [`std/http.she:393`](https://github.com/jeromew21/she/blob/main/std/http.she#L393)_

### `HttpResponse::html`

```she
fn HttpResponse::html(status: Int, body: String) HttpResponse
```

_Defined at [`std/http.she:397`](https://github.com/jeromew21/she/blob/main/std/http.she#L397)_

### `HttpResponse::json`

```she
fn HttpResponse::json(status: Int, body: String) HttpResponse
```

_Defined at [`std/http.she:401`](https://github.com/jeromew21/she/blob/main/std/http.she#L401)_

### `HttpResponse::ok`

```she
fn HttpResponse::ok(body: String) HttpResponse
```

_Defined at [`std/http.she:405`](https://github.com/jeromew21/she/blob/main/std/http.she#L405)_

### `HttpResponse::is_ok`

```she
fn HttpResponse::is_ok(res: HttpResponse) Bool
```

_Defined at [`std/http.she:409`](https://github.com/jeromew21/she/blob/main/std/http.she#L409)_

### `HttpResponse::header`

```she
fn HttpResponse::header(res: HttpResponse, name: String) ?String
```

_Defined at [`std/http.she:413`](https://github.com/jeromew21/she/blob/main/std/http.she#L413)_

### `HttpRequest::header`

```she
fn HttpRequest::header(req: HttpRequest, name: String) ?String
```

_Defined at [`std/http.she:417`](https://github.com/jeromew21/she/blob/main/std/http.she#L417)_

### `http_crlf`

```she
fn http_crlf() String
```

_Defined at [`std/http.she:451`](https://github.com/jeromew21/she/blob/main/std/http.she#L451)_

### `http_io_read`

```she
fn http_io_read(fd: Int, is_tls: Bool, n: Int) String
```

_Defined at [`std/http.she:455`](https://github.com/jeromew21/she/blob/main/std/http.she#L455)_

### `http_io_write`

```she
fn http_io_write(fd: Int, is_tls: Bool, data: String) Int
```

_Defined at [`std/http.she:460`](https://github.com/jeromew21/she/blob/main/std/http.she#L460)_

### `http_io_close`

```she
fn http_io_close(fd: Int, is_tls: Bool)
```

_Defined at [`std/http.she:465`](https://github.com/jeromew21/she/blob/main/std/http.she#L465)_

### `http_read_message_io`

```she
fn http_read_message_io(fd: Int, is_tls: Bool, read_until_eof_if_no_len: Bool) String
```

_Defined at [`std/http.she:473`](https://github.com/jeromew21/she/blob/main/std/http.she#L473)_

### `http_read_message`

```she
fn http_read_message(fd: Int, read_until_eof_if_no_len: Bool) String
```

_Defined at [`std/http.she:630`](https://github.com/jeromew21/she/blob/main/std/http.she#L630)_

### `http_parse_request`

```she
fn http_parse_request(raw: String) HttpRequest
```

_Defined at [`std/http.she:690`](https://github.com/jeromew21/she/blob/main/std/http.she#L690)_

### `http_parse_response`

```she
fn http_parse_response(raw: String) HttpResponse
```

_Defined at [`std/http.she:785`](https://github.com/jeromew21/she/blob/main/std/http.she#L785)_

### `http_parse_url`

```she
fn http_parse_url(url: String) HttpUrl
```

_Defined at [`std/http.she:885`](https://github.com/jeromew21/she/blob/main/std/http.she#L885)_

### `Http::request`

```she
fn Http::request(method: String, url: String, headers: Map[String, String], body: String) HttpResponse ! Error
```

_Defined at [`std/http.she:967`](https://github.com/jeromew21/she/blob/main/std/http.she#L967)_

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

_Defined at [`std/http.she:1033`](https://github.com/jeromew21/she/blob/main/std/http.she#L1033)_

### `Http::post`

```she
fn Http::post(url: String, content_type: String, body: String) HttpResponse ! Error
```

_Defined at [`std/http.she:1037`](https://github.com/jeromew21/she/blob/main/std/http.she#L1037)_

### `HttpServer::listen_addr`

```she
fn HttpServer::listen_addr(host: String, port: Int) HttpServer ! Error
```

_Defined at [`std/http.she:1041`](https://github.com/jeromew21/she/blob/main/std/http.she#L1041)_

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

_Defined at [`std/http.she:1063`](https://github.com/jeromew21/she/blob/main/std/http.she#L1063)_

### `HttpServer::port`

```she
fn HttpServer::port(srv: HttpServer) Int
```

_Defined at [`std/http.she:1067`](https://github.com/jeromew21/she/blob/main/std/http.she#L1067)_

### `HttpServer::close`

```she
fn HttpServer::close(srv: HttpServer)
```

_Defined at [`std/http.she:1071`](https://github.com/jeromew21/she/blob/main/std/http.she#L1071)_

### `HttpServer::accept_and_handle`

```she
fn HttpServer::accept_and_handle(srv: HttpServer, handler: fn(HttpRequest) HttpResponse) Bool
```

_Defined at [`std/http.she:1079`](https://github.com/jeromew21/she/blob/main/std/http.she#L1079)_

### `HttpServer::serve_n`

```she
fn HttpServer::serve_n(srv: HttpServer, count: Int, handler: fn(HttpRequest) HttpResponse)
```

_Defined at [`std/http.she:1098`](https://github.com/jeromew21/she/blob/main/std/http.she#L1098)_

### `HttpServer::serve`

```she
fn HttpServer::serve(srv: HttpServer, handler: fn(HttpRequest) HttpResponse)
```

_Defined at [`std/http.she:1125`](https://github.com/jeromew21/she/blob/main/std/http.she#L1125)_

### `HttpClient::new`

```she
fn HttpClient::new(base_url: String) HttpClient
```

_Defined at [`std/http.she:1164`](https://github.com/jeromew21/she/blob/main/std/http.she#L1164)_

### `HttpClient::close`

```she
fn HttpClient::close(c: HttpClient)
```

_Defined at [`std/http.she:1170`](https://github.com/jeromew21/she/blob/main/std/http.she#L1170)_

### `HttpClient::request`

```she
fn HttpClient::request(c: HttpClient, method: String, path: String, headers: Map[String, String], body: String) HttpResponse ! Error
```

_Defined at [`std/http.she:1177`](https://github.com/jeromew21/she/blob/main/std/http.she#L1177)_

### `HttpClient::get`

```she
fn HttpClient::get(c: HttpClient, path: String) HttpResponse ! Error
```

_Defined at [`std/http.she:1240`](https://github.com/jeromew21/she/blob/main/std/http.she#L1240)_

### `HttpClient::post`

```she
fn HttpClient::post(c: HttpClient, path: String, content_type: String, body: String) HttpResponse ! Error
```

_Defined at [`std/http.she:1244`](https://github.com/jeromew21/she/blob/main/std/http.she#L1244)_
