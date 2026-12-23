# `std/task.she`

std/task.she - Structured concurrency (`Scope`, `Task[T]`, `Channel[T]`, `Mutex[T]`) and OS `Thread`s

```she
import "std/task.she";
```

## Types

### `Task[T]` (Struct)

```she
Task[T] :: struct {
    handle: Int,
    box: [T],
}
```

_Defined at [`std/task.she:4`](../../std/task.she#L4)_

### `Scope` (Struct)

```she
Scope :: struct {
    handles: [Int],
}
```

_Defined at [`std/task.she:9`](../../std/task.she#L9)_

### `Channel[T]` (Struct)

```she
Channel[T] :: struct {
    buf: [T],
    cap: Int,
    closed: Bool,
    send_wq: Int,
    recv_wq: Int,
}
```

_Defined at [`std/task.she:50`](../../std/task.she#L50)_

### `Mutex[T]` (Struct)

```she
Mutex[T] :: struct {
    val: T,
    locked: Bool,
    wq: Int,
}
```

_Defined at [`std/task.she:163`](../../std/task.she#L163)_

### `Thread` (Struct)

```she
Thread :: struct {
    handle: Int,
}
```

_Defined at [`std/task.she:216`](../../std/task.she#L216)_

### `SyncMutex[T]` (Struct)

```she
SyncMutex[T] :: struct {
    val: T,
    handle: Int,
}
```

_Defined at [`std/task.she:252`](../../std/task.she#L252)_

### `AtomicInt` (Struct)

```she
AtomicInt :: struct {
    handle: Int,
}
```

_Defined at [`std/task.she:291`](../../std/task.she#L291)_

## Functions

### `Scope::run`

```she
fn Scope::run(body: fn(Scope))
```

_Defined at [`std/task.she:13`](../../std/task.she#L13)_

### `Scope::fork[T]`

```she
fn Scope::fork[T](s: Scope, f: fn() T) Task[T]
```

_Defined at [`std/task.she:21`](../../std/task.she#L21)_

### `Scope::spawn`

```she
fn Scope::spawn(s: Scope, f: fn())
```

_Defined at [`std/task.she:32`](../../std/task.she#L32)_

### `Task::join[T]`

```she
fn Task::join[T](t: Task[T]) T
```

_Defined at [`std/task.she:37`](../../std/task.she#L37)_

### `Task::yield`

```she
fn Task::yield()
```

_Defined at [`std/task.she:42`](../../std/task.she#L42)_

### `Task::sleep_ms`

```she
fn Task::sleep_ms(ms: Int)
```

_Defined at [`std/task.she:46`](../../std/task.she#L46)_

### `Channel::new[T]`

```she
fn Channel::new[T]() Channel[T]
```

_Defined at [`std/task.she:58`](../../std/task.she#L58)_

### `Channel::buffered[T]`

```she
fn Channel::buffered[T](cap: Int) Channel[T]
```

_Defined at [`std/task.she:70`](../../std/task.she#L70)_

### `Channel::send[T]`

```she
fn Channel::send[T](ch: Channel[T], val: T) Bool
```

_Defined at [`std/task.she:86`](../../std/task.she#L86)_

### `Channel::recv[T]`

```she
fn Channel::recv[T](ch: Channel[T]) ?T
```

_Defined at [`std/task.she:107`](../../std/task.she#L107)_

### `Channel::try_recv[T]`

```she
fn Channel::try_recv[T](ch: Channel[T]) ?T
```

_Defined at [`std/task.she:120`](../../std/task.she#L120)_

### `Channel::recv_or[T]`

```she
fn Channel::recv_or[T](ch: Channel[T], fallback: T) T
```

_Defined at [`std/task.she:130`](../../std/task.she#L130)_

### `Channel::try_recv_or[T]`

```she
fn Channel::try_recv_or[T](ch: Channel[T], fallback: T) T
```

_Defined at [`std/task.she:143`](../../std/task.she#L143)_

### `Channel::close[T]`

```she
fn Channel::close[T](ch: Channel[T])
```

_Defined at [`std/task.she:153`](../../std/task.she#L153)_

### `Channel::is_closed[T]`

```she
fn Channel::is_closed[T](ch: Channel[T]) Bool
```

_Defined at [`std/task.she:159`](../../std/task.she#L159)_

### `Mutex::new[T]`

```she
fn Mutex::new[T](val: T) Mutex[T]
```

_Defined at [`std/task.she:169`](../../std/task.she#L169)_

### `Mutex::with[T, R]`

```she
fn Mutex::with[T, R](m: Mutex[T], f: fn(T) R) R
```

_Defined at [`std/task.she:178`](../../std/task.she#L178)_

### `Mutex::update[T]`

```she
fn Mutex::update[T](m: Mutex[T], f: fn(T) T)
```

_Defined at [`std/task.she:189`](../../std/task.she#L189)_

### `Mutex::get[T]`

```she
fn Mutex::get[T](m: Mutex[T]) T
```

_Defined at [`std/task.she:199`](../../std/task.she#L199)_

### `Mutex::set[T]`

```she
fn Mutex::set[T](m: Mutex[T], val: T)
```

_Defined at [`std/task.she:206`](../../std/task.she#L206)_

### `Thread::spawn`

```she
fn Thread::spawn(f: fn()) Thread
```

_Defined at [`std/task.she:220`](../../std/task.she#L220)_

### `Thread::join`

```she
fn Thread::join(t: Thread)
```

_Defined at [`std/task.she:226`](../../std/task.she#L226)_

### `Thread::parallel_for`

```she
fn Thread::parallel_for(n: Int, workers: Int, body: fn(Int, Int))
```

_Defined at [`std/task.she:230`](../../std/task.she#L230)_

### `SyncMutex::new[T]`

```she
fn SyncMutex::new[T](val: T) SyncMutex[T]
```

_Defined at [`std/task.she:257`](../../std/task.she#L257)_

### `SyncMutex::with[T, R]`

```she
fn SyncMutex::with[T, R](m: SyncMutex[T], f: fn(T) R) R
```

_Defined at [`std/task.she:265`](../../std/task.she#L265)_

### `SyncMutex::update[T]`

```she
fn SyncMutex::update[T](m: SyncMutex[T], f: fn(T) T)
```

_Defined at [`std/task.she:272`](../../std/task.she#L272)_

### `SyncMutex::get[T]`

```she
fn SyncMutex::get[T](m: SyncMutex[T]) T
```

_Defined at [`std/task.she:278`](../../std/task.she#L278)_

### `SyncMutex::set[T]`

```she
fn SyncMutex::set[T](m: SyncMutex[T], val: T)
```

_Defined at [`std/task.she:285`](../../std/task.she#L285)_

### `AtomicInt::new`

```she
fn AtomicInt::new(val: Int) AtomicInt
```

_Defined at [`std/task.she:295`](../../std/task.she#L295)_

### `AtomicInt::get`

```she
fn AtomicInt::get(a: AtomicInt) Int
```

_Defined at [`std/task.she:300`](../../std/task.she#L300)_

### `AtomicInt::set`

```she
fn AtomicInt::set(a: AtomicInt, val: Int)
```

_Defined at [`std/task.she:304`](../../std/task.she#L304)_

### `AtomicInt::add`

```she
fn AtomicInt::add(a: AtomicInt, delta: Int) Int
```

_Defined at [`std/task.she:308`](../../std/task.she#L308)_

### `AtomicInt::sub`

```she
fn AtomicInt::sub(a: AtomicInt, delta: Int) Int
```

_Defined at [`std/task.she:312`](../../std/task.she#L312)_

### `AtomicInt::cas`

```she
fn AtomicInt::cas(a: AtomicInt, expected: Int, desired: Int) Bool
```

_Defined at [`std/task.she:316`](../../std/task.she#L316)_
