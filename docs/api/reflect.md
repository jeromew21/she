# `std/reflect.she`

std/reflect.she - Compile-time & runtime reflection metadata (`struct`, `cstruct`, `enum`, `union`, `tuple`, containers, primitives), `@[...]` attributes, and universal debug formatting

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

_Defined at [`std/reflect.she:86`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L86)_

### `UnionMeta` (Struct)

```she
UnionMeta :: struct {
    name: String,
    variants: [UnionVariantMeta],
}
```

_Defined at [`std/reflect.she:91`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L91)_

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

### `Reflect::type_kind[T]`

Returns the kind of type `T`: `"struct"`, `"cstruct"`, `"enum"`, `"union"`, `"tuple"`,
`"list"`, `"array"`, `"slice"`, `"ref"`, `"ptr"`, `"optional"`, `"distinct"`, `"interface"`, `"fn"`, or `"primitive"`.

```she
fn Reflect::type_kind[T]() String
```

_Defined at [`std/reflect.she:32`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L32)_

### `Reflect::elem_type[T]`

Returns the element or inner type name for container/wrapper types (`[T]`, `[T; N]`, `Slice[T]`, `Ref[T]`, `Ptr[T]`, `?T`, `distinct`), or `""`.

```she
fn Reflect::elem_type[T]() String
```

_Defined at [`std/reflect.she:37`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L37)_

### `Reflect::array_len[T]`

Returns the fixed length `N` for fixed-size array types `[T; N]`, or `0` for all other types.

```she
fn Reflect::array_len[T]() Int
```

_Defined at [`std/reflect.she:42`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L42)_

### `Reflect::debug_str[T]`

Formats any value `val` in compact `she` debug representation (e.g. `Point { .x = 3, .y = 4 }`).
Respects `@[secret]` (redacts to `<redacted>`) and `@[debug_skip]` (omits field).

```she
fn Reflect::debug_str[T](val: T) String
```

_Defined at [`std/reflect.she:48`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L48)_

### `Reflect::pretty_str[T]`

Formats any value `val` in indented multi-line `she` debug representation.

```she
fn Reflect::pretty_str[T](val: T) String
```

_Defined at [`std/reflect.she:53`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L53)_

### `Reflect::type_attrs[T]`

```she
fn Reflect::type_attrs[T]() String
```

_Defined at [`std/reflect.she:57`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L57)_

### `Reflect::enum_name[T]`

Returns the variant name of enum value `val` (e.g. `Role::Admin` -> `"Admin"`), or `""`.

```she
fn Reflect::enum_name[T](val: T) String
```

_Defined at [`std/reflect.she:62`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L62)_

### `Reflect::enum_count[T]`

Returns the number of variants in enum `T`.

```she
fn Reflect::enum_count[T]() Int
```

_Defined at [`std/reflect.she:67`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L67)_

### `Reflect::enum_variant_name[T]`

Returns the variant name at index `idx` in enum `T`.

```she
fn Reflect::enum_variant_name[T](idx: Int) String
```

_Defined at [`std/reflect.she:72`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L72)_

### `Reflect::enum_variants[T]`

Returns all variant names of enum `T` in declaration order.

```she
fn Reflect::enum_variants[T]() [String]
```

_Defined at [`std/reflect.she:77`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L77)_

### `Reflect::union_count[U]`

Returns the number of variants in tagged union `U`.

```she
fn Reflect::union_count[U]() Int
```

_Defined at [`std/reflect.she:97`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L97)_

### `Reflect::union_variant_name[U]`

Returns the variant name at index `idx` in tagged union `U`.

```she
fn Reflect::union_variant_name[U](idx: Int) String
```

_Defined at [`std/reflect.she:102`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L102)_

### `Reflect::union_variant_type[U]`

Returns the payload type name at index `idx` in tagged union `U` (or `""` for unit variants).

```she
fn Reflect::union_variant_type[U](idx: Int) String
```

_Defined at [`std/reflect.she:107`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L107)_

### `Reflect::union_variants[U]`

Returns all variant names of tagged union `U` in declaration order.

```she
fn Reflect::union_variants[U]() [String]
```

_Defined at [`std/reflect.she:112`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L112)_

### `Reflect::union_of[U]`

Returns full `UnionMeta` for tagged union `U`.

```she
fn Reflect::union_of[U]() UnionMeta
```

_Defined at [`std/reflect.she:122`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L122)_

### `Reflect::union_tag[U]`

Returns the 0-based active variant tag index of union value `u`.

```she
fn Reflect::union_tag[U](u: U) Int
```

_Defined at [`std/reflect.she:140`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L140)_

### `Reflect::union_name[U]`

Returns the active variant name of union value `u`.

```she
fn Reflect::union_name[U](u: U) String
```

_Defined at [`std/reflect.she:145`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L145)_

### `Reflect::field_count[T]`

```she
fn Reflect::field_count[T]() Int
```

_Defined at [`std/reflect.she:149`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L149)_

### `Reflect::field_name[T]`

```she
fn Reflect::field_name[T](idx: Int) String
```

_Defined at [`std/reflect.she:153`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L153)_

### `Reflect::field_names[T]`

Returns all field names of struct/cstruct `T` in declaration order.

```she
fn Reflect::field_names[T]() [String]
```

_Defined at [`std/reflect.she:158`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L158)_

### `Reflect::field_type[T]`

```she
fn Reflect::field_type[T](idx: Int) String
```

_Defined at [`std/reflect.she:169`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L169)_

