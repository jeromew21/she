# `std/vec.she`

std/vec.she - 2D, 3D, and 4D floating-point vectors with operator overloading

```she
import "std/vec.she";
```

## Types

### `Vec2` (CStruct)

2D vector with `x`, `y` components and arithmetic operator overloads.

```she
Vec2 :: cstruct {
    x: Double,
    y: Double,
}
```

_Defined at [`std/vec.she:5`](https://github.com/jeromew21/she/blob/main/std/vec.she#L5)_

### `Vec3` (CStruct)

3D vector with `x`, `y`, `z` components and arithmetic operator overloads.

```she
Vec3 :: cstruct {
    x: Double,
    y: Double,
    z: Double,
}
```

_Defined at [`std/vec.she:11`](https://github.com/jeromew21/she/blob/main/std/vec.she#L11)_

### `Vec4` (CStruct)

4D value vector (`cstruct`) with `x`, `y`, `z`, `w` components and operator overloads.

```she
Vec4 :: cstruct {
    x: Double,
    y: Double,
    z: Double,
    w: Double,
}
```

_Defined at [`std/vec.she:82`](https://github.com/jeromew21/she/blob/main/std/vec.she#L82)_

## Functions

### `Vec2::new`

Constructs a `Vec2`.

```she
import "std/vec.she";

a := Vec2::new(3.0, 4.0);
b := Vec2::new(1.0, 2.0);
sum := a + b;
unit := a.normalized();
```

```she
fn Vec2::new(x: Double, y: Double) Vec2
```

_Defined at [`std/vec.she:27`](https://github.com/jeromew21/she/blob/main/std/vec.she#L27)_

### `Vec2::op_add`

```she
fn Vec2::op_add(self: Vec2, o: Vec2) Vec2
```

_Defined at [`std/vec.she:32`](https://github.com/jeromew21/she/blob/main/std/vec.she#L32)_

### `Vec2::op_sub`

```she
fn Vec2::op_sub(self: Vec2, o: Vec2) Vec2
```

_Defined at [`std/vec.she:33`](https://github.com/jeromew21/she/blob/main/std/vec.she#L33)_

### `Vec2::op_mul`

```she
fn Vec2::op_mul(self: Vec2, s: Double) Vec2
```

_Defined at [`std/vec.she:34`](https://github.com/jeromew21/she/blob/main/std/vec.she#L34)_

### `Vec2::op_div`

```she
fn Vec2::op_div(self: Vec2, s: Double) Vec2
```

_Defined at [`std/vec.she:35`](https://github.com/jeromew21/she/blob/main/std/vec.she#L35)_

### `Vec2::op_neg`

```she
fn Vec2::op_neg(self: Vec2) Vec2
```

_Defined at [`std/vec.she:36`](https://github.com/jeromew21/she/blob/main/std/vec.she#L36)_

### `Vec2::op_eq`

```she
fn Vec2::op_eq(self: Vec2, o: Vec2) Bool
```

_Defined at [`std/vec.she:37`](https://github.com/jeromew21/she/blob/main/std/vec.she#L37)_

### `Vec2::dot`

```she
fn Vec2::dot(self: Vec2, o: Vec2) Double
```

_Defined at [`std/vec.she:38`](https://github.com/jeromew21/she/blob/main/std/vec.she#L38)_

### `Vec2::len_sq`

```she
fn Vec2::len_sq(self: Vec2) Double
```

_Defined at [`std/vec.she:39`](https://github.com/jeromew21/she/blob/main/std/vec.she#L39)_

### `Vec2::len`

```she
fn Vec2::len(self: Vec2) Double
```

_Defined at [`std/vec.she:40`](https://github.com/jeromew21/she/blob/main/std/vec.she#L40)_

### `Vec2::normalized`

```she
fn Vec2::normalized(self: Vec2) Vec2
```

_Defined at [`std/vec.she:41`](https://github.com/jeromew21/she/blob/main/std/vec.she#L41)_

### `Vec2::lerp`

```she
fn Vec2::lerp(self: Vec2, o: Vec2, t: Double) Vec2
```

_Defined at [`std/vec.she:46`](https://github.com/jeromew21/she/blob/main/std/vec.she#L46)_

### `Vec3::new`

Constructs a `Vec3`.

```she
fn Vec3::new(x: Double, y: Double, z: Double) Vec3
```

_Defined at [`std/vec.she:51`](https://github.com/jeromew21/she/blob/main/std/vec.she#L51)_

### `Vec3::op_add`

```she
fn Vec3::op_add(self: Vec3, o: Vec3) Vec3
```

_Defined at [`std/vec.she:56`](https://github.com/jeromew21/she/blob/main/std/vec.she#L56)_

### `Vec3::op_sub`

```she
fn Vec3::op_sub(self: Vec3, o: Vec3) Vec3
```

_Defined at [`std/vec.she:57`](https://github.com/jeromew21/she/blob/main/std/vec.she#L57)_

### `Vec3::op_mul`

```she
fn Vec3::op_mul(self: Vec3, s: Double) Vec3
```

_Defined at [`std/vec.she:58`](https://github.com/jeromew21/she/blob/main/std/vec.she#L58)_

### `Vec3::op_div`

```she
fn Vec3::op_div(self: Vec3, s: Double) Vec3
```

_Defined at [`std/vec.she:59`](https://github.com/jeromew21/she/blob/main/std/vec.she#L59)_

### `Vec3::op_neg`

```she
fn Vec3::op_neg(self: Vec3) Vec3
```

_Defined at [`std/vec.she:60`](https://github.com/jeromew21/she/blob/main/std/vec.she#L60)_

### `Vec3::op_eq`

```she
fn Vec3::op_eq(self: Vec3, o: Vec3) Bool
```

_Defined at [`std/vec.she:61`](https://github.com/jeromew21/she/blob/main/std/vec.she#L61)_

### `Vec3::dot`

```she
fn Vec3::dot(self: Vec3, o: Vec3) Double
```

_Defined at [`std/vec.she:62`](https://github.com/jeromew21/she/blob/main/std/vec.she#L62)_

### `Vec3::cross`

```she
fn Vec3::cross(self: Vec3, o: Vec3) Vec3
```

_Defined at [`std/vec.she:63`](https://github.com/jeromew21/she/blob/main/std/vec.she#L63)_

### `Vec3::len_sq`

```she
fn Vec3::len_sq(self: Vec3) Double
```

_Defined at [`std/vec.she:70`](https://github.com/jeromew21/she/blob/main/std/vec.she#L70)_

### `Vec3::len`

```she
fn Vec3::len(self: Vec3) Double
```

_Defined at [`std/vec.she:71`](https://github.com/jeromew21/she/blob/main/std/vec.she#L71)_

### `Vec3::normalized`

```she
fn Vec3::normalized(self: Vec3) Vec3
```

_Defined at [`std/vec.she:72`](https://github.com/jeromew21/she/blob/main/std/vec.she#L72)_

### `Vec3::lerp`

```she
fn Vec3::lerp(self: Vec3, o: Vec3, t: Double) Vec3
```

_Defined at [`std/vec.she:77`](https://github.com/jeromew21/she/blob/main/std/vec.she#L77)_

### `Vec4::new`

Constructs a `Vec4`.

```she
fn Vec4::new(x: Double, y: Double, z: Double, w: Double) Vec4
```

_Defined at [`std/vec.she:90`](https://github.com/jeromew21/she/blob/main/std/vec.she#L90)_

### `Vec4::op_add`

```she
fn Vec4::op_add(self: Vec4, o: Vec4) Vec4
```

_Defined at [`std/vec.she:95`](https://github.com/jeromew21/she/blob/main/std/vec.she#L95)_

### `Vec4::op_sub`

```she
fn Vec4::op_sub(self: Vec4, o: Vec4) Vec4
```

_Defined at [`std/vec.she:96`](https://github.com/jeromew21/she/blob/main/std/vec.she#L96)_

### `Vec4::op_mul`

```she
fn Vec4::op_mul(self: Vec4, s: Double) Vec4
```

_Defined at [`std/vec.she:97`](https://github.com/jeromew21/she/blob/main/std/vec.she#L97)_

### `Vec4::op_div`

```she
fn Vec4::op_div(self: Vec4, s: Double) Vec4
```

_Defined at [`std/vec.she:98`](https://github.com/jeromew21/she/blob/main/std/vec.she#L98)_

### `Vec4::op_neg`

```she
fn Vec4::op_neg(self: Vec4) Vec4
```

_Defined at [`std/vec.she:99`](https://github.com/jeromew21/she/blob/main/std/vec.she#L99)_

### `Vec4::op_eq`

```she
fn Vec4::op_eq(self: Vec4, o: Vec4) Bool
```

_Defined at [`std/vec.she:100`](https://github.com/jeromew21/she/blob/main/std/vec.she#L100)_

### `Vec4::op_neq`

```she
fn Vec4::op_neq(self: Vec4, o: Vec4) Bool
```

_Defined at [`std/vec.she:101`](https://github.com/jeromew21/she/blob/main/std/vec.she#L101)_

### `Vec4::dot`

```she
fn Vec4::dot(self: Vec4, o: Vec4) Double
```

_Defined at [`std/vec.she:102`](https://github.com/jeromew21/she/blob/main/std/vec.she#L102)_

### `Vec4::len_sq`

```she
fn Vec4::len_sq(self: Vec4) Double
```

_Defined at [`std/vec.she:103`](https://github.com/jeromew21/she/blob/main/std/vec.she#L103)_

### `Vec4::len`

```she
fn Vec4::len(self: Vec4) Double
```

_Defined at [`std/vec.she:104`](https://github.com/jeromew21/she/blob/main/std/vec.she#L104)_

### `Vec4::normalized`

```she
fn Vec4::normalized(self: Vec4) Vec4
```

_Defined at [`std/vec.she:105`](https://github.com/jeromew21/she/blob/main/std/vec.she#L105)_

### `Vec4::lerp`

```she
fn Vec4::lerp(self: Vec4, o: Vec4, t: Double) Vec4
```

_Defined at [`std/vec.she:110`](https://github.com/jeromew21/she/blob/main/std/vec.she#L110)_

### `Vec4::xyz`

```she
fn Vec4::xyz(self: Vec4) Vec3
```

_Defined at [`std/vec.she:113`](https://github.com/jeromew21/she/blob/main/std/vec.she#L113)_
