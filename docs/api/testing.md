# `std/testing.she`

std/testing.she - Unit testing assertions, test runner, and micro-benchmarking harness

Quick start:

```she
import "std/testing.she";

t := Test::new("math");
t.run("addition", fn(c: TestContext) {
    c.eq(2 + 2, 4, "2 + 2 should equal 4");
    c.approx(0.1 + 0.2, 0.3, 0.000001, "float tolerance");
});
t.finish();
```

```she
import "std/testing.she";
```

## Types

### `TestContext` (Struct)

Per-test context passed to each test callback.

```she
TestContext :: struct {
    name: String,
    failed: Bool,
    failures: [String],
}
```

_Defined at [`std/testing.she:21`](https://github.com/jeromew21/she/blob/main/std/testing.she#L21)_

### `TestSuite` (Struct)

Test suite runner that tracks pass/fail counts across named test cases.

```she
TestSuite :: struct {
    suite_name: String,
    passed: Int,
    failed: Int,
}
```

_Defined at [`std/testing.she:28`](https://github.com/jeromew21/she/blob/main/std/testing.she#L28)_

### `BenchResult` (Struct)

Result returned by `Bench::run`.

```she
BenchResult :: struct {
    name: String,
    iterations: Int,
    total_ms: Int,
    ns_per_op: Double,
}
```

_Defined at [`std/testing.she:35`](https://github.com/jeromew21/she/blob/main/std/testing.she#L35)_

### `Test` (Struct)

Namespace for creating test suites.

```she
Test :: struct {}
```

_Defined at [`std/testing.she:43`](https://github.com/jeromew21/she/blob/main/std/testing.she#L43)_

### `Bench` (Struct)

Namespace for running micro-benchmarks.

```she
Bench :: struct {}
```

_Defined at [`std/testing.she:46`](https://github.com/jeromew21/she/blob/main/std/testing.she#L46)_

## Functions

### `Test::new`

Creates a new `TestSuite` with the given name.

```she
fn Test::new(name: String) TestSuite
```

_Defined at [`std/testing.she:49`](https://github.com/jeromew21/she/blob/main/std/testing.she#L49)_

### `TestContext::fail`

Records a failure message on `c`.

```she
fn TestContext::fail(c: TestContext, msg: String)
```

_Defined at [`std/testing.she:55`](https://github.com/jeromew21/she/blob/main/std/testing.she#L55)_

### `TestContext::is_true`

Asserts that `cond` is `true`.

```she
fn TestContext::is_true(c: TestContext, cond: Bool, msg: String)
```

_Defined at [`std/testing.she:61`](https://github.com/jeromew21/she/blob/main/std/testing.she#L61)_

### `TestContext::is_false`

Asserts that `cond` is `false`.

```she
fn TestContext::is_false(c: TestContext, cond: Bool, msg: String)
```

_Defined at [`std/testing.she:68`](https://github.com/jeromew21/she/blob/main/std/testing.she#L68)_

### `TestContext::eq[T]`

Asserts that `actual == expected`.

```she
fn TestContext::eq[T](c: TestContext, actual: T, expected: T, msg: String)
```

_Defined at [`std/testing.she:75`](https://github.com/jeromew21/she/blob/main/std/testing.she#L75)_

### `TestContext::ne[T]`

Asserts that `actual != unexpected`.

```she
fn TestContext::ne[T](c: TestContext, actual: T, unexpected: T, msg: String)
```

_Defined at [`std/testing.she:82`](https://github.com/jeromew21/she/blob/main/std/testing.she#L82)_

### `TestContext::approx`

Asserts that `|actual - expected| <= eps`.

```she
fn TestContext::approx(c: TestContext, actual: Double, expected: Double, eps: Double, msg: String)
```

_Defined at [`std/testing.she:89`](https://github.com/jeromew21/she/blob/main/std/testing.she#L89)_

### `TestSuite::run`

Runs a named test case inside the suite and records pass/fail status.

```she
fn TestSuite::run(s: TestSuite, name: String, body: fn(TestContext))
```

_Defined at [`std/testing.she:98`](https://github.com/jeromew21/she/blob/main/std/testing.she#L98)_

### `TestSuite::ok`

Returns `true` if all tests in the suite passed.

```she
fn TestSuite::ok(s: TestSuite) Bool
```

_Defined at [`std/testing.she:113`](https://github.com/jeromew21/she/blob/main/std/testing.she#L113)_

### `TestSuite::finish`

Exits with code 1 if any test failed; otherwise returns cleanly.

```she
fn TestSuite::finish(s: TestSuite)
```

_Defined at [`std/testing.she:118`](https://github.com/jeromew21/she/blob/main/std/testing.she#L118)_

### `Bench::run`

Runs `warmup` unmeasured iterations followed by `iterations` measured iterations of `body`.

```she
fn Bench::run(name: String, warmup: Int, iterations: Int, body: fn()) BenchResult
```

_Defined at [`std/testing.she:126`](https://github.com/jeromew21/she/blob/main/std/testing.she#L126)_
