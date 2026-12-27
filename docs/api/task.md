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

_Defined at [`std/task.she:177`](https://github.com/jeromew21/she/blob/main/std/task.she#L177)_

### `Thread` (Struct)

```she
Thread :: struct {
    handle: Int,
}
```

_Defined at [`std/task.she:242`](https://github.com/jeromew21/she/blob/main/std/task.she#L242)_

### `SyncMutex[T]` (Struct)

```she
SyncMutex[T] :: struct {
    val: T,
    handle: Int,
}
```

_Defined at [`std/task.she:287`](https://github.com/jeromew21/she/blob/main/std/task.she#L287)_

### `AtomicInt` (Struct)

```she
AtomicInt :: struct {
    handle: Int,
}
```

_Defined at [`std/task.she:326`](https://github.com/jeromew21/she/blob/main/std/task.she#L326)_

### `AtomicBool` (Struct)

Lock-free sequentially-consistent atomic boolean safe across OS threads.

```she
AtomicBool :: struct {
    handle: Int,
}
```

_Defined at [`std/task.she:366`](https://github.com/jeromew21/she/blob/main/std/task.she#L366)_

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

_Defined at [`std/task.she:75`](https://github.com/jeromew21/she/blob/main/std/task.she#L75)_

### `Channel::buffered[T]`

```she
fn Channel::buffered[T](cap: Int) Channel[T]
```

_Defined at [`std/task.she:89`](https://github.com/jeromew21/she/blob/main/std/task.she#L89)_

### `Channel::send[T]`

```she
fn Channel::send[T](ch: Channel[T], val: T) Bool
```

_Defined at [`std/task.she:107`](https://github.com/jeromew21/she/blob/main/std/task.she#L107)_

### `Channel::recv[T]`

```she
fn Channel::recv[T](ch: Channel[T]) ?T
```

_Defined at [`std/task.she:135`](https://github.com/jeromew21/she/blob/main/std/task.she#L135)_

### `Channel::try_recv[T]`

```she
fn Channel::try_recv[T](ch: Channel[T]) ?T
```

_Defined at [`std/task.she:152`](https://github.com/jeromew21/she/blob/main/std/task.she#L152)_

### `Channel::close[T]`

```she
fn Channel::close[T](ch: Channel[T])
```

_Defined at [`std/task.she:166`](https://github.com/jeromew21/she/blob/main/std/task.she#L166)_

### `Channel::is_closed[T]`

```she
fn Channel::is_closed[T](ch: Channel[T]) Bool
```

_Defined at [`std/task.she:173`](https://github.com/jeromew21/she/blob/main/std/task.she#L173)_

### `Mutex::new[T]`

```she
fn Mutex::new[T](val: T) Mutex[T]
```

_Defined at [`std/task.she:185`](https://github.com/jeromew21/she/blob/main/std/task.she#L185)_

### `Mutex::with[T, R]`

```she
fn Mutex::with[T, R](m: Mutex[T], f: fn(T) R) R
```

_Defined at [`std/task.she:216`](https://github.com/jeromew21/she/blob/main/std/task.she#L216)_

### `Mutex::update[T]`

```she
fn Mutex::update[T](m: Mutex[T], f: fn(T) T)
```

_Defined at [`std/task.she:223`](https://github.com/jeromew21/she/blob/main/std/task.she#L223)_

### `Mutex::get[T]`

```she
fn Mutex::get[T](m: Mutex[T]) T
```

_Defined at [`std/task.she:229`](https://github.com/jeromew21/she/blob/main/std/task.she#L229)_

### `Mutex::set[T]`

```she
fn Mutex::set[T](m: Mutex[T], val: T)
```

_Defined at [`std/task.she:236`](https://github.com/jeromew21/she/blob/main/std/task.she#L236)_

### `Thread::spawn`

```she
fn Thread::spawn(f: fn()) Thread
```

_Defined at [`std/task.she:246`](https://github.com/jeromew21/she/blob/main/std/task.she#L246)_

### `Thread::join`

```she
fn Thread::join(t: Thread)
```

_Defined at [`std/task.she:252`](https://github.com/jeromew21/she/blob/main/std/task.she#L252)_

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

_Defined at [`std/task.she:265`](https://github.com/jeromew21/she/blob/main/std/task.she#L265)_

### `SyncMutex::new[T]`

```she
fn SyncMutex::new[T](val: T) SyncMutex[T]
```

_Defined at [`std/task.she:292`](https://github.com/jeromew21/she/blob/main/std/task.she#L292)_

### `SyncMutex::with[T, R]`

```she
fn SyncMutex::with[T, R](m: SyncMutex[T], f: fn(T) R) R
```

_Defined at [`std/task.she:300`](https://github.com/jeromew21/she/blob/main/std/task.she#L300)_

### `SyncMutex::update[T]`

```she
fn SyncMutex::update[T](m: SyncMutex[T], f: fn(T) T)
```

_Defined at [`std/task.she:307`](https://github.com/jeromew21/she/blob/main/std/task.she#L307)_

### `SyncMutex::get[T]`

```she
fn SyncMutex::get[T](m: SyncMutex[T]) T
```

_Defined at [`std/task.she:313`](https://github.com/jeromew21/she/blob/main/std/task.she#L313)_

### `SyncMutex::set[T]`

```she
fn SyncMutex::set[T](m: SyncMutex[T], val: T)
```

_Defined at [`std/task.she:320`](https://github.com/jeromew21/she/blob/main/std/task.she#L320)_

### `AtomicInt::new`

```she
fn AtomicInt::new(val: Int) AtomicInt
```

_Defined at [`std/task.she:330`](https://github.com/jeromew21/she/blob/main/std/task.she#L330)_

### `AtomicInt::get`

```she
fn AtomicInt::get(a: AtomicInt) Int
```

_Defined at [`std/task.she:335`](https://github.com/jeromew21/she/blob/main/std/task.she#L335)_

### `AtomicInt::set`

```she
fn AtomicInt::set(a: AtomicInt, val: Int)
```

_Defined at [`std/task.she:339`](https://github.com/jeromew21/she/blob/main/std/task.she#L339)_

### `AtomicInt::add`

```she
fn AtomicInt::add(a: AtomicInt, delta: Int) Int
```

_Defined at [`std/task.she:343`](https://github.com/jeromew21/she/blob/main/std/task.she#L343)_

### `AtomicInt::sub`

```she
fn AtomicInt::sub(a: AtomicInt, delta: Int) Int
```

_Defined at [`std/task.she:347`](https://github.com/jeromew21/she/blob/main/std/task.she#L347)_

### `AtomicInt::swap`

```she
fn AtomicInt::swap(a: AtomicInt, val: Int) Int
```

_Defined at [`std/task.she:351`](https://github.com/jeromew21/she/blob/main/std/task.she#L351)_

### `AtomicInt::cas`

```she
fn AtomicInt::cas(a: AtomicInt, expected: Int, desired: Int) Bool
```

_Defined at [`std/task.she:361`](https://github.com/jeromew21/she/blob/main/std/task.she#L361)_

### `AtomicBool::new`

```she
fn AtomicBool::new(val: Bool) AtomicBool
```

_Defined at [`std/task.she:370`](https://github.com/jeromew21/she/blob/main/std/task.she#L370)_

### `AtomicBool::get`

```she
fn AtomicBool::get(a: AtomicBool) Bool
```

_Defined at [`std/task.she:377`](https://github.com/jeromew21/she/blob/main/std/task.she#L377)_

### `AtomicBool::set`

```she
fn AtomicBool::set(a: AtomicBool, val: Bool)
```

_Defined at [`std/task.she:381`](https://github.com/jeromew21/she/blob/main/std/task.she#L381)_

### `AtomicBool::swap`

```she
fn AtomicBool::swap(a: AtomicBool, val: Bool) Bool
```

_Defined at [`std/task.she:387`](https://github.com/jeromew21/she/blob/main/std/task.she#L387)_

### `AtomicBool::cas`

```she
fn AtomicBool::cas(a: AtomicBool, expected: Bool, desired: Bool) Bool
```

_Defined at [`std/task.she:399`](https://github.com/jeromew21/she/blob/main/std/task.she#L399)_
