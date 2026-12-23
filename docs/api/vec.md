# `std/vec.she`

std/vec.she - 2D and 3D floating-point vectors with operator overloading

```she
import "std/vec.she";
```

## Types

### `Vec2` (Struct)

2D vector with `x`, `y` components and arithmetic operator overloads.

```she
Vec2 :: struct {
    x: Double,
    y: Double,
}
```

_Defined at [`std/vec.she:5`](../../std/vec.she#L5)_

### `Vec3` (Struct)

3D vector with `x`, `y`, `z` components and arithmetic operator overloads.

```she
Vec3 :: struct {
    x: Double,
    y: Double,
    z: Double,
}
```

_Defined at [`std/vec.she:11`](../../std/vec.she#L11)_

## Functions

### `Vec2::new`

Constructs a `Vec2`.

```she
fn Vec2::new(x: Double, y: Double) Vec2
```

_Defined at [`std/vec.she:18`](../../std/vec.she#L18)_

### `Vec2::op_add`

```she
fn Vec2::op_add(self: Vec2, o: Vec2) Vec2
```

_Defined at [`std/vec.she:23`](../../std/vec.she#L23)_

### `Vec2::op_sub`

```she
fn Vec2::op_sub(self: Vec2, o: Vec2) Vec2
```

_Defined at [`std/vec.she:24`](../../std/vec.she#L24)_

### `Vec2::op_mul`

```she
fn Vec2::op_mul(self: Vec2, s: Double) Vec2
```

_Defined at [`std/vec.she:25`](../../std/vec.she#L25)_

### `Vec2::op_div`

```she
fn Vec2::op_div(self: Vec2, s: Double) Vec2
```

_Defined at [`std/vec.she:26`](../../std/vec.she#L26)_

### `Vec2::op_neg`

```she
fn Vec2::op_neg(self: Vec2) Vec2
```

_Defined at [`std/vec.she:27`](../../std/vec.she#L27)_

### `Vec2::op_eq`

```she
fn Vec2::op_eq(self: Vec2, o: Vec2) Bool
```

_Defined at [`std/vec.she:28`](../../std/vec.she#L28)_

### `Vec2::dot`

```she
fn Vec2::dot(self: Vec2, o: Vec2) Double
```

_Defined at [`std/vec.she:29`](../../std/vec.she#L29)_

### `Vec2::len_sq`

```she
fn Vec2::len_sq(self: Vec2) Double
```

_Defined at [`std/vec.she:30`](../../std/vec.she#L30)_

### `Vec2::len`

```she
fn Vec2::len(self: Vec2) Double
```

_Defined at [`std/vec.she:31`](../../std/vec.she#L31)_

### `Vec2::normalized`

```she
fn Vec2::normalized(self: Vec2) Vec2
```

_Defined at [`std/vec.she:32`](../../std/vec.she#L32)_

### `Vec2::lerp`

```she
fn Vec2::lerp(self: Vec2, o: Vec2, t: Double) Vec2
```

_Defined at [`std/vec.she:37`](../../std/vec.she#L37)_

### `Vec3::new`

Constructs a `Vec3`.

```she
fn Vec3::new(x: Double, y: Double, z: Double) Vec3
```

_Defined at [`std/vec.she:42`](../../std/vec.she#L42)_

### `Vec3::op_add`

```she
fn Vec3::op_add(self: Vec3, o: Vec3) Vec3
```

_Defined at [`std/vec.she:47`](../../std/vec.she#L47)_

### `Vec3::op_sub`

```she
fn Vec3::op_sub(self: Vec3, o: Vec3) Vec3
```

_Defined at [`std/vec.she:48`](../../std/vec.she#L48)_

### `Vec3::op_mul`

```she
fn Vec3::op_mul(self: Vec3, s: Double) Vec3
```

_Defined at [`std/vec.she:49`](../../std/vec.she#L49)_

### `Vec3::op_div`

```she
fn Vec3::op_div(self: Vec3, s: Double) Vec3
```

_Defined at [`std/vec.she:50`](../../std/vec.she#L50)_

### `Vec3::op_neg`

```she
fn Vec3::op_neg(self: Vec3) Vec3
```

_Defined at [`std/vec.she:51`](../../std/vec.she#L51)_

### `Vec3::op_eq`

```she
fn Vec3::op_eq(self: Vec3, o: Vec3) Bool
```

_Defined at [`std/vec.she:52`](../../std/vec.she#L52)_

### `Vec3::dot`

```she
fn Vec3::dot(self: Vec3, o: Vec3) Double
```

_Defined at [`std/vec.she:53`](../../std/vec.she#L53)_

### `Vec3::cross`

```she
fn Vec3::cross(self: Vec3, o: Vec3) Vec3
```

_Defined at [`std/vec.she:54`](../../std/vec.she#L54)_

### `Vec3::len_sq`

```she
fn Vec3::len_sq(self: Vec3) Double
```

_Defined at [`std/vec.she:61`](../../std/vec.she#L61)_

### `Vec3::len`

```she
fn Vec3::len(self: Vec3) Double
```

_Defined at [`std/vec.she:62`](../../std/vec.she#L62)_

### `Vec3::normalized`

```she
fn Vec3::normalized(self: Vec3) Vec3
```

_Defined at [`std/vec.she:63`](../../std/vec.she#L63)_

### `Vec3::lerp`

```she
fn Vec3::lerp(self: Vec3, o: Vec3, t: Double) Vec3
```

_Defined at [`std/vec.she:68`](../../std/vec.she#L68)_
