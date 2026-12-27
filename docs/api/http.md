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
    gen: Int,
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

_Defined at [`std/http.she:387`](https://github.com/jeromew21/she/blob/main/std/http.she#L387)_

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

_Defined at [`std/http.she:397`](https://github.com/jeromew21/she/blob/main/std/http.she#L397)_

### `HttpServer` (Struct)

Fiber-aware HTTP/1.1 server listener.

```she
HttpServer :: struct {
    fd: Int,
    port_num: Int,
    closed: Bool,
}
```

_Defined at [`std/http.she:405`](https://github.com/jeromew21/she/blob/main/std/http.she#L405)_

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

_Defined at [`std/http.she:1022`](https://github.com/jeromew21/she/blob/main/std/http.she#L1022)_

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

_Defined at [`std/http.she:1317`](https://github.com/jeromew21/she/blob/main/std/http.she#L1317)_

## Functions

### `tls_connect`

```she
fn tls_connect(host: String, port: Int) Int
```

_Defined at [`std/http.she:169`](https://github.com/jeromew21/she/blob/main/std/http.she#L169)_

### `tls_read`

```she
fn tls_read(handle: Int, max_bytes: Int) String
```

_Defined at [`std/http.she:245`](https://github.com/jeromew21/she/blob/main/std/http.she#L245)_

### `tls_write`

```she
fn tls_write(handle: Int, data: String) Int
```

_Defined at [`std/http.she:300`](https://github.com/jeromew21/she/blob/main/std/http.she#L300)_

### `tls_close`

```she
fn tls_close(handle: Int)
```

_Defined at [`std/http.she:351`](https://github.com/jeromew21/she/blob/main/std/http.she#L351)_

### `HttpResponse::make`

Constructs an `HttpResponse` with the given status code, `Content-Type`, and body.

```she
fn HttpResponse::make(status: Int, content_type: String, body: String) HttpResponse
```

_Defined at [`std/http.she:412`](https://github.com/jeromew21/she/blob/main/std/http.she#L412)_

### `HttpResponse::text`

```she
fn HttpResponse::text(status: Int, body: String) HttpResponse
```

_Defined at [`std/http.she:424`](https://github.com/jeromew21/she/blob/main/std/http.she#L424)_

### `HttpResponse::html`

```she
fn HttpResponse::html(status: Int, body: String) HttpResponse
```

_Defined at [`std/http.she:428`](https://github.com/jeromew21/she/blob/main/std/http.she#L428)_

### `HttpResponse::json`

```she
fn HttpResponse::json(status: Int, body: String) HttpResponse
```

_Defined at [`std/http.she:432`](https://github.com/jeromew21/she/blob/main/std/http.she#L432)_

### `HttpResponse::ok`

```she
fn HttpResponse::ok(body: String) HttpResponse
```

_Defined at [`std/http.she:436`](https://github.com/jeromew21/she/blob/main/std/http.she#L436)_

### `HttpResponse::is_ok`

```she
fn HttpResponse::is_ok(res: HttpResponse) Bool
```

_Defined at [`std/http.she:440`](https://github.com/jeromew21/she/blob/main/std/http.she#L440)_

### `HttpResponse::header`

```she
fn HttpResponse::header(res: HttpResponse, name: String) ?String
```

_Defined at [`std/http.she:444`](https://github.com/jeromew21/she/blob/main/std/http.she#L444)_

### `HttpRequest::header`

```she
fn HttpRequest::header(req: HttpRequest, name: String) ?String
```

_Defined at [`std/http.she:448`](https://github.com/jeromew21/she/blob/main/std/http.she#L448)_

### `http_crlf`

```she
fn http_crlf() String
```

_Defined at [`std/http.she:482`](https://github.com/jeromew21/she/blob/main/std/http.she#L482)_

### `http_io_read`

```she
fn http_io_read(fd: Int, is_tls: Bool, n: Int) String
```

_Defined at [`std/http.she:486`](https://github.com/jeromew21/she/blob/main/std/http.she#L486)_

### `http_io_write`

```she
fn http_io_write(fd: Int, is_tls: Bool, data: String) Int
```

_Defined at [`std/http.she:491`](https://github.com/jeromew21/she/blob/main/std/http.she#L491)_

### `http_io_close`

```she
fn http_io_close(fd: Int, is_tls: Bool)
```

_Defined at [`std/http.she:496`](https://github.com/jeromew21/she/blob/main/std/http.she#L496)_

### `http_read_message_buf`

```she
fn http_read_message_buf(fd: Int, is_tls: Bool, read_until_eof_if_no_len: Bool, no_body: Bool, carry: [String]) String
```

_Defined at [`std/http.she:523`](https://github.com/jeromew21/she/blob/main/std/http.she#L523)_

### `http_read_message_io`

```she
fn http_read_message_io(fd: Int, is_tls: Bool, read_until_eof_if_no_len: Bool) String
```

_Defined at [`std/http.she:722`](https://github.com/jeromew21/she/blob/main/std/http.she#L722)_

### `http_read_message`

```she
fn http_read_message(fd: Int, read_until_eof_if_no_len: Bool) String
```

_Defined at [`std/http.she:765`](https://github.com/jeromew21/she/blob/main/std/http.she#L765)_

### `http_parse_request`

```she
fn http_parse_request(raw: String) HttpRequest
```

_Defined at [`std/http.she:825`](https://github.com/jeromew21/she/blob/main/std/http.she#L825)_

### `http_parse_response`

```she
fn http_parse_response(raw: String) HttpResponse
```

_Defined at [`std/http.she:930`](https://github.com/jeromew21/she/blob/main/std/http.she#L930)_

### `http_parse_url`

```she
fn http_parse_url(url: String) HttpUrl
```

_Defined at [`std/http.she:1030`](https://github.com/jeromew21/she/blob/main/std/http.she#L1030)_

### `Http::request`

```she
fn Http::request(method: String, url: String, headers: Map[String, String], body: String) HttpResponse ! Error
```

_Defined at [`std/http.she:1112`](https://github.com/jeromew21/she/blob/main/std/http.she#L1112)_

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

_Defined at [`std/http.she:1188`](https://github.com/jeromew21/she/blob/main/std/http.she#L1188)_

### `Http::post`

Performs an HTTP `POST` request with the given `Content-Type` and body.

```she
fn Http::post(url: String, content_type: String, body: String) HttpResponse ! Error
```

_Defined at [`std/http.she:1193`](https://github.com/jeromew21/she/blob/main/std/http.she#L1193)_

### `HttpServer::listen_addr`

Starts an HTTP server bound to `host:port` (pass `0` for an ephemeral port).

```she
fn HttpServer::listen_addr(host: String, port: Int) HttpServer ! Error
```

_Defined at [`std/http.she:1198`](https://github.com/jeromew21/she/blob/main/std/http.she#L1198)_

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

_Defined at [`std/http.she:1220`](https://github.com/jeromew21/she/blob/main/std/http.she#L1220)_

### `HttpServer::port`

Returns the bound port number of `srv`.

```she
fn HttpServer::port(srv: HttpServer) Int
```

_Defined at [`std/http.she:1225`](https://github.com/jeromew21/she/blob/main/std/http.she#L1225)_

### `HttpServer::close`

Closes the HTTP server listening socket.

```she
fn HttpServer::close(srv: HttpServer)
```

_Defined at [`std/http.she:1230`](https://github.com/jeromew21/she/blob/main/std/http.she#L1230)_

### `HttpServer::accept_and_handle`

```she
fn HttpServer::accept_and_handle(srv: HttpServer, handler: fn(HttpRequest) HttpResponse) Bool
```

_Defined at [`std/http.she:1238`](https://github.com/jeromew21/she/blob/main/std/http.she#L1238)_

### `HttpServer::serve_n`

```she
fn HttpServer::serve_n(srv: HttpServer, count: Int, handler: fn(HttpRequest) HttpResponse)
```

_Defined at [`std/http.she:1257`](https://github.com/jeromew21/she/blob/main/std/http.she#L1257)_

### `HttpServer::serve`

```she
fn HttpServer::serve(srv: HttpServer, handler: fn(HttpRequest) HttpResponse)
```

_Defined at [`std/http.she:1284`](https://github.com/jeromew21/she/blob/main/std/http.she#L1284)_

### `HttpClient::new`

```she
fn HttpClient::new(base_url: String) HttpClient
```

_Defined at [`std/http.she:1325`](https://github.com/jeromew21/she/blob/main/std/http.she#L1325)_

### `HttpClient::close`

```she
fn HttpClient::close(c: HttpClient)
```

_Defined at [`std/http.she:1331`](https://github.com/jeromew21/she/blob/main/std/http.she#L1331)_

### `HttpClient::request`

```she
fn HttpClient::request(c: HttpClient, method: String, path: String, headers: Map[String, String], body: String) HttpResponse ! Error
```

_Defined at [`std/http.she:1339`](https://github.com/jeromew21/she/blob/main/std/http.she#L1339)_

### `HttpClient::get`

```she
fn HttpClient::get(c: HttpClient, path: String) HttpResponse ! Error
```

_Defined at [`std/http.she:1413`](https://github.com/jeromew21/she/blob/main/std/http.she#L1413)_

### `HttpClient::post`

```she
fn HttpClient::post(c: HttpClient, path: String, content_type: String, body: String) HttpResponse ! Error
```

_Defined at [`std/http.she:1417`](https://github.com/jeromew21/she/blob/main/std/http.she#L1417)_
