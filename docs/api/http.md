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
    error: String,
}
```

_Defined at [`std/http.she:339`](https://github.com/jeromew21/she/blob/main/std/http.she#L339)_

### `HttpClient` (Struct)

```she
HttpClient :: struct {
    host: String,
    port: Int,
    fd: Int,
}
```

_Defined at [`std/http.she:558`](https://github.com/jeromew21/she/blob/main/std/http.she#L558)_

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

### `http_read_message`

```she
fn http_read_message(fd: Int, read_until_eof_if_no_len: Bool) String
```

_Defined at [`std/http.she:102`](https://github.com/jeromew21/she/blob/main/std/http.she#L102)_

### `http_parse_request`

```she
fn http_parse_request(raw: String) HttpRequest
```

_Defined at [`std/http.she:213`](https://github.com/jeromew21/she/blob/main/std/http.she#L213)_

### `http_parse_url`

```she
fn http_parse_url(url: String) HttpUrl
```

_Defined at [`std/http.she:346`](https://github.com/jeromew21/she/blob/main/std/http.she#L346)_

### `Http::request`

```she
fn Http::request(method: String, url: String, headers: Map[String, String], body: String) HttpResponse
```

_Defined at [`std/http.she:376`](https://github.com/jeromew21/she/blob/main/std/http.she#L376)_

### `Http::get`

Sends an HTTP GET request to `url` and returns the `HttpResponse`.

```she
res := Http::get("http://127.0.0.1:8080/health");
if res.is_ok() { println(res.body); }
```

```she
fn Http::get(url: String) HttpResponse
```

_Defined at [`std/http.she:432`](https://github.com/jeromew21/she/blob/main/std/http.she#L432)_

### `Http::post`

```she
fn Http::post(url: String, content_type: String, body: String) HttpResponse
```

_Defined at [`std/http.she:436`](https://github.com/jeromew21/she/blob/main/std/http.she#L436)_

### `HttpServer::listen_addr`

```she
fn HttpServer::listen_addr(host: String, port: Int) HttpServer
```

_Defined at [`std/http.she:442`](https://github.com/jeromew21/she/blob/main/std/http.she#L442)_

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

_Defined at [`std/http.she:464`](https://github.com/jeromew21/she/blob/main/std/http.she#L464)_

### `HttpServer::port`

```she
fn HttpServer::port(srv: HttpServer) Int
```

_Defined at [`std/http.she:468`](https://github.com/jeromew21/she/blob/main/std/http.she#L468)_

### `HttpServer::close`

```she
fn HttpServer::close(srv: HttpServer)
```

_Defined at [`std/http.she:472`](https://github.com/jeromew21/she/blob/main/std/http.she#L472)_

### `HttpServer::accept_and_handle`

```she
fn HttpServer::accept_and_handle(srv: HttpServer, handler: fn(HttpRequest) HttpResponse) Bool
```

_Defined at [`std/http.she:480`](https://github.com/jeromew21/she/blob/main/std/http.she#L480)_

### `HttpServer::serve_n`

```she
fn HttpServer::serve_n(srv: HttpServer, count: Int, handler: fn(HttpRequest) HttpResponse)
```

_Defined at [`std/http.she:499`](https://github.com/jeromew21/she/blob/main/std/http.she#L499)_

### `HttpServer::serve`

```she
fn HttpServer::serve(srv: HttpServer, handler: fn(HttpRequest) HttpResponse)
```

_Defined at [`std/http.she:526`](https://github.com/jeromew21/she/blob/main/std/http.she#L526)_

### `HttpClient::new`

```she
fn HttpClient::new(base_url: String) HttpClient
```

_Defined at [`std/http.she:564`](https://github.com/jeromew21/she/blob/main/std/http.she#L564)_

### `HttpClient::close`

```she
fn HttpClient::close(c: HttpClient)
```

_Defined at [`std/http.she:570`](https://github.com/jeromew21/she/blob/main/std/http.she#L570)_

### `HttpClient::request`

```she
fn HttpClient::request(c: HttpClient, method: String, path: String, headers: Map[String, String], body: String) HttpResponse
```

_Defined at [`std/http.she:577`](https://github.com/jeromew21/she/blob/main/std/http.she#L577)_

### `HttpClient::get`

```she
fn HttpClient::get(c: HttpClient, path: String) HttpResponse
```

_Defined at [`std/http.she:629`](https://github.com/jeromew21/she/blob/main/std/http.she#L629)_

### `HttpClient::post`

```she
fn HttpClient::post(c: HttpClient, path: String, content_type: String, body: String) HttpResponse
```

_Defined at [`std/http.she:633`](https://github.com/jeromew21/she/blob/main/std/http.she#L633)_
