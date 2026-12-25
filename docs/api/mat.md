# `std/mat.she`

std/mat.she - Row-major 2x2, 3x3, and 4x4 value matrices (`cstruct`) for 2D/3D transforms and linear algebra

```she
import "std/mat.she";
```

## Types

### `Mat2` (CStruct)

Row-major 2x2 `Double` matrix (`cstruct` value type). Element `(r, c)` is at `m[r * 2 + c]`.

```she
Mat2 :: cstruct {
    m: [Double; 4],
}
```

_Defined at [`std/mat.she:6`](https://github.com/jeromew21/she/blob/main/std/mat.she#L6)_

### `Mat3` (CStruct)

Row-major 3x3 `Double` matrix (`cstruct` value type). Element `(r, c)` is at `m[r * 3 + c]`.

```she
Mat3 :: cstruct {
    m: [Double; 9],
}
```

_Defined at [`std/mat.she:11`](https://github.com/jeromew21/she/blob/main/std/mat.she#L11)_

### `Mat4` (CStruct)

Row-major 4x4 `Double` matrix (`cstruct` value type). Element `(r, c)` is at `m[r * 4 + c]`.

```she
Mat4 :: cstruct {
    m: [Double; 16],
}
```

_Defined at [`std/mat.she:16`](https://github.com/jeromew21/she/blob/main/std/mat.she#L16)_

## Functions

### `Mat2::zero`

Returns the 2x2 zero matrix.

```she
fn Mat2::zero() Mat2
```

_Defined at [`std/mat.she:23`](https://github.com/jeromew21/she/blob/main/std/mat.she#L23)_

### `Mat2::identity`

Returns the 2x2 identity matrix.

```she
fn Mat2::identity() Mat2
```

_Defined at [`std/mat.she:29`](https://github.com/jeromew21/she/blob/main/std/mat.she#L29)_

### `Mat2::new`

Constructs a 2x2 matrix from row-major elements.

```she
fn Mat2::new(m00: Double, m01: Double, m10: Double, m11: Double) Mat2
```

_Defined at [`std/mat.she:35`](https://github.com/jeromew21/she/blob/main/std/mat.she#L35)_

### `Mat2::rotate`

Constructs a 2D counter-clockwise rotation matrix for `rad` radians.

```she
fn Mat2::rotate(rad: Double) Mat2
```

_Defined at [`std/mat.she:41`](https://github.com/jeromew21/she/blob/main/std/mat.she#L41)_

### `Mat2::scale`

Constructs a 2D scaling matrix.

```she
fn Mat2::scale(sx: Double, sy: Double) Mat2
```

_Defined at [`std/mat.she:48`](https://github.com/jeromew21/she/blob/main/std/mat.she#L48)_

### `Mat2::at`

```she
fn Mat2::at(self: Mat2, r: Int, c: Int) Double
```

_Defined at [`std/mat.she:52`](https://github.com/jeromew21/she/blob/main/std/mat.she#L52)_

### `Mat2::op_add`

```she
fn Mat2::op_add(a: Mat2, b: Mat2) Mat2
```

_Defined at [`std/mat.she:56`](https://github.com/jeromew21/she/blob/main/std/mat.she#L56)_

### `Mat2::op_sub`

```she
fn Mat2::op_sub(a: Mat2, b: Mat2) Mat2
```

_Defined at [`std/mat.she:60`](https://github.com/jeromew21/she/blob/main/std/mat.she#L60)_

### `Mat2::op_neg`

```she
fn Mat2::op_neg(a: Mat2) Mat2
```

_Defined at [`std/mat.she:64`](https://github.com/jeromew21/she/blob/main/std/mat.she#L64)_

### `Mat2::op_mul`

```she
fn Mat2::op_mul(a: Mat2, b: Mat2) Mat2
```

_Defined at [`std/mat.she:68`](https://github.com/jeromew21/she/blob/main/std/mat.she#L68)_

### `Mat2::op_eq`

```she
fn Mat2::op_eq(a: Mat2, b: Mat2) Bool
```

_Defined at [`std/mat.she:77`](https://github.com/jeromew21/she/blob/main/std/mat.she#L77)_

### `Mat2::op_neq`

```she
fn Mat2::op_neq(a: Mat2, b: Mat2) Bool
```

_Defined at [`std/mat.she:81`](https://github.com/jeromew21/she/blob/main/std/mat.she#L81)_

### `Mat2::mul_vec2`

Multiplies `self` by column vector `v`.

```she
fn Mat2::mul_vec2(self: Mat2, v: Vec2) Vec2
```

_Defined at [`std/mat.she:86`](https://github.com/jeromew21/she/blob/main/std/mat.she#L86)_

### `Mat2::transpose`

Returns the transpose of `self`.

```she
fn Mat2::transpose(self: Mat2) Mat2
```

_Defined at [`std/mat.she:94`](https://github.com/jeromew21/she/blob/main/std/mat.she#L94)_

### `Mat2::det`

Returns the determinant of `self`.

```she
fn Mat2::det(self: Mat2) Double
```

_Defined at [`std/mat.she:99`](https://github.com/jeromew21/she/blob/main/std/mat.she#L99)_

### `Mat2::inverse`

Returns the inverse of `self`, or `null` if singular.

```she
fn Mat2::inverse(self: Mat2) ?Mat2
```

_Defined at [`std/mat.she:104`](https://github.com/jeromew21/she/blob/main/std/mat.she#L104)_

### `Mat3::zero`

Returns the 3x3 zero matrix.

```she
fn Mat3::zero() Mat3
```

_Defined at [`std/mat.she:116`](https://github.com/jeromew21/she/blob/main/std/mat.she#L116)_

### `Mat3::identity`

Returns the 3x3 identity matrix.

```she
fn Mat3::identity() Mat3
```

_Defined at [`std/mat.she:122`](https://github.com/jeromew21/she/blob/main/std/mat.she#L122)_

### `Mat3::from_rows`

Constructs a 3x3 matrix from three row vectors.

```she
fn Mat3::from_rows(r0: Vec3, r1: Vec3, r2: Vec3) Mat3
```

_Defined at [`std/mat.she:132`](https://github.com/jeromew21/she/blob/main/std/mat.she#L132)_

### `Mat3::translate_2d`

Constructs a 2D homogeneous translation matrix.

```she
fn Mat3::translate_2d(tx: Double, ty: Double) Mat3
```

_Defined at [`std/mat.she:142`](https://github.com/jeromew21/she/blob/main/std/mat.she#L142)_

### `Mat3::scale_2d`

Constructs a 2D homogeneous scaling matrix.

```she
fn Mat3::scale_2d(sx: Double, sy: Double) Mat3
```

_Defined at [`std/mat.she:152`](https://github.com/jeromew21/she/blob/main/std/mat.she#L152)_

### `Mat3::rotate_2d`

Constructs a 2D homogeneous rotation matrix for `rad` radians.

```she
fn Mat3::rotate_2d(rad: Double) Mat3
```

_Defined at [`std/mat.she:162`](https://github.com/jeromew21/she/blob/main/std/mat.she#L162)_

### `Mat3::rotate_x`

Constructs a 3D rotation matrix about the X axis.

```she
fn Mat3::rotate_x(rad: Double) Mat3
```

_Defined at [`std/mat.she:174`](https://github.com/jeromew21/she/blob/main/std/mat.she#L174)_

### `Mat3::rotate_y`

Constructs a 3D rotation matrix about the Y axis.

```she
fn Mat3::rotate_y(rad: Double) Mat3
```

_Defined at [`std/mat.she:186`](https://github.com/jeromew21/she/blob/main/std/mat.she#L186)_

### `Mat3::rotate_z`

Constructs a 3D rotation matrix about the Z axis.

```she
fn Mat3::rotate_z(rad: Double) Mat3
```

_Defined at [`std/mat.she:198`](https://github.com/jeromew21/she/blob/main/std/mat.she#L198)_

### `Mat3::at`

```she
fn Mat3::at(self: Mat3, r: Int, c: Int) Double
```

_Defined at [`std/mat.she:202`](https://github.com/jeromew21/she/blob/main/std/mat.she#L202)_

### `Mat3::op_add`

```she
fn Mat3::op_add(a: Mat3, b: Mat3) Mat3
```

_Defined at [`std/mat.she:206`](https://github.com/jeromew21/she/blob/main/std/mat.she#L206)_

### `Mat3::op_sub`

```she
fn Mat3::op_sub(a: Mat3, b: Mat3) Mat3
```

_Defined at [`std/mat.she:213`](https://github.com/jeromew21/she/blob/main/std/mat.she#L213)_

### `Mat3::op_neg`

```she
fn Mat3::op_neg(a: Mat3) Mat3
```

_Defined at [`std/mat.she:220`](https://github.com/jeromew21/she/blob/main/std/mat.she#L220)_

### `Mat3::op_mul`

```she
fn Mat3::op_mul(a: Mat3, b: Mat3) Mat3
```

_Defined at [`std/mat.she:227`](https://github.com/jeromew21/she/blob/main/std/mat.she#L227)_

### `Mat3::op_eq`

```she
fn Mat3::op_eq(a: Mat3, b: Mat3) Bool
```

_Defined at [`std/mat.she:241`](https://github.com/jeromew21/she/blob/main/std/mat.she#L241)_

### `Mat3::op_neq`

```she
fn Mat3::op_neq(a: Mat3, b: Mat3) Bool
```

_Defined at [`std/mat.she:245`](https://github.com/jeromew21/she/blob/main/std/mat.she#L245)_

### `Mat3::mul_vec3`

Multiplies `self` by column vector `v`.

```she
fn Mat3::mul_vec3(self: Mat3, v: Vec3) Vec3
```

_Defined at [`std/mat.she:250`](https://github.com/jeromew21/she/blob/main/std/mat.she#L250)_

### `Mat3::transform_point_2d`

Transforms a 2D point `(v.x, v.y, 1.0)` using homogeneous coordinates.

```she
fn Mat3::transform_point_2d(self: Mat3, v: Vec2) Vec2
```

_Defined at [`std/mat.she:259`](https://github.com/jeromew21/she/blob/main/std/mat.she#L259)_

### `Mat3::transpose`

Returns the transpose of `self`.

```she
fn Mat3::transpose(self: Mat3) Mat3
```

_Defined at [`std/mat.she:267`](https://github.com/jeromew21/she/blob/main/std/mat.she#L267)_

### `Mat3::det`

Returns the determinant of `self`.

```she
fn Mat3::det(self: Mat3) Double
```

_Defined at [`std/mat.she:279`](https://github.com/jeromew21/she/blob/main/std/mat.she#L279)_

### `Mat3::inverse`

Returns the inverse of `self`, or `null` if singular.

```she
fn Mat3::inverse(self: Mat3) ?Mat3
```

_Defined at [`std/mat.she:287`](https://github.com/jeromew21/she/blob/main/std/mat.she#L287)_

### `Mat4::zero`

Returns the 4x4 zero matrix.

```she
fn Mat4::zero() Mat4
```

_Defined at [`std/mat.she:311`](https://github.com/jeromew21/she/blob/main/std/mat.she#L311)_

### `Mat4::identity`

Returns the 4x4 identity matrix.

```she
import "std/mat.she";

model := Mat4::translate(1.0, 2.0, 3.0) * Mat4::scale(2.0, 2.0, 2.0);
p := model.transform_point(Vec3::new(1.0, 0.0, 0.0));
```

```she
fn Mat4::identity() Mat4
```

_Defined at [`std/mat.she:324`](https://github.com/jeromew21/she/blob/main/std/mat.she#L324)_

### `Mat4::translate`

Constructs a 3D translation matrix.

```she
fn Mat4::translate(tx: Double, ty: Double, tz: Double) Mat4
```

_Defined at [`std/mat.she:335`](https://github.com/jeromew21/she/blob/main/std/mat.she#L335)_

### `Mat4::scale`

Constructs a 3D scaling matrix.

```she
fn Mat4::scale(sx: Double, sy: Double, sz: Double) Mat4
```

_Defined at [`std/mat.she:346`](https://github.com/jeromew21/she/blob/main/std/mat.she#L346)_

### `Mat4::rotate_x`

Constructs a 3D rotation matrix about the X axis (`rad` radians).

```she
fn Mat4::rotate_x(rad: Double) Mat4
```

_Defined at [`std/mat.she:357`](https://github.com/jeromew21/she/blob/main/std/mat.she#L357)_

### `Mat4::rotate_y`

Constructs a 3D rotation matrix about the Y axis (`rad` radians).

```she
fn Mat4::rotate_y(rad: Double) Mat4
```

_Defined at [`std/mat.she:370`](https://github.com/jeromew21/she/blob/main/std/mat.she#L370)_

### `Mat4::rotate_z`

Constructs a 3D rotation matrix about the Z axis (`rad` radians).

```she
fn Mat4::rotate_z(rad: Double) Mat4
```

_Defined at [`std/mat.she:383`](https://github.com/jeromew21/she/blob/main/std/mat.she#L383)_

### `Mat4::perspective`

Constructs a right-handed perspective projection matrix (NDC z in `[-1, 1]`).

```she
fn Mat4::perspective(fov_y_rad: Double, aspect: Double, near: Double, far: Double) Mat4
```

_Defined at [`std/mat.she:396`](https://github.com/jeromew21/she/blob/main/std/mat.she#L396)_

### `Mat4::ortho`

Constructs a right-handed orthographic projection matrix (NDC z in `[-1, 1]`).

```she
fn Mat4::ortho(left: Double, right: Double, bottom: Double, top: Double, near: Double, far: Double) Mat4
```

_Defined at [`std/mat.she:409`](https://github.com/jeromew21/she/blob/main/std/mat.she#L409)_

### `Mat4::look_at`

Constructs a right-handed view matrix looking from `eye` toward `target`.

```she
fn Mat4::look_at(eye: Vec3, target: Vec3, up: Vec3) Mat4
```

_Defined at [`std/mat.she:423`](https://github.com/jeromew21/she/blob/main/std/mat.she#L423)_

### `Mat4::at`

```she
fn Mat4::at(self: Mat4, r: Int, c: Int) Double
```

_Defined at [`std/mat.she:436`](https://github.com/jeromew21/she/blob/main/std/mat.she#L436)_

### `Mat4::op_add`

```she
fn Mat4::op_add(a: Mat4, b: Mat4) Mat4
```

_Defined at [`std/mat.she:440`](https://github.com/jeromew21/she/blob/main/std/mat.she#L440)_

### `Mat4::op_sub`

```she
fn Mat4::op_sub(a: Mat4, b: Mat4) Mat4
```

_Defined at [`std/mat.she:447`](https://github.com/jeromew21/she/blob/main/std/mat.she#L447)_

### `Mat4::op_neg`

```she
fn Mat4::op_neg(a: Mat4) Mat4
```

_Defined at [`std/mat.she:454`](https://github.com/jeromew21/she/blob/main/std/mat.she#L454)_

### `Mat4::op_mul`

```she
fn Mat4::op_mul(a: Mat4, b: Mat4) Mat4
```

_Defined at [`std/mat.she:461`](https://github.com/jeromew21/she/blob/main/std/mat.she#L461)_

### `Mat4::op_eq`

```she
fn Mat4::op_eq(a: Mat4, b: Mat4) Bool
```

_Defined at [`std/mat.she:476`](https://github.com/jeromew21/she/blob/main/std/mat.she#L476)_

### `Mat4::op_neq`

```she
fn Mat4::op_neq(a: Mat4, b: Mat4) Bool
```

_Defined at [`std/mat.she:480`](https://github.com/jeromew21/she/blob/main/std/mat.she#L480)_

### `Mat4::mul_vec4`

Multiplies `self` by column vector `v`.

```she
fn Mat4::mul_vec4(self: Mat4, v: Vec4) Vec4
```

_Defined at [`std/mat.she:485`](https://github.com/jeromew21/she/blob/main/std/mat.she#L485)_

### `Mat4::transform_point`

Transforms a 3D point `(v.x, v.y, v.z, 1.0)` with perspective divide when `w != 1.0`.

```she
fn Mat4::transform_point(self: Mat4, v: Vec3) Vec3
```

_Defined at [`std/mat.she:496`](https://github.com/jeromew21/she/blob/main/std/mat.she#L496)_

### `Mat4::transform_dir`

Transforms a 3D direction vector `(v.x, v.y, v.z, 0.0)` (ignores translation).

```she
fn Mat4::transform_dir(self: Mat4, v: Vec3) Vec3
```

_Defined at [`std/mat.she:505`](https://github.com/jeromew21/she/blob/main/std/mat.she#L505)_

### `Mat4::transpose`

Returns the transpose of `self`.

```she
fn Mat4::transpose(self: Mat4) Mat4
```

_Defined at [`std/mat.she:511`](https://github.com/jeromew21/she/blob/main/std/mat.she#L511)_

### `Mat4::det`

Returns the determinant of `self`.

```she
fn Mat4::det(self: Mat4) Double
```

_Defined at [`std/mat.she:523`](https://github.com/jeromew21/she/blob/main/std/mat.she#L523)_

### `Mat4::inverse`

Returns the inverse of `self`, or `null` if singular.

```she
fn Mat4::inverse(self: Mat4) ?Mat4
```

_Defined at [`std/mat.she:543`](https://github.com/jeromew21/she/blob/main/std/mat.she#L543)_
