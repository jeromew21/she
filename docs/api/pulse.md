# `std/pulse.she`

std/pulse.she - Flagship fiber-native Pulse web framework with routing, middleware, `Error` handling, and `@[...]` reflection binding

Quick start:

```she
import "std/pulse.she";

fn hello(ctx: RequestContext) HttpResponse ! Error {
    return ctx.text(200, "Hello, Pulse!");
}

fn get_user(ctx: RequestContext) HttpResponse ! Error {
    id := ctx.param("id");
    return ctx.json(200, "{\"id\":\"" + id + "\"}");
}

fn main() {
    app := Pulse::new();
    app.get("/", hello);
    app.get("/users/:id", get_user);
    app.listen(8080);
}
```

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

_Defined at [`std/pulse.she:37`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L37)_

### `PulseError` (Struct)

HTTP-aware error embedding `ErrorBase` via `using`.

```she
PulseError :: struct {
    using base: ErrorBase,
    status: Int,
}
```

_Defined at [`std/pulse.she:43`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L43)_

### `RequestContext` (Struct)

Request context embedding `HttpRequest` via `using`, with path params and response helpers.

```she
RequestContext :: struct {
    using req: HttpRequest,
    params: Map[String, String],
    resp_headers: Map[String, String],
}
```

_Defined at [`std/pulse.she:86`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L86)_

### `PulseRoute` (Struct)

```she
PulseRoute :: struct {
    method: String,
    pattern: String,
    segments: [String],
    handler: fn(RequestContext) HttpResponse ! Error,
}
```

_Defined at [`std/pulse.she:244`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L244)_

### `Pulse` (Struct)

Namespace for creating `PulseApp` instances.

```she
Pulse :: struct {}
```

_Defined at [`std/pulse.she:252`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L252)_

### `PulseApp` (Struct)

Fiber-native Pulse web application with route matching, middleware, and error handling.

```she
PulseApp :: struct {
    routes: [PulseRoute],
    middlewares: [fn(RequestContext, fn(RequestContext) HttpResponse ! Error) HttpResponse ! Error],
}
```

_Defined at [`std/pulse.she:255`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L255)_

### `PulseErrBody_` (Struct)

```she
PulseErrBody_ :: struct {
    error: String,
    status: Int,
}
```

_Defined at [`std/pulse.she:423`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L423)_

## Functions

### `PulseError::status_code`

Returns the HTTP status code for `PulseError`.

```she
fn PulseError::status_code(err: PulseError) Int
```

_Defined at [`std/pulse.she:49`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L49)_

### `PulseError::new`

Creates a `PulseError` with a custom HTTP status code and message.

```she
fn PulseError::new(status: Int, msg: String) PulseError
```

_Defined at [`std/pulse.she:54`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L54)_

### `PulseError::bad_request`

Creates a 400 Bad Request `PulseError`.

```she
fn PulseError::bad_request(msg: String) PulseError
```

_Defined at [`std/pulse.she:61`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L61)_

### `PulseError::unauthorized`

Creates a 401 Unauthorized `PulseError`.

```she
fn PulseError::unauthorized(msg: String) PulseError
```

_Defined at [`std/pulse.she:66`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L66)_

### `PulseError::forbidden`

Creates a 403 Forbidden `PulseError`.

```she
fn PulseError::forbidden(msg: String) PulseError
```

_Defined at [`std/pulse.she:71`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L71)_

### `PulseError::not_found`

Creates a 404 Not Found `PulseError`.

```she
fn PulseError::not_found(msg: String) PulseError
```

_Defined at [`std/pulse.she:76`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L76)_

### `PulseError::internal`

Creates a 500 Internal Server Error `PulseError`.

```she
fn PulseError::internal(msg: String) PulseError
```

_Defined at [`std/pulse.she:81`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L81)_

### `RequestContext::param`

Returns path parameter `key`, or `""` if not present.

```she
fn RequestContext::param(req_context: RequestContext, key: String) String
```

_Defined at [`std/pulse.she:93`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L93)_

### `RequestContext::set_header`

Sets a response header on `req_context` and returns `req_context` for chaining.

```she
fn RequestContext::set_header(req_context: RequestContext, key: String, val: String) RequestContext
```

_Defined at [`std/pulse.she:98`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L98)_

### `RequestContext::text`

Builds a plain-text `HttpResponse`.

```she
fn RequestContext::text(req_context: RequestContext, status: Int, body: String) HttpResponse
```

_Defined at [`std/pulse.she:116`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L116)_

### `RequestContext::html`

Builds an HTML `HttpResponse`.

```she
fn RequestContext::html(req_context: RequestContext, status: Int, body: String) HttpResponse
```

_Defined at [`std/pulse.she:121`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L121)_

### `RequestContext::json`

Builds a raw JSON `HttpResponse`.

```she
fn RequestContext::json(req_context: RequestContext, status: Int, body: String) HttpResponse
```

_Defined at [`std/pulse.she:126`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L126)_

### `RequestContext::json_val[T]`

