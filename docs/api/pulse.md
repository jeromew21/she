# `std/pulse.she`

std/pulse.she - Flagship fiber-native Pulse web framework with routing, middleware, `Error` handling, and `@[...]` reflection binding

```she
import "std/pulse.she";
```

## Types

### `HttpError` (Interface)

Structural interface for errors that carry an HTTP status code.

```she
HttpError :: interface {
    fn message(self) String;
    fn status_code(self) Int;
}
```

_Defined at [`std/pulse.she:15`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L15)_

### `PulseError` (Struct)

HTTP-aware error embedding `ErrorBase` via `using`.

```she
PulseError :: struct {
    using base: ErrorBase,
    status: Int,
}
```

_Defined at [`std/pulse.she:21`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L21)_

### `RequestContext` (Struct)

Request context embedding `HttpRequest` via `using`, with path params and response helpers.

```she
RequestContext :: struct {
    using req: HttpRequest,
    params: Map[String, String],
    resp_headers: Map[String, String],
}
```

_Defined at [`std/pulse.she:64`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L64)_

### `PulseRoute` (Struct)

```she
PulseRoute :: struct {
    method: String,
    pattern: String,
    segments: [String],
    handler: fn(RequestContext) HttpResponse ! Error,
}
```

_Defined at [`std/pulse.she:207`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L207)_

### `Pulse` (Struct)

Namespace for creating `PulseApp` instances.

```she
Pulse :: struct {}
```

_Defined at [`std/pulse.she:215`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L215)_

### `PulseApp` (Struct)

Fiber-native Pulse web application with route matching, middleware, and error handling.

```she
PulseApp :: struct {
    routes: [PulseRoute],
    middlewares: [fn(RequestContext, fn(RequestContext) HttpResponse ! Error) HttpResponse ! Error],
}
```

_Defined at [`std/pulse.she:218`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L218)_

### `PulseErrBody_` (Struct)

```she
PulseErrBody_ :: struct {
    error: String,
    status: Int,
}
```

_Defined at [`std/pulse.she:378`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L378)_

## Functions

### `PulseError::status_code`

Returns the HTTP status code for `PulseError`.

```she
fn PulseError::status_code(err: PulseError) Int
```

_Defined at [`std/pulse.she:27`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L27)_

### `PulseError::new`

Creates a `PulseError` with a custom HTTP status code and message.

```she
fn PulseError::new(status: Int, msg: String) PulseError
```

_Defined at [`std/pulse.she:32`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L32)_

### `PulseError::bad_request`

Creates a 400 Bad Request `PulseError`.

```she
fn PulseError::bad_request(msg: String) PulseError
```

_Defined at [`std/pulse.she:39`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L39)_

### `PulseError::unauthorized`

Creates a 401 Unauthorized `PulseError`.

```she
fn PulseError::unauthorized(msg: String) PulseError
```

_Defined at [`std/pulse.she:44`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L44)_

### `PulseError::forbidden`

Creates a 403 Forbidden `PulseError`.

```she
fn PulseError::forbidden(msg: String) PulseError
```

_Defined at [`std/pulse.she:49`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L49)_

### `PulseError::not_found`

Creates a 404 Not Found `PulseError`.

```she
fn PulseError::not_found(msg: String) PulseError
```

_Defined at [`std/pulse.she:54`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L54)_

### `PulseError::internal`

Creates a 500 Internal Server Error `PulseError`.

```she
fn PulseError::internal(msg: String) PulseError
```

_Defined at [`std/pulse.she:59`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L59)_

### `RequestContext::param`

Returns path parameter `key`, or `""` if not present.

```she
fn RequestContext::param(req_context: RequestContext, key: String) String
```

_Defined at [`std/pulse.she:71`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L71)_

### `RequestContext::set_header`

Sets a response header on `req_context` and returns `req_context` for chaining.

```she
fn RequestContext::set_header(req_context: RequestContext, key: String, val: String) RequestContext
```

_Defined at [`std/pulse.she:76`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L76)_

### `RequestContext::text`

Builds a plain-text `HttpResponse`.

```she
fn RequestContext::text(req_context: RequestContext, status: Int, body: String) HttpResponse
```

_Defined at [`std/pulse.she:89`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L89)_

### `RequestContext::html`

Builds an HTML `HttpResponse`.

```she
fn RequestContext::html(req_context: RequestContext, status: Int, body: String) HttpResponse
```

_Defined at [`std/pulse.she:94`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L94)_

### `RequestContext::json`

Builds a raw JSON `HttpResponse`.

```she
fn RequestContext::json(req_context: RequestContext, status: Int, body: String) HttpResponse
```

_Defined at [`std/pulse.she:99`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L99)_

### `RequestContext::json_val[T]`

Serializes `val` to JSON via `Json::encode` and returns a JSON `HttpResponse`.

```she
fn RequestContext::json_val[T](req_context: RequestContext, status: Int, val: T) HttpResponse
```

_Defined at [`std/pulse.she:104`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L104)_

### `RequestContext::view`

Renders an HTML template string with `TemplateContext` and returns 200 HTML.

