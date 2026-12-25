# `std/http.she`

std/http.she - Fiber-aware HTTP/1.1 Keep-Alive client and server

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

_Defined at [`std/http.she:15`](https://github.com/jeromew21/she/blob/main/std/http.she#L15)_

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

_Defined at [`std/http.she:338`](https://github.com/jeromew21/she/blob/main/std/http.she#L338)_

### `HttpResponse` (Struct)

```she
HttpResponse :: struct {
    status: Int,
    headers: Map[String, String],
    body: String,
    error: String,
}
```

_Defined at [`std/http.she:347`](https://github.com/jeromew21/she/blob/main/std/http.she#L347)_

### `HttpServer` (Struct)

```she
HttpServer :: struct {
    fd: Int,
    port_num: Int,
    closed: Bool,
}
```

_Defined at [`std/http.she:354`](https://github.com/jeromew21/she/blob/main/std/http.she#L354)_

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

_Defined at [`std/http.she:716`](https://github.com/jeromew21/she/blob/main/std/http.she#L716)_

### `HttpClient` (Struct)

```she
HttpClient :: struct {
    host: String,
    port: Int,
    fd: Int,
    is_tls: Bool,
}
```

_Defined at [`std/http.she:945`](https://github.com/jeromew21/she/blob/main/std/http.she#L945)_

## Functions

### `tls_connect`

```she
fn tls_connect(host: String, port: Int) Int
```

_Defined at [`std/http.she:145`](https://github.com/jeromew21/she/blob/main/std/http.she#L145)_

### `tls_read`

```she
fn tls_read(handle: Int, max_bytes: Int) String
```

_Defined at [`std/http.she:221`](https://github.com/jeromew21/she/blob/main/std/http.she#L221)_

### `tls_write`

```she
fn tls_write(handle: Int, data: String) Int
```

_Defined at [`std/http.she:265`](https://github.com/jeromew21/she/blob/main/std/http.she#L265)_

### `tls_close`

```she
fn tls_close(handle: Int)
```

_Defined at [`std/http.she:306`](https://github.com/jeromew21/she/blob/main/std/http.she#L306)_

### `HttpResponse::make`

```she
fn HttpResponse::make(status: Int, content_type: String, body: String) HttpResponse
```

_Defined at [`std/http.she:360`](https://github.com/jeromew21/she/blob/main/std/http.she#L360)_

### `HttpResponse::text`

```she
fn HttpResponse::text(status: Int, body: String) HttpResponse
```

_Defined at [`std/http.she:372`](https://github.com/jeromew21/she/blob/main/std/http.she#L372)_

### `HttpResponse::html`

```she
fn HttpResponse::html(status: Int, body: String) HttpResponse
```

_Defined at [`std/http.she:376`](https://github.com/jeromew21/she/blob/main/std/http.she#L376)_

### `HttpResponse::json`

```she
fn HttpResponse::json(status: Int, body: String) HttpResponse
```

_Defined at [`std/http.she:380`](https://github.com/jeromew21/she/blob/main/std/http.she#L380)_

### `HttpResponse::ok`

```she
fn HttpResponse::ok(body: String) HttpResponse
```

_Defined at [`std/http.she:384`](https://github.com/jeromew21/she/blob/main/std/http.she#L384)_

### `HttpResponse::is_ok`

```she
fn HttpResponse::is_ok(res: HttpResponse) Bool
```

_Defined at [`std/http.she:388`](https://github.com/jeromew21/she/blob/main/std/http.she#L388)_

### `HttpResponse::header`

```she
fn HttpResponse::header(res: HttpResponse, name: String) ?String
```

_Defined at [`std/http.she:392`](https://github.com/jeromew21/she/blob/main/std/http.she#L392)_

### `HttpRequest::header`

```she
fn HttpRequest::header(req: HttpRequest, name: String) ?String
```

_Defined at [`std/http.she:396`](https://github.com/jeromew21/she/blob/main/std/http.she#L396)_

### `http_crlf`

```she
fn http_crlf() String
```

_Defined at [`std/http.she:430`](https://github.com/jeromew21/she/blob/main/std/http.she#L430)_

### `http_io_read`

```she
fn http_io_read(fd: Int, is_tls: Bool, n: Int) String
```

_Defined at [`std/http.she:434`](https://github.com/jeromew21/she/blob/main/std/http.she#L434)_

### `http_io_write`

```she
fn http_io_write(fd: Int, is_tls: Bool, data: String) Int
```

_Defined at [`std/http.she:439`](https://github.com/jeromew21/she/blob/main/std/http.she#L439)_

### `http_io_close`

```she
fn http_io_close(fd: Int, is_tls: Bool)
```

_Defined at [`std/http.she:444`](https://github.com/jeromew21/she/blob/main/std/http.she#L444)_

### `http_read_message_io`

```she
fn http_read_message_io(fd: Int, is_tls: Bool, read_until_eof_if_no_len: Bool) String
```

_Defined at [`std/http.she:452`](https://github.com/jeromew21/she/blob/main/std/http.she#L452)_

### `http_read_message`

```she
fn http_read_message(fd: Int, read_until_eof_if_no_len: Bool) String
```

_Defined at [`std/http.she:537`](https://github.com/jeromew21/she/blob/main/std/http.she#L537)_

### `http_parse_request`

```she
fn http_parse_request(raw: String) HttpRequest
```

_Defined at [`std/http.she:584`](https://github.com/jeromew21/she/blob/main/std/http.she#L584)_

### `http_parse_response`

```she
fn http_parse_response(raw: String) HttpResponse
```

_Defined at [`std/http.she:663`](https://github.com/jeromew21/she/blob/main/std/http.she#L663)_

### `http_parse_url`

```she
fn http_parse_url(url: String) HttpUrl
```

_Defined at [`std/http.she:724`](https://github.com/jeromew21/she/blob/main/std/http.she#L724)_

### `Http::request`

```she
fn Http::request(method: String, url: String, headers: Map[String, String], body: String) HttpResponse
```

_Defined at [`std/http.she:756`](https://github.com/jeromew21/she/blob/main/std/http.she#L756)_

### `Http::get`

Sends an HTTP GET request to `url` and returns the `HttpResponse`.

```she
res := Http::get("http://127.0.0.1:8080/health");
if res.is_ok() { println(res.body); }
```

```she
fn Http::get(url: String) HttpResponse
```

_Defined at [`std/http.she:819`](https://github.com/jeromew21/she/blob/main/std/http.she#L819)_

### `Http::post`

```she
fn Http::post(url: String, content_type: String, body: String) HttpResponse
```

_Defined at [`std/http.she:823`](https://github.com/jeromew21/she/blob/main/std/http.she#L823)_

### `HttpServer::listen_addr`

```she
fn HttpServer::listen_addr(host: String, port: Int) HttpServer
```

_Defined at [`std/http.she:829`](https://github.com/jeromew21/she/blob/main/std/http.she#L829)_

### `HttpServer::listen`

Starts an HTTP server listening on `0.0.0.0:port`.

```she
srv := HttpServer::listen(8080);
srv.serve(fn(req: HttpRequest) HttpResponse {
    return HttpResponse::ok("hello " + req.path);
});
```

```she
fn HttpServer::listen(port: Int) HttpServer
```

_Defined at [`std/http.she:851`](https://github.com/jeromew21/she/blob/main/std/http.she#L851)_

### `HttpServer::port`

```she
fn HttpServer::port(srv: HttpServer) Int
```

_Defined at [`std/http.she:855`](https://github.com/jeromew21/she/blob/main/std/http.she#L855)_

### `HttpServer::close`

```she
fn HttpServer::close(srv: HttpServer)
```

_Defined at [`std/http.she:859`](https://github.com/jeromew21/she/blob/main/std/http.she#L859)_

### `HttpServer::accept_and_handle`

```she
fn HttpServer::accept_and_handle(srv: HttpServer, handler: fn(HttpRequest) HttpResponse) Bool
```

_Defined at [`std/http.she:867`](https://github.com/jeromew21/she/blob/main/std/http.she#L867)_

### `HttpServer::serve_n`

```she
fn HttpServer::serve_n(srv: HttpServer, count: Int, handler: fn(HttpRequest) HttpResponse)
```

_Defined at [`std/http.she:886`](https://github.com/jeromew21/she/blob/main/std/http.she#L886)_

### `HttpServer::serve`

```she
fn HttpServer::serve(srv: HttpServer, handler: fn(HttpRequest) HttpResponse)
```

_Defined at [`std/http.she:913`](https://github.com/jeromew21/she/blob/main/std/http.she#L913)_

### `HttpClient::new`

```she
fn HttpClient::new(base_url: String) HttpClient
```

_Defined at [`std/http.she:952`](https://github.com/jeromew21/she/blob/main/std/http.she#L952)_

### `HttpClient::close`

```she
fn HttpClient::close(c: HttpClient)
```

_Defined at [`std/http.she:958`](https://github.com/jeromew21/she/blob/main/std/http.she#L958)_

### `HttpClient::request`

```she
fn HttpClient::request(c: HttpClient, method: String, path: String, headers: Map[String, String], body: String) HttpResponse
```

_Defined at [`std/http.she:965`](https://github.com/jeromew21/she/blob/main/std/http.she#L965)_

### `HttpClient::get`

```she
fn HttpClient::get(c: HttpClient, path: String) HttpResponse
```

_Defined at [`std/http.she:1023`](https://github.com/jeromew21/she/blob/main/std/http.she#L1023)_

### `HttpClient::post`

```she
fn HttpClient::post(c: HttpClient, path: String, content_type: String, body: String) HttpResponse
```

_Defined at [`std/http.she:1027`](https://github.com/jeromew21/she/blob/main/std/http.she#L1027)_