Serializes `val` to JSON via `Json::encode` and returns a JSON `HttpResponse`.

```she
fn RequestContext::json_val[T](req_context: RequestContext, status: Int, val: T) HttpResponse
```

_Defined at [`std/pulse.she:131`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L131)_

### `RequestContext::view`

Renders an HTML template string with `TemplateContext` and returns 200 HTML.

```she
fn RequestContext::view(req_context: RequestContext, tmpl_src: String, tmpl_data: TemplateContext) HttpResponse
```

_Defined at [`std/pulse.she:136`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L136)_

### `RequestContext::view_struct[T]`

Renders an HTML template string directly from any struct `obj` via reflection and returns 200 HTML.

```she
fn RequestContext::view_struct[T](req_context: RequestContext, tmpl_src: String, obj: T) HttpResponse
```

_Defined at [`std/pulse.she:141`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L141)_

### `RequestContext::redirect`

Returns a 302 redirect response to `location`.

```she
fn RequestContext::redirect(req_context: RequestContext, location: String) HttpResponse
```

_Defined at [`std/pulse.she:146`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L146)_

### `RequestContext::bind_json[T]`

Parses `req_context.body` into `out` via `Json::decode` and checks `@[required]` fields.

```she
fn RequestContext::bind_json[T](req_context: RequestContext, out: T) T ! Error
```

_Defined at [`std/pulse.she:153`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L153)_

### `RequestContext::bind[T]`

Binds `@[path]`, `@[query]`, `@[header]`, and JSON body fields into `out`, validating `@[required]`.

```she
fn RequestContext::bind[T](req_context: RequestContext, out: T) T ! Error
```

_Defined at [`std/pulse.she:180`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L180)_

### `PulseApp::new`

Creates a new `PulseApp`.

```she
fn PulseApp::new() PulseApp
```

_Defined at [`std/pulse.she:261`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L261)_

### `Pulse::new`

Creates a new `PulseApp` (alias for `PulseApp::new()`).

```she
fn Pulse::new() PulseApp
```

_Defined at [`std/pulse.she:270`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L270)_

### `PulseApp::use`

Registers a middleware function wrapping all matched routes.

```she
fn PulseApp::use(app: PulseApp, mw: fn(RequestContext, fn(RequestContext) HttpResponse ! Error) HttpResponse ! Error)
```

_Defined at [`std/pulse.she:275`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L275)_

### `PulseApp::route`

Registers a route for HTTP `method` and `pattern` (supports `:param` and `*rest`).

```she
fn PulseApp::route(app: PulseApp, method: String, pattern: String, handler: fn(RequestContext) HttpResponse ! Error)
```

_Defined at [`std/pulse.she:290`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L290)_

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

_Defined at [`std/pulse.she:311`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L311)_

### `PulseApp::post`

Registers a `POST` route.

```she
fn PulseApp::post(app: PulseApp, pattern: String, handler: fn(RequestContext) HttpResponse ! Error)
```

_Defined at [`std/pulse.she:316`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L316)_

### `PulseApp::put`

Registers a `PUT` route.

```she
fn PulseApp::put(app: PulseApp, pattern: String, handler: fn(RequestContext) HttpResponse ! Error)
```

_Defined at [`std/pulse.she:321`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L321)_

### `PulseApp::delete`

Registers a `DELETE` route.

```she
fn PulseApp::delete(app: PulseApp, pattern: String, handler: fn(RequestContext) HttpResponse ! Error)
```

_Defined at [`std/pulse.she:326`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L326)_

### `PulseApp::handle_json[Req, Resp]`

Registers a typed route that binds `Req` from `@[path]`/`@[query]`/`@[header]`/JSON body and serializes `Resp` as JSON.

```she
fn PulseApp::handle_json[Req, Resp](app: PulseApp, method: String, pattern: String, make_req: fn() Req, handler: fn(RequestContext, Req) Resp ! Error)
```

_Defined at [`std/pulse.she:331`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L331)_

### `PulseApp::static_dir`

Mounts a static file directory under `prefix` (e.g. `"/static"` -> `"./public"`).

```she
fn PulseApp::static_dir(app: PulseApp, prefix: String, dir: String)
```

_Defined at [`std/pulse.she:351`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L351)_

### `PulseApp::dispatch`

Dispatches a single `HttpRequest` through middleware and routes, returning an `HttpResponse`.

```she
fn PulseApp::dispatch(app: PulseApp, req: HttpRequest) HttpResponse
```

_Defined at [`std/pulse.she:449`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L449)_

### `PulseApp::listen_addr`

Starts the HTTP server on `host:port` and serves requests using cooperative fibers.

```she
fn PulseApp::listen_addr(app: PulseApp, host: String, port: Int)
```

_Defined at [`std/pulse.she:484`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L484)_

### `PulseApp::listen`

Starts the HTTP server on `127.0.0.1:port`.

```she
fn PulseApp::listen(app: PulseApp, port: Int)
```

_Defined at [`std/pulse.she:496`](https://github.com/jeromew21/she/blob/main/std/pulse.she#L496)_
