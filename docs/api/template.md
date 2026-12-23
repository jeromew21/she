# `std/template.she`

std/template.she - HTML/text template engine with auto-escaping, conditionals, and loops

```she
import "std/template.she";
```

## Types

### `TemplateCtx` (Struct)

```she
TemplateCtx :: struct {
    vars: Map[String, String],
    bools: Map[String, Bool],
    lists: Map[String, [String]],
}
```

_Defined at [`std/template.she:6`](../../std/template.she#L6)_

## Functions

### `TemplateCtx::new`

```she
fn TemplateCtx::new() TemplateCtx
```

_Defined at [`std/template.she:12`](../../std/template.she#L12)_

### `TemplateCtx::set`

```she
fn TemplateCtx::set(c: TemplateCtx, key: String, val: String) TemplateCtx
```

_Defined at [`std/template.she:21`](../../std/template.she#L21)_

### `TemplateCtx::set_int`

```she
fn TemplateCtx::set_int(c: TemplateCtx, key: String, val: Int) TemplateCtx
```

_Defined at [`std/template.she:26`](../../std/template.she#L26)_

### `TemplateCtx::set_bool`

```she
fn TemplateCtx::set_bool(c: TemplateCtx, key: String, val: Bool) TemplateCtx
```

_Defined at [`std/template.she:31`](../../std/template.she#L31)_

### `TemplateCtx::set_list`

```she
fn TemplateCtx::set_list(c: TemplateCtx, key: String, items: [String]) TemplateCtx
```

_Defined at [`std/template.she:36`](../../std/template.she#L36)_

### `Template::escape_html`

```she
fn Template::escape_html(s: String) String
```

_Defined at [`std/template.she:41`](../../std/template.she#L41)_

### `tmpl_is_truthy`

```she
fn tmpl_is_truthy(c: TemplateCtx, key: String) Bool
```

_Defined at [`std/template.she:64`](../../std/template.she#L64)_

### `tmpl_find_matching_end`

```she
fn tmpl_find_matching_end(src: String, start: Int, open_prefix: String, close_tag: String) Int
```

_Defined at [`std/template.she:80`](../../std/template.she#L80)_

### `tmpl_find_top_else`

```she
fn tmpl_find_top_else(src: String, start: Int, end_pos: Int) Int
```

_Defined at [`std/template.she:104`](../../std/template.she#L104)_

### `tmpl_render_with_dot`

```she
fn tmpl_render_with_dot(src: String, ctx: TemplateCtx, dot_val: String, has_dot: Bool) String
```

_Defined at [`std/template.she:130`](../../std/template.she#L130)_

### `Template::render`

```she
fn Template::render(src: String, ctx: TemplateCtx) String
```

_Defined at [`std/template.she:223`](../../std/template.she#L223)_

### `Template::render_map`

```she
fn Template::render_map(src: String, vars: Map[String, String]) String
```

_Defined at [`std/template.she:227`](../../std/template.she#L227)_
