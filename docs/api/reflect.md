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

_Defined at [`std/reflect.she:5`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L5)_

### `TypeMeta` (Struct)

```she
TypeMeta :: struct {
    name: String,
    attrs: String,
    fields: [FieldMeta],
}
```

_Defined at [`std/reflect.she:11`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L11)_

### `UnionVariantMeta` (Struct)

```she
UnionVariantMeta :: struct {
    name: String,
    type_name: String,
}
```

_Defined at [`std/reflect.she:59`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L59)_

### `UnionMeta` (Struct)

```she
UnionMeta :: struct {
    name: String,
    variants: [UnionVariantMeta],
}
```

_Defined at [`std/reflect.she:64`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L64)_

## Functions

### `Reflect::type_name[T]`

Returns the compile-time type name of `T`.

```she
import "std/reflect.she";

User :: struct { name: String, age: Int }
print(Reflect::type_name[User]()); // "User"
print(Reflect::field_count[User]()); // 2
```

```she
fn Reflect::type_name[T]() String
```

_Defined at [`std/reflect.she:26`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L26)_

### `Reflect::type_attrs[T]`

```she
fn Reflect::type_attrs[T]() String
```

_Defined at [`std/reflect.she:30`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L30)_

### `Reflect::enum_name[T]`

Returns the variant name of enum value `val` (e.g. `Role::Admin` -> `"Admin"`), or `""`.

```she
fn Reflect::enum_name[T](val: T) String
```

_Defined at [`std/reflect.she:35`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L35)_

### `Reflect::enum_count[T]`

Returns the number of variants in enum `T`.

```she
fn Reflect::enum_count[T]() Int
```

_Defined at [`std/reflect.she:40`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L40)_

### `Reflect::enum_variant_name[T]`

Returns the variant name at index `idx` in enum `T`.

```she
fn Reflect::enum_variant_name[T](idx: Int) String
```

_Defined at [`std/reflect.she:45`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L45)_

### `Reflect::enum_variants[T]`

Returns all variant names of enum `T` in declaration order.

```she
fn Reflect::enum_variants[T]() [String]
```

_Defined at [`std/reflect.she:50`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L50)_

### `Reflect::union_count[U]`

Returns the number of variants in tagged union `U`.

```she
fn Reflect::union_count[U]() Int
```

_Defined at [`std/reflect.she:70`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L70)_

### `Reflect::union_variant_name[U]`

Returns the variant name at index `idx` in tagged union `U`.

```she
fn Reflect::union_variant_name[U](idx: Int) String
```

_Defined at [`std/reflect.she:75`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L75)_

### `Reflect::union_variant_type[U]`

Returns the payload type name at index `idx` in tagged union `U` (or `""` for unit variants).

```she
fn Reflect::union_variant_type[U](idx: Int) String
```

_Defined at [`std/reflect.she:80`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L80)_

### `Reflect::union_variants[U]`

Returns all variant names of tagged union `U` in declaration order.

```she
fn Reflect::union_variants[U]() [String]
```

_Defined at [`std/reflect.she:85`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L85)_

### `Reflect::union_of[U]`

Returns full `UnionMeta` for tagged union `U`.

```she
fn Reflect::union_of[U]() UnionMeta
```

_Defined at [`std/reflect.she:95`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L95)_

### `Reflect::union_tag[U]`

Returns the 0-based active variant tag index of union value `u`.

```she
fn Reflect::union_tag[U](u: U) Int
```

_Defined at [`std/reflect.she:113`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L113)_

### `Reflect::union_name[U]`

Returns the active variant name of union value `u`.

```she
fn Reflect::union_name[U](u: U) String
```

_Defined at [`std/reflect.she:118`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L118)_

### `Reflect::field_count[T]`

```she
fn Reflect::field_count[T]() Int
```

_Defined at [`std/reflect.she:122`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L122)_

### `Reflect::field_name[T]`

```she
fn Reflect::field_name[T](idx: Int) String
```

_Defined at [`std/reflect.she:126`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L126)_

### `Reflect::field_type[T]`

```she
fn Reflect::field_type[T](idx: Int) String
```

_Defined at [`std/reflect.she:130`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L130)_

### `Reflect::field_tag[T]`

```she
fn Reflect::field_tag[T](idx: Int) String
```

_Defined at [`std/reflect.she:134`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L134)_

### `Reflect::get_int[T]`

```she
fn Reflect::get_int[T](obj: T, idx: Int) Int
```

_Defined at [`std/reflect.she:138`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L138)_

### `Reflect::get_double[T]`

```she
fn Reflect::get_double[T](obj: T, idx: Int) Double
```

_Defined at [`std/reflect.she:142`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L142)_

### `Reflect::get_bool[T]`

```she
fn Reflect::get_bool[T](obj: T, idx: Int) Bool
```

