# `std/web.she`

std/web.she - Flagship fiber-native web framework with routing, middleware, `Error` handling, and `@[...]` reflection binding

```she
import "std/web.she";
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

_Defined at [`std/web.she:14`](../../std/web.she#L14)_

### `WebError` (Struct)

HTTP-aware error embedding `ErrorBase` via `using`.

```she
WebError :: struct {
    using base: ErrorBase,
    status: Int,
}
```

_Defined at [`std/web.she:20`](../../std/web.she#L20)_

### `Ctx` (Struct)

Request context embedding `HttpRequest` via `using`, with path params and response helpers.

```she
Ctx :: struct {
    using req: HttpRequest,
    params: Map[String, String],
    resp_headers: Map[String, String],
}
```

_Defined at [`std/web.she:63`](../../std/web.she#L63)_

### `WebRoute` (Struct)

```she
WebRoute :: struct {
    method: String,
    pattern: String,
    segments: [String],
    handler: fn(Ctx) HttpResponse ! Error,
}
```

_Defined at [`std/web.she:212`](../../std/web.she#L212)_

### `WebApp` (Struct)

Fiber-native web application with route matching, middleware, and error handling.

```she
WebApp :: struct {
    routes: [WebRoute],
    middlewares: [fn(Ctx, fn(Ctx) HttpResponse ! Error) HttpResponse ! Error],
}
```

_Defined at [`std/web.she:220`](../../std/web.she#L220)_

## Functions

### `WebError::status_code`

Returns the HTTP status code for `WebError`.

```she
fn WebError::status_code(e: WebError) Int
```

_Defined at [`std/web.she:26`](../../std/web.she#L26)_

### `WebError::new`

Creates a `WebError` with a custom HTTP status code and message.

```she
fn WebError::new(status: Int, msg: String) WebError
```

_Defined at [`std/web.she:31`](../../std/web.she#L31)_

### `WebError::bad_request`

Creates a 400 Bad Request `WebError`.

```she
fn WebError::bad_request(msg: String) WebError
```

_Defined at [`std/web.she:38`](../../std/web.she#L38)_

### `WebError::unauthorized`

Creates a 401 Unauthorized `WebError`.

```she
fn WebError::unauthorized(msg: String) WebError
```

_Defined at [`std/web.she:43`](../../std/web.she#L43)_

### `WebError::forbidden`

Creates a 403 Forbidden `WebError`.

```she
fn WebError::forbidden(msg: String) WebError
```

_Defined at [`std/web.she:48`](../../std/web.she#L48)_

### `WebError::not_found`

Creates a 404 Not Found `WebError`.

```she
fn WebError::not_found(msg: String) WebError
```

_Defined at [`std/web.she:53`](../../std/web.she#L53)_

### `WebError::internal`

Creates a 500 Internal Server Error `WebError`.

```she
fn WebError::internal(msg: String) WebError
```

_Defined at [`std/web.she:58`](../../std/web.she#L58)_

### `Ctx::param`

Returns path parameter `key`, or `""` if not present.

```she
fn Ctx::param(ctx: Ctx, key: String) String
```

_Defined at [`std/web.she:70`](../../std/web.she#L70)_

### `Ctx::query_or`

Returns query parameter `key`, or `fallback` if not present.

```she
fn Ctx::query_or(ctx: Ctx, key: String, fallback: String) String
```

_Defined at [`std/web.she:75`](../../std/web.she#L75)_

### `Ctx::set_header`

Sets a response header on `ctx` and returns `ctx` for chaining.

```she
fn Ctx::set_header(ctx: Ctx, key: String, val: String) Ctx
```

_Defined at [`std/web.she:80`](../../std/web.she#L80)_

### `ctx_apply_headers`

```she
fn ctx_apply_headers(ctx: Ctx, res: HttpResponse) HttpResponse
```

_Defined at [`std/web.she:85`](../../std/web.she#L85)_

### `Ctx::text`

Builds a plain-text `HttpResponse`.

```she
fn Ctx::text(ctx: Ctx, status: Int, body: String) HttpResponse
```

_Defined at [`std/web.she:93`](../../std/web.she#L93)_

### `Ctx::html`

Builds an HTML `HttpResponse`.

```she
fn Ctx::html(ctx: Ctx, status: Int, body: String) HttpResponse
```

_Defined at [`std/web.she:98`](../../std/web.she#L98)_

### `Ctx::json`

Builds a raw JSON `HttpResponse`.

```she
fn Ctx::json(ctx: Ctx, status: Int, body: String) HttpResponse
```

_Defined at [`std/web.she:103`](../../std/web.she#L103)_

### `Ctx::json_val[T]`

Serializes `val` to JSON via `Serde::to_json` and returns a JSON `HttpResponse`.

```she
fn Ctx::json_val[T](ctx: Ctx, status: Int, val: T) HttpResponse
```

_Defined at [`std/web.she:108`](../../std/web.she#L108)_

### `Ctx::view`

Renders an HTML template string with `TemplateCtx` and returns 200 HTML.

```she
fn Ctx::view(ctx: Ctx, tmpl_src: String, tctx: TemplateCtx) HttpResponse
```

_Defined at [`std/web.she:113`](../../std/web.she#L113)_

### `Ctx::redirect`

Returns a 302 redirect response to `location`.

```she
fn Ctx::redirect(ctx: Ctx, location: String) HttpResponse
```

_Defined at [`std/web.she:118`](../../std/web.she#L118)_

### `ctx_unwrap_str`

```she
fn ctx_unwrap_str(s: String, box: [String])
```

_Defined at [`std/web.she:124`](../../std/web.she#L124)_

### `Ctx::bind_json[T]`

Parses `ctx.body` into `out` via `Serde::from_json` and checks `@[required]` fields.

```she
fn Ctx::bind_json[T](ctx: Ctx, out: T) T ! Error
```

_Defined at [`std/web.she:129`](../../std/web.she#L129)_

### `Ctx::bind[T]`

Binds `@[path]`, `@[query]`, `@[header]`, and JSON body fields into `out`, validating `@[required]`.

```she
fn Ctx::bind[T](ctx: Ctx, out: T) T ! Error
```

_Defined at [`std/web.she:155`](../../std/web.she#L155)_

### `Web::new`

Creates a new `WebApp`.

```she
fn Web::new() WebApp
```

_Defined at [`std/web.she:226`](../../std/web.she#L226)_

### `WebApp::use`

Registers a middleware function wrapping all matched routes.

```she
fn WebApp::use(app: WebApp, mw: fn(Ctx, fn(Ctx) HttpResponse ! Error) HttpResponse ! Error)
```

_Defined at [`std/web.she:235`](../../std/web.she#L235)_

### `web_split_path`

```she
fn web_split_path(p: String) [String]
```

_Defined at [`std/web.she:239`](../../std/web.she#L239)_

### `WebApp::route`

Registers a route for HTTP `method` and `pattern` (supports `:param` and `*rest`).

```she
fn WebApp::route(app: WebApp, method: String, pattern: String, handler: fn(Ctx) HttpResponse ! Error)
```

_Defined at [`std/web.she:250`](../../std/web.she#L250)_

### `WebApp::get`

Registers a `GET` route.

```she
fn WebApp::get(app: WebApp, pattern: String, handler: fn(Ctx) HttpResponse ! Error)
```

_Defined at [`std/web.she:261`](../../std/web.she#L261)_

### `WebApp::post`

Registers a `POST` route.

```she
fn WebApp::post(app: WebApp, pattern: String, handler: fn(Ctx) HttpResponse ! Error)
```

_Defined at [`std/web.she:266`](../../std/web.she#L266)_

### `WebApp::put`

Registers a `PUT` route.

```she
fn WebApp::put(app: WebApp, pattern: String, handler: fn(Ctx) HttpResponse ! Error)
```

_Defined at [`std/web.she:271`](../../std/web.she#L271)_

### `WebApp::delete`

Registers a `DELETE` route.

```she
fn WebApp::delete(app: WebApp, pattern: String, handler: fn(Ctx) HttpResponse ! Error)
```

_Defined at [`std/web.she:276`](../../std/web.she#L276)_

### `WebApp::handle_json[Req, Resp]`

Registers a typed route that binds `Req` from `@[path]`/`@[query]`/`@[header]`/JSON body and serializes `Resp` as JSON.

```she
fn WebApp::handle_json[Req, Resp](app: WebApp, method: String, pattern: String, make_req: fn() Req, handler: fn(Ctx, Req) Resp ! Error)
```

_Defined at [`std/web.she:281`](../../std/web.she#L281)_

### `web_mime_type`

```she
fn web_mime_type(path: String) String
```

_Defined at [`std/web.she:289`](../../std/web.she#L289)_

### `WebApp::static_dir`

Mounts a static file directory under `prefix` (e.g. `"/static"` -> `"./public"`).

```she
fn WebApp::static_dir(app: WebApp, prefix: String, dir: String)
```

_Defined at [`std/web.she:301`](../../std/web.she#L301)_

### `web_match_route`

```she
fn web_match_route(r: WebRoute, method: String, req_segs: [String], params: Map[String, String]) Bool
```

_Defined at [`std/web.she:319`](../../std/web.she#L319)_

### `web_run_chain`

```she
fn web_run_chain(ctx: Ctx, mws: [fn(Ctx, fn(Ctx) HttpResponse ! Error) HttpResponse ! Error], idx: Int, final_handler: fn(Ctx) HttpResponse ! Error) HttpResponse ! Error
```

_Defined at [`std/web.she:353`](../../std/web.she#L353)_

### `web_error_response`

```she
fn web_error_response(err: Error) HttpResponse
```

_Defined at [`std/web.she:363`](../../std/web.she#L363)_

### `WebApp::dispatch`

Dispatches a single `HttpRequest` through middleware and routes, returning an `HttpResponse`.

```she
fn WebApp::dispatch(app: WebApp, req: HttpRequest) HttpResponse
```

_Defined at [`std/web.she:382`](../../std/web.she#L382)_

### `WebApp::listen_addr`

Starts the HTTP server on `host:port` and serves requests using cooperative fibers.

```she
fn WebApp::listen_addr(app: WebApp, host: String, port: Int)
```

_Defined at [`std/web.she:416`](../../std/web.she#L416)_

### `WebApp::listen`

Starts the HTTP server on `127.0.0.1:port`.

```she
fn WebApp::listen(app: WebApp, port: Int)
```

_Defined at [`std/web.she:425`](../../std/web.she#L425)_
