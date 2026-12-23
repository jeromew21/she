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

_Defined at [`std/http.she:6`](../../std/http.she#L6)_

### `HttpResponse` (Struct)

```she
HttpResponse :: struct {
    status: Int,
    headers: Map[String, String],
    body: String,
    error: String,
}
```

_Defined at [`std/http.she:15`](../../std/http.she#L15)_

### `HttpServer` (Struct)

```she
HttpServer :: struct {
    fd: Int,
    port_num: Int,
    closed: Bool,
}
```

_Defined at [`std/http.she:22`](../../std/http.she#L22)_

### `HttpUrl` (Struct)

```she
HttpUrl :: struct {
    host: String,
    port: Int,
    path: String,
    error: String,
}
```

_Defined at [`std/http.she:339`](../../std/http.she#L339)_

### `HttpClient` (Struct)

```she
HttpClient :: struct {
    host: String,
    port: Int,
    fd: Int,
}
```

_Defined at [`std/http.she:544`](../../std/http.she#L544)_

## Functions

### `HttpResponse::make`

```she
fn HttpResponse::make(status: Int, content_type: String, body: String) HttpResponse
```

_Defined at [`std/http.she:28`](../../std/http.she#L28)_

### `HttpResponse::text`

```she
fn HttpResponse::text(status: Int, body: String) HttpResponse
```

_Defined at [`std/http.she:40`](../../std/http.she#L40)_

### `HttpResponse::html`

```she
fn HttpResponse::html(status: Int, body: String) HttpResponse
```

_Defined at [`std/http.she:44`](../../std/http.she#L44)_

### `HttpResponse::json`

```she
fn HttpResponse::json(status: Int, body: String) HttpResponse
```

_Defined at [`std/http.she:48`](../../std/http.she#L48)_

### `HttpResponse::ok`

```she
fn HttpResponse::ok(body: String) HttpResponse
```

_Defined at [`std/http.she:52`](../../std/http.she#L52)_

### `HttpResponse::is_ok`

```she
fn HttpResponse::is_ok(res: HttpResponse) Bool
```

_Defined at [`std/http.she:56`](../../std/http.she#L56)_

### `HttpResponse::header`

```she
fn HttpResponse::header(res: HttpResponse, name: String) ?String
```

_Defined at [`std/http.she:60`](../../std/http.she#L60)_

### `HttpRequest::header`

```she
fn HttpRequest::header(req: HttpRequest, name: String) ?String
```

_Defined at [`std/http.she:64`](../../std/http.she#L64)_

### `http_status_text`

```she
fn http_status_text(code: Int) String
```

_Defined at [`std/http.she:68`](../../std/http.she#L68)_

### `http_parse_query`

```she
fn http_parse_query(qs: String) Map[String, String]
```

_Defined at [`std/http.she:80`](../../std/http.she#L80)_

### `http_crlf`

```she
fn http_crlf() String
```

_Defined at [`std/http.she:98`](../../std/http.she#L98)_

### `http_read_message`

```she
fn http_read_message(fd: Int, read_until_eof_if_no_len: Bool) String
```

_Defined at [`std/http.she:102`](../../std/http.she#L102)_

### `http_hex_to_int`

```she
fn http_hex_to_int(s: String) Int
```

_Defined at [`std/http.she:170`](../../std/http.she#L170)_

### `http_decode_chunked`

```she
fn http_decode_chunked(raw: String) String
```

_Defined at [`std/http.she:194`](../../std/http.she#L194)_

### `http_parse_request`

```she
fn http_parse_request(raw: String) HttpRequest
```

_Defined at [`std/http.she:213`](../../std/http.she#L213)_

### `http_format_response`

```she
fn http_format_response(res: HttpResponse) String
```

_Defined at [`std/http.she:263`](../../std/http.she#L263)_

### `http_parse_response`

```she
fn http_parse_response(raw: String) HttpResponse
```

_Defined at [`std/http.she:286`](../../std/http.she#L286)_

### `http_parse_url`

```she
fn http_parse_url(url: String) HttpUrl
```

_Defined at [`std/http.she:346`](../../std/http.she#L346)_

### `Http::request`

```she
fn Http::request(method: String, url: String, headers: Map[String, String], body: String) HttpResponse
```

_Defined at [`std/http.she:376`](../../std/http.she#L376)_

### `Http::get`

```she
fn Http::get(url: String) HttpResponse
```

_Defined at [`std/http.she:426`](../../std/http.she#L426)_

### `Http::post`

```she
fn Http::post(url: String, content_type: String, body: String) HttpResponse
```

_Defined at [`std/http.she:430`](../../std/http.she#L430)_

### `HttpServer::listen_addr`

```she
fn HttpServer::listen_addr(host: String, port: Int) HttpServer
```

_Defined at [`std/http.she:436`](../../std/http.she#L436)_

### `HttpServer::listen`

```she
fn HttpServer::listen(port: Int) HttpServer
```

_Defined at [`std/http.she:450`](../../std/http.she#L450)_

### `HttpServer::port`

```she
fn HttpServer::port(srv: HttpServer) Int
```

_Defined at [`std/http.she:454`](../../std/http.she#L454)_

### `HttpServer::close`

```she
fn HttpServer::close(srv: HttpServer)
```

_Defined at [`std/http.she:458`](../../std/http.she#L458)_

### `HttpServer::accept_and_handle`

```she
fn HttpServer::accept_and_handle(srv: HttpServer, handler: fn(HttpRequest) HttpResponse) Bool
```

_Defined at [`std/http.she:466`](../../std/http.she#L466)_

### `HttpServer::serve_n`

```she
fn HttpServer::serve_n(srv: HttpServer, count: Int, handler: fn(HttpRequest) HttpResponse)
```

_Defined at [`std/http.she:485`](../../std/http.she#L485)_

### `HttpServer::serve`

```she
fn HttpServer::serve(srv: HttpServer, handler: fn(HttpRequest) HttpResponse)
```

_Defined at [`std/http.she:512`](../../std/http.she#L512)_

### `HttpClient::new`

```she
fn HttpClient::new(base_url: String) HttpClient
```

_Defined at [`std/http.she:550`](../../std/http.she#L550)_

### `HttpClient::close`

```she
fn HttpClient::close(c: HttpClient)
```

_Defined at [`std/http.she:556`](../../std/http.she#L556)_

### `HttpClient::request`

```she
fn HttpClient::request(c: HttpClient, method: String, path: String, headers: Map[String, String], body: String) HttpResponse
```

_Defined at [`std/http.she:563`](../../std/http.she#L563)_

### `HttpClient::get`

```she
fn HttpClient::get(c: HttpClient, path: String) HttpResponse
```

_Defined at [`std/http.she:615`](../../std/http.she#L615)_

### `HttpClient::post`

```she
fn HttpClient::post(c: HttpClient, path: String, content_type: String, body: String) HttpResponse
```

_Defined at [`std/http.she:619`](../../std/http.she#L619)_
