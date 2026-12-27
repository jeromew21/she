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

_Defined at [`std/task.she:6`](https://github.com/jeromew21/she/blob/main/std/task.she#L6)_

### `Scope` (Struct)

```she
Scope :: struct {
    handles: [Int],
}
```

_Defined at [`std/task.she:11`](https://github.com/jeromew21/she/blob/main/std/task.she#L11)_

### `Channel[T]` (Struct)

```she
Channel[T] :: struct {
    buf: [T],
    head: Int,
    cap: Int,
    closed: Bool,
    recv_seq: Int,
    send_wq: Int,
    recv_wq: Int,
    ack_wq: Int,
}
```

_Defined at [`std/task.she:56`](https://github.com/jeromew21/she/blob/main/std/task.she#L56)_

### `Mutex[T]` (Struct)

```she
Mutex[T] :: struct {
    val: T,
    locked: Bool,
    owner: Int,
    depth: Int,
    wq: Int,
}
```

_Defined at [`std/task.she:195`](https://github.com/jeromew21/she/blob/main/std/task.she#L195)_

### `Thread` (Struct)

```she
Thread :: struct {
    handle: Int,
}
```

_Defined at [`std/task.she:260`](https://github.com/jeromew21/she/blob/main/std/task.she#L260)_

### `SyncMutex[T]` (Struct)

```she
SyncMutex[T] :: struct {
    val: T,
    handle: Int,
}
```

_Defined at [`std/task.she:305`](https://github.com/jeromew21/she/blob/main/std/task.she#L305)_

### `AtomicInt` (Struct)

```she
AtomicInt :: struct {
    handle: Int,
}
```

_Defined at [`std/task.she:344`](https://github.com/jeromew21/she/blob/main/std/task.she#L344)_

### `AtomicBool` (Struct)

Lock-free sequentially-consistent atomic boolean safe across OS threads.

```she
AtomicBool :: struct {
    handle: Int,
}
```

_Defined at [`std/task.she:384`](https://github.com/jeromew21/she/blob/main/std/task.she#L384)_

## Functions

### `Scope::run`

```she
fn Scope::run(body: fn(Scope))
```

_Defined at [`std/task.she:15`](https://github.com/jeromew21/she/blob/main/std/task.she#L15)_

### `Scope::fork[T]`

```she
fn Scope::fork[T](s: Scope, f: fn() T) Task[T]
```

_Defined at [`std/task.she:25`](https://github.com/jeromew21/she/blob/main/std/task.she#L25)_

### `Scope::spawn`

```she
fn Scope::spawn(s: Scope, f: fn())
```

_Defined at [`std/task.she:36`](https://github.com/jeromew21/she/blob/main/std/task.she#L36)_

### `Task::join[T]`

```she
fn Task::join[T](t: Task[T]) T
```

_Defined at [`std/task.she:41`](https://github.com/jeromew21/she/blob/main/std/task.she#L41)_

### `Task::yield`

Yields the current cooperative fiber to the scheduler.

```she
fn Task::yield()
```

_Defined at [`std/task.she:47`](https://github.com/jeromew21/she/blob/main/std/task.she#L47)_

### `Task::sleep_ms`

Sleeps the current OS thread for `ms` milliseconds.

```she
fn Task::sleep_ms(ms: Int)
```

_Defined at [`std/task.she:52`](https://github.com/jeromew21/she/blob/main/std/task.she#L52)_

### `Channel::new[T]`

Creates a synchronous unbuffered cooperative channel (`cap = 0`; sender waits until a receiver consumes).

```she
ch := Channel::new[Int]();
Scope::run(fn(s: Scope) {
    s.spawn(fn() { ch.send(42); });
    val := ch.recv();
});
```

```she
fn Channel::new[T]() Channel[T]
```

_Defined at [`std/task.she:76`](https://github.com/jeromew21/she/blob/main/std/task.she#L76)_

### `Channel::buffered[T]`

```she
fn Channel::buffered[T](cap: Int) Channel[T]
```

_Defined at [`std/task.she:91`](https://github.com/jeromew21/she/blob/main/std/task.she#L91)_

### `Channel::send[T]`

```she
fn Channel::send[T](ch: Channel[T], val: T) Bool
```

_Defined at [`std/task.she:110`](https://github.com/jeromew21/she/blob/main/std/task.she#L110)_

### `Channel::recv[T]`

```she
fn Channel::recv[T](ch: Channel[T]) ?T
```

_Defined at [`std/task.she:155`](https://github.com/jeromew21/she/blob/main/std/task.she#L155)_

### `Channel::try_recv[T]`

```she
fn Channel::try_recv[T](ch: Channel[T]) ?T
```

_Defined at [`std/task.she:171`](https://github.com/jeromew21/she/blob/main/std/task.she#L171)_

### `Channel::close[T]`

```she
fn Channel::close[T](ch: Channel[T])
```

_Defined at [`std/task.she:184`](https://github.com/jeromew21/she/blob/main/std/task.she#L184)_

### `Channel::is_closed[T]`

```she
fn Channel::is_closed[T](ch: Channel[T]) Bool
```

_Defined at [`std/task.she:191`](https://github.com/jeromew21/she/blob/main/std/task.she#L191)_

### `Mutex::new[T]`

```she
fn Mutex::new[T](val: T) Mutex[T]
```

_Defined at [`std/task.she:203`](https://github.com/jeromew21/she/blob/main/std/task.she#L203)_

### `Mutex::with[T, R]`

```she
fn Mutex::with[T, R](m: Mutex[T], f: fn(T) R) R
```

_Defined at [`std/task.she:234`](https://github.com/jeromew21/she/blob/main/std/task.she#L234)_

### `Mutex::update[T]`

```she
fn Mutex::update[T](m: Mutex[T], f: fn(T) T)
```

_Defined at [`std/task.she:241`](https://github.com/jeromew21/she/blob/main/std/task.she#L241)_

### `Mutex::get[T]`

```she
fn Mutex::get[T](m: Mutex[T]) T
```

_Defined at [`std/task.she:247`](https://github.com/jeromew21/she/blob/main/std/task.she#L247)_

### `Mutex::set[T]`

```she
fn Mutex::set[T](m: Mutex[T], val: T)
```

_Defined at [`std/task.she:254`](https://github.com/jeromew21/she/blob/main/std/task.she#L254)_

### `Thread::spawn`

```she
fn Thread::spawn(f: fn()) Thread
```

_Defined at [`std/task.she:264`](https://github.com/jeromew21/she/blob/main/std/task.she#L264)_

### `Thread::join`

```she
fn Thread::join(t: Thread)
```

_Defined at [`std/task.she:270`](https://github.com/jeromew21/she/blob/main/std/task.she#L270)_

### `Thread::parallel_for`

Splits `0..n` across `workers` OS threads, invoking `body(start, end)` per chunk.
Note: use `AtomicInt` or `SyncMutex` when mutating shared state across threads.

```she
sum := AtomicInt::new(0);
Thread::parallel_for(100, 4, fn(s: Int, e: Int) {
    for i in s..e { sum.add(i); }
});
```

```she
fn Thread::parallel_for(n: Int, workers: Int, body: fn(Int, Int))
```

_Defined at [`std/task.she:283`](https://github.com/jeromew21/she/blob/main/std/task.she#L283)_

### `SyncMutex::new[T]`

```she
fn SyncMutex::new[T](val: T) SyncMutex[T]
```

_Defined at [`std/task.she:310`](https://github.com/jeromew21/she/blob/main/std/task.she#L310)_

### `SyncMutex::with[T, R]`

```she
fn SyncMutex::with[T, R](m: SyncMutex[T], f: fn(T) R) R
```

_Defined at [`std/task.she:318`](https://github.com/jeromew21/she/blob/main/std/task.she#L318)_

### `SyncMutex::update[T]`

```she
fn SyncMutex::update[T](m: SyncMutex[T], f: fn(T) T)
```

_Defined at [`std/task.she:325`](https://github.com/jeromew21/she/blob/main/std/task.she#L325)_

### `SyncMutex::get[T]`

```she
fn SyncMutex::get[T](m: SyncMutex[T]) T
```

_Defined at [`std/task.she:331`](https://github.com/jeromew21/she/blob/main/std/task.she#L331)_

### `SyncMutex::set[T]`

```she
fn SyncMutex::set[T](m: SyncMutex[T], val: T)
```

_Defined at [`std/task.she:338`](https://github.com/jeromew21/she/blob/main/std/task.she#L338)_

### `AtomicInt::new`

```she
fn AtomicInt::new(val: Int) AtomicInt
```

_Defined at [`std/task.she:348`](https://github.com/jeromew21/she/blob/main/std/task.she#L348)_

### `AtomicInt::get`

```she
fn AtomicInt::get(a: AtomicInt) Int
```

_Defined at [`std/task.she:353`](https://github.com/jeromew21/she/blob/main/std/task.she#L353)_

### `AtomicInt::set`

```she
fn AtomicInt::set(a: AtomicInt, val: Int)
```

_Defined at [`std/task.she:357`](https://github.com/jeromew21/she/blob/main/std/task.she#L357)_

### `AtomicInt::add`

```she
fn AtomicInt::add(a: AtomicInt, delta: Int) Int
```

_Defined at [`std/task.she:361`](https://github.com/jeromew21/she/blob/main/std/task.she#L361)_

### `AtomicInt::sub`

```she
fn AtomicInt::sub(a: AtomicInt, delta: Int) Int
```

_Defined at [`std/task.she:365`](https://github.com/jeromew21/she/blob/main/std/task.she#L365)_

### `AtomicInt::swap`

```she
fn AtomicInt::swap(a: AtomicInt, val: Int) Int
```

_Defined at [`std/task.she:369`](https://github.com/jeromew21/she/blob/main/std/task.she#L369)_

### `AtomicInt::cas`

```she
fn AtomicInt::cas(a: AtomicInt, expected: Int, desired: Int) Bool
```

_Defined at [`std/task.she:379`](https://github.com/jeromew21/she/blob/main/std/task.she#L379)_

### `AtomicBool::new`

```she
fn AtomicBool::new(val: Bool) AtomicBool
```

_Defined at [`std/task.she:388`](https://github.com/jeromew21/she/blob/main/std/task.she#L388)_

### `AtomicBool::get`

```she
fn AtomicBool::get(a: AtomicBool) Bool
```

_Defined at [`std/task.she:395`](https://github.com/jeromew21/she/blob/main/std/task.she#L395)_

### `AtomicBool::set`

```she
fn AtomicBool::set(a: AtomicBool, val: Bool)
```

_Defined at [`std/task.she:399`](https://github.com/jeromew21/she/blob/main/std/task.she#L399)_

### `AtomicBool::swap`

```she
fn AtomicBool::swap(a: AtomicBool, val: Bool) Bool
```

_Defined at [`std/task.she:405`](https://github.com/jeromew21/she/blob/main/std/task.she#L405)_

### `AtomicBool::cas`

```she
fn AtomicBool::cas(a: AtomicBool, expected: Bool, desired: Bool) Bool
```

_Defined at [`std/task.she:417`](https://github.com/jeromew21/she/blob/main/std/task.she#L417)_
