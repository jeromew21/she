# `std/reflect.she`

std/reflect.she - Compile-time struct reflection metadata and `@[...]` attribute helpers

```she
import "std/reflect.she";
```

## Types

### `FieldMeta` (Struct)

```she
FieldMeta :: struct {
    name: String,
    type_name: String,
    attrs: String,
}
```

_Defined at [`std/reflect.she:5`](../../std/reflect.she#L5)_

### `TypeMeta` (Struct)

```she
TypeMeta :: struct {
    name: String,
    attrs: String,
    fields: [FieldMeta],
}
```

_Defined at [`std/reflect.she:11`](../../std/reflect.she#L11)_

### `UnionVariantMeta` (Struct)

```she
UnionVariantMeta :: struct {
    name: String,
    type_name: String,
}
```

_Defined at [`std/reflect.she:50`](../../std/reflect.she#L50)_

### `UnionMeta` (Struct)

```she
UnionMeta :: struct {
    name: String,
    variants: [UnionVariantMeta],
}
```

_Defined at [`std/reflect.she:55`](../../std/reflect.she#L55)_

## Functions

### `Reflect::type_name[T]`

```she
fn Reflect::type_name[T]() String
```

_Defined at [`std/reflect.she:17`](../../std/reflect.she#L17)_

### `Reflect::type_attrs[T]`

```she
fn Reflect::type_attrs[T]() String
```

_Defined at [`std/reflect.she:21`](../../std/reflect.she#L21)_

### `Reflect::enum_name[T]`

Returns the variant name of enum value `val` (e.g. `Role::Admin` -> `"Admin"`), or `""`.

```she
fn Reflect::enum_name[T](val: T) String
```

_Defined at [`std/reflect.she:26`](../../std/reflect.she#L26)_

### `Reflect::enum_count[T]`

Returns the number of variants in enum `T`.

```she
fn Reflect::enum_count[T]() Int
```

_Defined at [`std/reflect.she:31`](../../std/reflect.she#L31)_

### `Reflect::enum_variant_name[T]`

Returns the variant name at index `idx` in enum `T`.

```she
fn Reflect::enum_variant_name[T](idx: Int) String
```

_Defined at [`std/reflect.she:36`](../../std/reflect.she#L36)_

### `Reflect::enum_variants[T]`

Returns all variant names of enum `T` in declaration order.

```she
fn Reflect::enum_variants[T]() [String]
```

_Defined at [`std/reflect.she:41`](../../std/reflect.she#L41)_

### `Reflect::union_count[U]`

Returns the number of variants in tagged union `U`.

```she
fn Reflect::union_count[U]() Int
```

_Defined at [`std/reflect.she:61`](../../std/reflect.she#L61)_

### `Reflect::union_variant_name[U]`

Returns the variant name at index `idx` in tagged union `U`.

```she
fn Reflect::union_variant_name[U](idx: Int) String
```

_Defined at [`std/reflect.she:66`](../../std/reflect.she#L66)_

### `Reflect::union_variant_type[U]`

Returns the payload type name at index `idx` in tagged union `U` (or `""` for unit variants).

```she
fn Reflect::union_variant_type[U](idx: Int) String
```

_Defined at [`std/reflect.she:71`](../../std/reflect.she#L71)_

### `Reflect::union_variants[U]`

Returns all variant names of tagged union `U` in declaration order.

```she
fn Reflect::union_variants[U]() [String]
```

_Defined at [`std/reflect.she:76`](../../std/reflect.she#L76)_

### `Reflect::union_of[U]`

Returns full `UnionMeta` for tagged union `U`.

```she
fn Reflect::union_of[U]() UnionMeta
```

_Defined at [`std/reflect.she:86`](../../std/reflect.she#L86)_

### `Reflect::union_tag[U]`

Returns the 0-based active variant tag index of union value `u`.

```she
fn Reflect::union_tag[U](u: U) Int
```

_Defined at [`std/reflect.she:104`](../../std/reflect.she#L104)_

### `Reflect::union_name[U]`

Returns the active variant name of union value `u`.

```she
fn Reflect::union_name[U](u: U) String
```

_Defined at [`std/reflect.she:109`](../../std/reflect.she#L109)_

### `Reflect::field_count[T]`

```she
fn Reflect::field_count[T]() Int
```

_Defined at [`std/reflect.she:113`](../../std/reflect.she#L113)_

### `Reflect::field_name[T]`

```she
fn Reflect::field_name[T](idx: Int) String
```

_Defined at [`std/reflect.she:117`](../../std/reflect.she#L117)_

### `Reflect::field_type[T]`

```she
fn Reflect::field_type[T](idx: Int) String
```

_Defined at [`std/reflect.she:121`](../../std/reflect.she#L121)_

### `Reflect::field_tag[T]`

```she
fn Reflect::field_tag[T](idx: Int) String
```

_Defined at [`std/reflect.she:125`](../../std/reflect.she#L125)_

### `Reflect::get_int[T]`

```she
fn Reflect::get_int[T](obj: T, idx: Int) Int
```

_Defined at [`std/reflect.she:129`](../../std/reflect.she#L129)_

### `Reflect::get_double[T]`

```she
fn Reflect::get_double[T](obj: T, idx: Int) Double
```

_Defined at [`std/reflect.she:133`](../../std/reflect.she#L133)_

### `Reflect::get_bool[T]`

```she
fn Reflect::get_bool[T](obj: T, idx: Int) Bool
```

_Defined at [`std/reflect.she:137`](../../std/reflect.she#L137)_

### `Reflect::get_str[T]`

```she
fn Reflect::get_str[T](obj: T, idx: Int) String
```

_Defined at [`std/reflect.she:141`](../../std/reflect.she#L141)_

### `Reflect::get_int_list[T]`

```she
fn Reflect::get_int_list[T](obj: T, idx: Int) [Int]
```

_Defined at [`std/reflect.she:145`](../../std/reflect.she#L145)_

### `Reflect::get_str_list[T]`

```she
fn Reflect::get_str_list[T](obj: T, idx: Int) [String]
```

_Defined at [`std/reflect.she:149`](../../std/reflect.she#L149)_

### `Reflect::set_int[T]`

```she
fn Reflect::set_int[T](obj: T, idx: Int, val: Int)
```

_Defined at [`std/reflect.she:153`](../../std/reflect.she#L153)_

### `Reflect::set_double[T]`

```she
fn Reflect::set_double[T](obj: T, idx: Int, val: Double)
```

_Defined at [`std/reflect.she:157`](../../std/reflect.she#L157)_

### `Reflect::set_bool[T]`

```she
fn Reflect::set_bool[T](obj: T, idx: Int, val: Bool)
```

_Defined at [`std/reflect.she:161`](../../std/reflect.she#L161)_

### `Reflect::set_str[T]`

```she
fn Reflect::set_str[T](obj: T, idx: Int, val: String)
```

_Defined at [`std/reflect.she:165`](../../std/reflect.she#L165)_

### `Reflect::set_int_list[T]`

```she
fn Reflect::set_int_list[T](obj: T, idx: Int, val: [Int])
```

_Defined at [`std/reflect.she:169`](../../std/reflect.she#L169)_

### `Reflect::set_str_list[T]`

```she
fn Reflect::set_str_list[T](obj: T, idx: Int, val: [String])
```

_Defined at [`std/reflect.she:173`](../../std/reflect.she#L173)_

### `Reflect::of[T]`

```she
fn Reflect::of[T]() TypeMeta
```

_Defined at [`std/reflect.she:177`](../../std/reflect.she#L177)_

### `attr_lookup`

```she
fn attr_lookup(raw: String, key: String) String
```

_Defined at [`std/reflect.she:198`](../../std/reflect.she#L198)_

### `attr_has`

```she
fn attr_has(raw: String, key: String) Bool
```

_Defined at [`std/reflect.she:214`](../../std/reflect.she#L214)_

### `FieldMeta::attr`

Returns the value of attribute `key` from `@[key = val, ...]`, or `""` if absent.

```she
fn FieldMeta::attr(f: FieldMeta, key: String) String
```

_Defined at [`std/reflect.she:230`](../../std/reflect.she#L230)_

### `FieldMeta::has_attr`

Returns `true` if attribute `key` is present on the field.

```she
fn FieldMeta::has_attr(f: FieldMeta, key: String) Bool
```

_Defined at [`std/reflect.she:235`](../../std/reflect.she#L235)_

### `TypeMeta::attr`

Returns the value of attribute `key` on the struct, or `""` if absent.

```she
fn TypeMeta::attr(t: TypeMeta, key: String) String
```

_Defined at [`std/reflect.she:240`](../../std/reflect.she#L240)_

### `TypeMeta::has_attr`

Returns `true` if attribute `key` is present on the struct.

```she
fn TypeMeta::has_attr(t: TypeMeta, key: String) Bool
```

_Defined at [`std/reflect.she:245`](../../std/reflect.she#L245)_