```she
fn RequestContext::view(req_context: RequestContext, tmpl_src: String, tmpl_data: TemplateContext) HttpResponse
```

_Defined at [`std/pulse.she:109`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L109)_

### `RequestContext::view_struct[T]`

Renders an HTML template string directly from any struct `obj` via reflection and returns 200 HTML.

```she
fn RequestContext::view_struct[T](req_context: RequestContext, tmpl_src: String, obj: T) HttpResponse
```

_Defined at [`std/pulse.she:114`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L114)_

### `RequestContext::redirect`

Returns a 302 redirect response to `location`.

```she
fn RequestContext::redirect(req_context: RequestContext, location: String) HttpResponse
```

_Defined at [`std/pulse.she:119`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L119)_

### `RequestContext::bind_json[T]`

Parses `req_context.body` into `out` via `Json::decode` and checks `@[required]` fields.

```she
fn RequestContext::bind_json[T](req_context: RequestContext, out: T) T ! Error
```

_Defined at [`std/pulse.she:126`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L126)_

### `RequestContext::bind[T]`

Binds `@[path]`, `@[query]`, `@[header]`, and JSON body fields into `out`, validating `@[required]`.

```she
fn RequestContext::bind[T](req_context: RequestContext, out: T) T ! Error
```

_Defined at [`std/pulse.she:152`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L152)_

### `PulseApp::new`

Creates a new `PulseApp`.

```she
fn PulseApp::new() PulseApp
```

_Defined at [`std/pulse.she:224`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L224)_

### `Pulse::new`

Creates a new `PulseApp` (alias for `PulseApp::new()`).

```she
fn Pulse::new() PulseApp
```

_Defined at [`std/pulse.she:233`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L233)_

### `PulseApp::use`

Registers a middleware function wrapping all matched routes.

```she
fn PulseApp::use(app: PulseApp, mw: fn(RequestContext, fn(RequestContext) HttpResponse ! Error) HttpResponse ! Error)
```

_Defined at [`std/pulse.she:238`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L238)_

### `PulseApp::route`

Registers a route for HTTP `method` and `pattern` (supports `:param` and `*rest`).

```she
fn PulseApp::route(app: PulseApp, method: String, pattern: String, handler: fn(RequestContext) HttpResponse ! Error)
```

_Defined at [`std/pulse.she:253`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L253)_

### `PulseApp::get`

Registers a `GET` route.

```she
import "std/pulse.she";

app := Pulse::new();
app.get("/users/:id", fn(req_context: RequestContext) HttpResponse ! Error {
    id := req_context.param("id");
    return req_context.text(200, "user " + id);
});
```

```she
fn PulseApp::get(app: PulseApp, pattern: String, handler: fn(RequestContext) HttpResponse ! Error)
```

_Defined at [`std/pulse.she:274`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L274)_

### `PulseApp::post`

Registers a `POST` route.

```she
fn PulseApp::post(app: PulseApp, pattern: String, handler: fn(RequestContext) HttpResponse ! Error)
```

_Defined at [`std/pulse.she:279`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L279)_

### `PulseApp::put`

Registers a `PUT` route.

```she
fn PulseApp::put(app: PulseApp, pattern: String, handler: fn(RequestContext) HttpResponse ! Error)
```

_Defined at [`std/pulse.she:284`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L284)_

### `PulseApp::delete`

Registers a `DELETE` route.

```she
fn PulseApp::delete(app: PulseApp, pattern: String, handler: fn(RequestContext) HttpResponse ! Error)
```

_Defined at [`std/pulse.she:289`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L289)_

### `PulseApp::handle_json[Req, Resp]`

Registers a typed route that binds `Req` from `@[path]`/`@[query]`/`@[header]`/JSON body and serializes `Resp` as JSON.

```she
fn PulseApp::handle_json[Req, Resp](app: PulseApp, method: String, pattern: String, make_req: fn() Req, handler: fn(RequestContext, Req) Resp ! Error)
```

_Defined at [`std/pulse.she:294`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L294)_

### `PulseApp::static_dir`

Mounts a static file directory under `prefix` (e.g. `"/static"` -> `"./public"`).

```she
fn PulseApp::static_dir(app: PulseApp, prefix: String, dir: String)
```

_Defined at [`std/pulse.she:314`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L314)_

### `PulseApp::dispatch`

Dispatches a single `HttpRequest` through middleware and routes, returning an `HttpResponse`.

```she
fn PulseApp::dispatch(app: PulseApp, req: HttpRequest) HttpResponse
```

_Defined at [`std/pulse.she:400`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L400)_

### `PulseApp::listen_addr`

Starts the HTTP server on `host:port` and serves requests using cooperative fibers.

```she
fn PulseApp::listen_addr(app: PulseApp, host: String, port: Int)
```

_Defined at [`std/pulse.she:434`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L434)_

### `PulseApp::listen`

Starts the HTTP server on `127.0.0.1:port`.

```she
fn PulseApp::listen(app: PulseApp, port: Int)
```

_Defined at [`std/pulse.she:443`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L443)_