### `Reflect::field_tag[T]`

```she
fn Reflect::field_tag[T](idx: Int) String
```

_Defined at [`std/reflect.she:173`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L173)_

### `Reflect::get_int[T]`

```she
fn Reflect::get_int[T](obj: T, idx: Int) Int
```

_Defined at [`std/reflect.she:177`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L177)_

### `Reflect::get_double[T]`

```she
fn Reflect::get_double[T](obj: T, idx: Int) Double
```

_Defined at [`std/reflect.she:181`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L181)_

### `Reflect::get_bool[T]`

```she
fn Reflect::get_bool[T](obj: T, idx: Int) Bool
```

_Defined at [`std/reflect.she:185`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L185)_

### `Reflect::get_str[T]`

```she
fn Reflect::get_str[T](obj: T, idx: Int) String
```

_Defined at [`std/reflect.she:189`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L189)_

### `Reflect::get_int_list[T]`

```she
fn Reflect::get_int_list[T](obj: T, idx: Int) [Int]
```

_Defined at [`std/reflect.she:193`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L193)_

### `Reflect::get_str_list[T]`

```she
fn Reflect::get_str_list[T](obj: T, idx: Int) [String]
```

_Defined at [`std/reflect.she:197`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L197)_

### `Reflect::set_int[T]`

```she
fn Reflect::set_int[T](obj: T, idx: Int, val: Int)
```

_Defined at [`std/reflect.she:201`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L201)_

### `Reflect::set_double[T]`

```she
fn Reflect::set_double[T](obj: T, idx: Int, val: Double)
```

_Defined at [`std/reflect.she:205`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L205)_

### `Reflect::set_bool[T]`

```she
fn Reflect::set_bool[T](obj: T, idx: Int, val: Bool)
```

_Defined at [`std/reflect.she:209`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L209)_

### `Reflect::set_str[T]`

```she
fn Reflect::set_str[T](obj: T, idx: Int, val: String)
```

_Defined at [`std/reflect.she:213`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L213)_

### `Reflect::set_int_list[T]`

```she
fn Reflect::set_int_list[T](obj: T, idx: Int, val: [Int])
```

_Defined at [`std/reflect.she:217`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L217)_

### `Reflect::set_str_list[T]`

```she
fn Reflect::set_str_list[T](obj: T, idx: Int, val: [String])
```

_Defined at [`std/reflect.she:221`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L221)_

### `Reflect::of[T]`

```she
fn Reflect::of[T]() TypeMeta
```

_Defined at [`std/reflect.she:225`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L225)_

### `FieldMeta::attr`

Returns the value of attribute `key` from `@[key = val, ...]`, or `""` if absent.

```she
fn FieldMeta::attr(f: FieldMeta, key: String) String
```

_Defined at [`std/reflect.she:278`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L278)_

### `FieldMeta::has_attr`

Returns `true` if attribute `key` is present on the field.

```she
fn FieldMeta::has_attr(f: FieldMeta, key: String) Bool
```

_Defined at [`std/reflect.she:283`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L283)_

### `TypeMeta::attr`

Returns the value of attribute `key` on the struct, or `""` if absent.

```she
fn TypeMeta::attr(t: TypeMeta, key: String) String
```

_Defined at [`std/reflect.she:288`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L288)_

### `TypeMeta::has_attr`

Returns `true` if attribute `key` is present on the struct.

```she
fn TypeMeta::has_attr(t: TypeMeta, key: String) Bool
```

_Defined at [`std/reflect.she:293`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L293)_

### `Reflect::json_quote_str`

```she
fn Reflect::json_quote_str(s: String) String
```

_Defined at [`std/reflect.she:298`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L298)_

### `Reflect::bin_write_i64`

```she
fn Reflect::bin_write_i64(bytes: [Int], v: Int)
```

_Defined at [`std/reflect.she:360`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L360)_

### `Reflect::bin_read_i64`

```she
fn Reflect::bin_read_i64(bytes: [Int], pos: Ptr[Int]) Int
```

_Defined at [`std/reflect.she:370`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L370)_

### `Reflect::bin_read_count`

```she
fn Reflect::bin_read_count(bytes: [Int], pos: Ptr[Int]) Int
```

_Defined at [`std/reflect.she:388`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L388)_

### `Reflect::bin_write_double`

```she
fn Reflect::bin_write_double(bytes: [Int], v: Double)
```

_Defined at [`std/reflect.she:398`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L398)_

### `Reflect::bin_read_double`

```she
fn Reflect::bin_read_double(bytes: [Int], pos: Ptr[Int]) Double
```

_Defined at [`std/reflect.she:403`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L403)_

### `Reflect::bin_write_bool`

```she
fn Reflect::bin_write_bool(bytes: [Int], v: Bool)
```

_Defined at [`std/reflect.she:407`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L407)_

### `Reflect::bin_read_bool`

```she
fn Reflect::bin_read_bool(bytes: [Int], pos: Ptr[Int]) Bool
```

_Defined at [`std/reflect.she:412`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L412)_

### `Reflect::bin_write_str`

```she
fn Reflect::bin_write_str(bytes: [Int], s: String)
```

_Defined at [`std/reflect.she:423`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L423)_

### `Reflect::bin_read_str`

```she
fn Reflect::bin_read_str(bytes: [Int], pos: Ptr[Int]) String
```

_Defined at [`std/reflect.she:435`](https://github.com/jeromew21/she/blob/main/std/reflect.she#L435)_
