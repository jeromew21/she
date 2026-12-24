# `std/http.she`

std/http.she - Fiber-aware HTTP/1.1 Keep-Alive client and server

```she
import "std/http.she";
```

## Types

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

_Defined at [`std/http.she:6`](https://github.com/jeromew21/she/blob/main/std/http.she#L6)_

### `HttpResponse` (Struct)

```she
HttpResponse :: struct {
    status: Int,
    headers: Map[String, String],
    body: String,
    error: String,
}
```

_Defined at [`std/http.she:15`](https://github.com/jeromew21/she/blob/main/std/http.she#L15)_

### `HttpServer` (Struct)

```she
HttpServer :: struct {
    fd: Int,
    port_num: Int,
    closed: Bool,
}
```

_Defined at [`std/http.she:22`](https://github.com/jeromew21/she/blob/main/std/http.she#L22)_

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

_Defined at [`std/http.she:384`](https://github.com/jeromew21/she/blob/main/std/http.she#L384)_

### `HttpClient` (Struct)

```she
HttpClient :: struct {
    host: String,
    port: Int,
    fd: Int,
    is_tls: Bool,
}
```

_Defined at [`std/http.she:613`](https://github.com/jeromew21/she/blob/main/std/http.she#L613)_

## Functions

### `HttpResponse::make`

```she
fn HttpResponse::make(status: Int, content_type: String, body: String) HttpResponse
```

_Defined at [`std/http.she:28`](https://github.com/jeromew21/she/blob/main/std/http.she#L28)_

### `HttpResponse::text`

```she
fn HttpResponse::text(status: Int, body: String) HttpResponse
```

_Defined at [`std/http.she:40`](https://github.com/jeromew21/she/blob/main/std/http.she#L40)_

### `HttpResponse::html`

```she
fn HttpResponse::html(status: Int, body: String) HttpResponse
```

_Defined at [`std/http.she:44`](https://github.com/jeromew21/she/blob/main/std/http.she#L44)_

### `HttpResponse::json`

```she
fn HttpResponse::json(status: Int, body: String) HttpResponse
```

_Defined at [`std/http.she:48`](https://github.com/jeromew21/she/blob/main/std/http.she#L48)_

### `HttpResponse::ok`

```she
fn HttpResponse::ok(body: String) HttpResponse
```

_Defined at [`std/http.she:52`](https://github.com/jeromew21/she/blob/main/std/http.she#L52)_

### `HttpResponse::is_ok`

```she
fn HttpResponse::is_ok(res: HttpResponse) Bool
```

_Defined at [`std/http.she:56`](https://github.com/jeromew21/she/blob/main/std/http.she#L56)_

### `HttpResponse::header`

```she
fn HttpResponse::header(res: HttpResponse, name: String) ?String
```

_Defined at [`std/http.she:60`](https://github.com/jeromew21/she/blob/main/std/http.she#L60)_

### `HttpRequest::header`

```she
fn HttpRequest::header(req: HttpRequest, name: String) ?String
```

_Defined at [`std/http.she:64`](https://github.com/jeromew21/she/blob/main/std/http.she#L64)_

### `http_crlf`

```she
fn http_crlf() String
```

_Defined at [`std/http.she:98`](https://github.com/jeromew21/she/blob/main/std/http.she#L98)_

### `http_io_read`

```she
fn http_io_read(fd: Int, is_tls: Bool, n: Int) String
```

_Defined at [`std/http.she:102`](https://github.com/jeromew21/she/blob/main/std/http.she#L102)_

### `http_io_write`

```she
fn http_io_write(fd: Int, is_tls: Bool, data: String) Int
```

_Defined at [`std/http.she:107`](https://github.com/jeromew21/she/blob/main/std/http.she#L107)_

### `http_io_close`

```she
fn http_io_close(fd: Int, is_tls: Bool)
```

_Defined at [`std/http.she:112`](https://github.com/jeromew21/she/blob/main/std/http.she#L112)_

### `http_read_message_io`

```she
fn http_read_message_io(fd: Int, is_tls: Bool, read_until_eof_if_no_len: Bool) String
```

_Defined at [`std/http.she:120`](https://github.com/jeromew21/she/blob/main/std/http.she#L120)_

### `http_read_message`

```she
fn http_read_message(fd: Int, read_until_eof_if_no_len: Bool) String
```

_Defined at [`std/http.she:205`](https://github.com/jeromew21/she/blob/main/std/http.she#L205)_

### `http_parse_request`

```she
fn http_parse_request(raw: String) HttpRequest
```

_Defined at [`std/http.she:252`](https://github.com/jeromew21/she/blob/main/std/http.she#L252)_

### `http_parse_response`

```she
fn http_parse_response(raw: String) HttpResponse
```

_Defined at [`std/http.she:331`](https://github.com/jeromew21/she/blob/main/std/http.she#L331)_

### `http_parse_url`

```she
fn http_parse_url(url: String) HttpUrl
```

_Defined at [`std/http.she:392`](https://github.com/jeromew21/she/blob/main/std/http.she#L392)_

### `Http::request`

```she
fn Http::request(method: String, url: String, headers: Map[String, String], body: String) HttpResponse
```

_Defined at [`std/http.she:424`](https://github.com/jeromew21/she/blob/main/std/http.she#L424)_

### `Http::get`

Sends an HTTP GET request to `url` and returns the `HttpResponse`.

```she
res := Http::get("http://127.0.0.1:8080/health");
if res.is_ok() { println(res.body); }
```

```she
fn Http::get(url: String) HttpResponse
```

_Defined at [`std/http.she:487`](https://github.com/jeromew21/she/blob/main/std/http.she#L487)_

### `Http::post`

```she
fn Http::post(url: String, content_type: String, body: String) HttpResponse
```

_Defined at [`std/http.she:491`](https://github.com/jeromew21/she/blob/main/std/http.she#L491)_

### `HttpServer::listen_addr`

```she
fn HttpServer::listen_addr(host: String, port: Int) HttpServer
```

_Defined at [`std/http.she:497`](https://github.com/jeromew21/she/blob/main/std/http.she#L497)_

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

_Defined at [`std/http.she:519`](https://github.com/jeromew21/she/blob/main/std/http.she#L519)_

### `HttpServer::port`

```she
fn HttpServer::port(srv: HttpServer) Int
```

_Defined at [`std/http.she:523`](https://github.com/jeromew21/she/blob/main/std/http.she#L523)_

### `HttpServer::close`

```she
fn HttpServer::close(srv: HttpServer)
```

_Defined at [`std/http.she:527`](https://github.com/jeromew21/she/blob/main/std/http.she#L527)_

### `HttpServer::accept_and_handle`

```she
fn HttpServer::accept_and_handle(srv: HttpServer, handler: fn(HttpRequest) HttpResponse) Bool
```

_Defined at [`std/http.she:535`](https://github.com/jeromew21/she/blob/main/std/http.she#L535)_

### `HttpServer::serve_n`

```she
fn HttpServer::serve_n(srv: HttpServer, count: Int, handler: fn(HttpRequest) HttpResponse)
```

_Defined at [`std/http.she:554`](https://github.com/jeromew21/she/blob/main/std/http.she#L554)_

### `HttpServer::serve`

```she
fn HttpServer::serve(srv: HttpServer, handler: fn(HttpRequest) HttpResponse)
```

_Defined at [`std/http.she:581`](https://github.com/jeromew21/she/blob/main/std/http.she#L581)_

### `HttpClient::new`

```she
fn HttpClient::new(base_url: String) HttpClient
```

_Defined at [`std/http.she:620`](https://github.com/jeromew21/she/blob/main/std/http.she#L620)_

### `HttpClient::close`

```she
fn HttpClient::close(c: HttpClient)
```

_Defined at [`std/http.she:626`](https://github.com/jeromew21/she/blob/main/std/http.she#L626)_

### `HttpClient::request`

```she
fn HttpClient::request(c: HttpClient, method: String, path: String, headers: Map[String, String], body: String) HttpResponse
```

_Defined at [`std/http.she:633`](https://github.com/jeromew21/she/blob/main/std/http.she#L633)_

### `HttpClient::get`

```she
fn HttpClient::get(c: HttpClient, path: String) HttpResponse
```

_Defined at [`std/http.she:691`](https://github.com/jeromew21/she/blob/main/std/http.she#L691)_

### `HttpClient::post`

```she
fn HttpClient::post(c: HttpClient, path: String, content_type: String, body: String) HttpResponse
```

_Defined at [`std/http.she:695`](https://github.com/jeromew21/she/blob/main/std/http.she#L695)_
