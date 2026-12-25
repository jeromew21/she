# `std/template.she`

std/template.she - HTML/text template engine with auto-escaping, conditionals, and loops

```she
import "std/template.she";
```

## Types

### `TemplateContext` (Struct)

Key-value template context backed by `Json` values.

```she
TemplateContext :: struct {
    data: Map[String, Json],
}
```

_Defined at [`std/template.she:10`](https://github.com/jeromew21/she/blob/main/std/template.she#L10)_

## Functions

### `TemplateContext::new`

Creates an empty `TemplateContext`.

```she
fn TemplateContext::new() TemplateContext
```

_Defined at [`std/template.she:15`](https://github.com/jeromew21/she/blob/main/std/template.she#L15)_

### `TemplateContext::set`

Sets a `String` variable on `c` and returns `c` for chaining.

```she
fn TemplateContext::set(c: TemplateContext, key: String, val: String) TemplateContext
```

_Defined at [`std/template.she:23`](https://github.com/jeromew21/she/blob/main/std/template.she#L23)_

### `TemplateContext::set_int`

Sets an `Int` variable on `c` and returns `c` for chaining.

```she
fn TemplateContext::set_int(c: TemplateContext, key: String, val: Int) TemplateContext
```

_Defined at [`std/template.she:29`](https://github.com/jeromew21/she/blob/main/std/template.she#L29)_

### `TemplateContext::set_double`

Sets a `Double` variable on `c` and returns `c` for chaining.

```she
fn TemplateContext::set_double(c: TemplateContext, key: String, val: Double) TemplateContext
```

_Defined at [`std/template.she:35`](https://github.com/jeromew21/she/blob/main/std/template.she#L35)_

### `TemplateContext::set_bool`

Sets a `Bool` variable on `c` and returns `c` for chaining.

```she
fn TemplateContext::set_bool(c: TemplateContext, key: String, val: Bool) TemplateContext
```

_Defined at [`std/template.she:41`](https://github.com/jeromew21/she/blob/main/std/template.she#L41)_

### `TemplateContext::set_list`

Sets a `[String]` list variable on `c` and returns `c` for chaining.

```she
fn TemplateContext::set_list(c: TemplateContext, key: String, items: [String]) TemplateContext
```

_Defined at [`std/template.she:47`](https://github.com/jeromew21/she/blob/main/std/template.she#L47)_

### `TemplateContext::set_json`

Sets an arbitrary `Json` value on `c` and returns `c` for chaining.

```she
fn TemplateContext::set_json(c: TemplateContext, key: String, val: Json) TemplateContext
```

_Defined at [`std/template.she:57`](https://github.com/jeromew21/she/blob/main/std/template.she#L57)_

### `TemplateContext::set_struct[T]`

Reflects all fields of struct `obj` (recursively) into `c` under `key` without requiring `@[json]`.

```she
fn TemplateContext::set_struct[T](c: TemplateContext, key: String, obj: T) TemplateContext
```

_Defined at [`std/template.she:69`](https://github.com/jeromew21/she/blob/main/std/template.she#L69)_

### `Template::escape_html`

Escapes `&`, `<`, `>`, `"`, and `'` for safe HTML interpolation.

```she
fn Template::escape_html(s: String) String
```

_Defined at [`std/template.she:75`](https://github.com/jeromew21/she/blob/main/std/template.she#L75)_

### `Template::render_json`

Renders `src` against a `Json` value, supporting dotted paths (`{{user.name}}`),
conditionals (`{{#if flag}}`), and loops over scalar or object arrays (`{{#each items}}`).

```she
fn Template::render_json(src: String, data: Json) String
```

_Defined at [`std/template.she:302`](https://github.com/jeromew21/she/blob/main/std/template.she#L302)_

### `Template::render`

Renders an HTML/text template with a `TemplateContext`.

```she
import "std/template.she";

ctx := TemplateContext::new()
    .set("title", "Items")
    .set_list("items", ["A", "B"]);
html := Template::render("<h1>{{title}}</h1>{{#each items}}<li>{{.}}</li>{{/each}}", ctx);
```

```she
fn Template::render(src: String, ctx: TemplateContext) String
```

_Defined at [`std/template.she:317`](https://github.com/jeromew21/she/blob/main/std/template.she#L317)_

### `Template::render_map`

Renders `src` from a `Map[String, String]`.

```she
fn Template::render_map(src: String, vars: Map[String, String]) String
```

_Defined at [`std/template.she:322`](https://github.com/jeromew21/she/blob/main/std/template.she#L322)_

### `Template::render_struct[T]`

Renders `src` directly from any struct `obj` using recursive reflection (all fields, no `@[json]` needed).
Supports nested structs, lists of structs, enums, and optionals.

```she
import "std/template.she";

User :: struct { name: String, role: String }
Page :: struct { title: String, users: [User] }

page: Page = { .title = "Team", .users = [{ .name = "Ada", .role = "admin" }] };
html := Template::render_struct("<h1>{{title}}</h1>{{#each users}}<li>{{name}} ({{role}})</li>{{/each}}", page);
```

```she
fn Template::render_struct[T](src: String, obj: T) String
```

_Defined at [`std/template.she:342`](https://github.com/jeromew21/she/blob/main/std/template.she#L342)_