_Defined at [`std/reflect.she:146`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L146)_

### `Reflect::get_str[T]`

```she
fn Reflect::get_str[T](obj: T, idx: Int) String
```

_Defined at [`std/reflect.she:150`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L150)_

### `Reflect::get_int_list[T]`

```she
fn Reflect::get_int_list[T](obj: T, idx: Int) [Int]
```

_Defined at [`std/reflect.she:154`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L154)_

### `Reflect::get_str_list[T]`

```she
fn Reflect::get_str_list[T](obj: T, idx: Int) [String]
```

_Defined at [`std/reflect.she:158`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L158)_

### `Reflect::set_int[T]`

```she
fn Reflect::set_int[T](obj: T, idx: Int, val: Int)
```

_Defined at [`std/reflect.she:162`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L162)_

### `Reflect::set_double[T]`

```she
fn Reflect::set_double[T](obj: T, idx: Int, val: Double)
```

_Defined at [`std/reflect.she:166`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L166)_

### `Reflect::set_bool[T]`

```she
fn Reflect::set_bool[T](obj: T, idx: Int, val: Bool)
```

_Defined at [`std/reflect.she:170`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L170)_

### `Reflect::set_str[T]`

```she
fn Reflect::set_str[T](obj: T, idx: Int, val: String)
```

_Defined at [`std/reflect.she:174`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L174)_

### `Reflect::set_int_list[T]`

```she
fn Reflect::set_int_list[T](obj: T, idx: Int, val: [Int])
```

_Defined at [`std/reflect.she:178`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L178)_

### `Reflect::set_str_list[T]`

```she
fn Reflect::set_str_list[T](obj: T, idx: Int, val: [String])
```

_Defined at [`std/reflect.she:182`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L182)_

### `Reflect::of[T]`

```she
fn Reflect::of[T]() TypeMeta
```

_Defined at [`std/reflect.she:186`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L186)_

### `FieldMeta::attr`

Returns the value of attribute `key` from `@[key = val, ...]`, or `""` if absent.

```she
fn FieldMeta::attr(f: FieldMeta, key: String) String
```

_Defined at [`std/reflect.she:239`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L239)_

### `FieldMeta::has_attr`

Returns `true` if attribute `key` is present on the field.

```she
fn FieldMeta::has_attr(f: FieldMeta, key: String) Bool
```

_Defined at [`std/reflect.she:244`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L244)_

### `TypeMeta::attr`

Returns the value of attribute `key` on the struct, or `""` if absent.

```she
fn TypeMeta::attr(t: TypeMeta, key: String) String
```

_Defined at [`std/reflect.she:249`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L249)_

### `TypeMeta::has_attr`

Returns `true` if attribute `key` is present on the struct.

```she
fn TypeMeta::has_attr(t: TypeMeta, key: String) Bool
```

_Defined at [`std/reflect.she:254`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L254)_

### `Reflect::json_quote_str`

```she
fn Reflect::json_quote_str(s: String) String
```

_Defined at [`std/reflect.she:259`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L259)_

### `Reflect::bin_write_i64`

```she
fn Reflect::bin_write_i64(bytes: [Int], v: Int)
```

_Defined at [`std/reflect.she:321`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L321)_

### `Reflect::bin_read_i64`

```she
fn Reflect::bin_read_i64(bytes: [Int], pos: Ptr[Int]) Int
```

_Defined at [`std/reflect.she:331`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L331)_

### `Reflect::bin_read_count`

```she
fn Reflect::bin_read_count(bytes: [Int], pos: Ptr[Int]) Int
```

_Defined at [`std/reflect.she:349`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L349)_

### `Reflect::bin_write_double`

```she
fn Reflect::bin_write_double(bytes: [Int], v: Double)
```

_Defined at [`std/reflect.she:359`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L359)_

### `Reflect::bin_read_double`

```she
fn Reflect::bin_read_double(bytes: [Int], pos: Ptr[Int]) Double
```

_Defined at [`std/reflect.she:364`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L364)_

### `Reflect::bin_write_bool`

```she
fn Reflect::bin_write_bool(bytes: [Int], v: Bool)
```

_Defined at [`std/reflect.she:368`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L368)_

### `Reflect::bin_read_bool`

```she
fn Reflect::bin_read_bool(bytes: [Int], pos: Ptr[Int]) Bool
```

_Defined at [`std/reflect.she:373`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L373)_

### `Reflect::bin_write_str`

```she
fn Reflect::bin_write_str(bytes: [Int], s: String)
```

_Defined at [`std/reflect.she:384`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L384)_

### `Reflect::bin_read_str`

```she
fn Reflect::bin_read_str(bytes: [Int], pos: Ptr[Int]) String
```

_Defined at [`std/reflect.she:396`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L396)_
