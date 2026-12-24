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

_Defined at [`std/task.she:4`](https://github.com/jeromew21/she/blob/main/std/task.she#L4)_

### `Scope` (Struct)

```she
Scope :: struct {
    handles: [Int],
}
```

_Defined at [`std/task.she:9`](https://github.com/jeromew21/she/blob/main/std/task.she#L9)_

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

_Defined at [`std/task.she:50`](https://github.com/jeromew21/she/blob/main/std/task.she#L50)_

### `Mutex[T]` (Struct)

```she
Mutex[T] :: struct {
    val: T,
    locked: Bool,
    wq: Int,
}
```

_Defined at [`std/task.she:147`](https://github.com/jeromew21/she/blob/main/std/task.she#L147)_

### `Thread` (Struct)

```she
Thread :: struct {
    handle: Int,
}
```

_Defined at [`std/task.she:200`](https://github.com/jeromew21/she/blob/main/std/task.she#L200)_

### `SyncMutex[T]` (Struct)

```she
SyncMutex[T] :: struct {
    val: T,
    handle: Int,
}
```

_Defined at [`std/task.she:245`](https://github.com/jeromew21/she/blob/main/std/task.she#L245)_

### `AtomicInt` (Struct)

```she
AtomicInt :: struct {
    handle: Int,
}
```

_Defined at [`std/task.she:284`](https://github.com/jeromew21/she/blob/main/std/task.she#L284)_

## Functions

### `Scope::run`

```she
fn Scope::run(body: fn(Scope))
```

_Defined at [`std/task.she:13`](https://github.com/jeromew21/she/blob/main/std/task.she#L13)_

### `Scope::fork[T]`

```she
fn Scope::fork[T](s: Scope, f: fn() T) Task[T]
```

_Defined at [`std/task.she:21`](https://github.com/jeromew21/she/blob/main/std/task.she#L21)_

### `Scope::spawn`

```she
fn Scope::spawn(s: Scope, f: fn())
```

_Defined at [`std/task.she:32`](https://github.com/jeromew21/she/blob/main/std/task.she#L32)_

### `Task::join[T]`

```she
fn Task::join[T](t: Task[T]) T
```

_Defined at [`std/task.she:37`](https://github.com/jeromew21/she/blob/main/std/task.she#L37)_

### `Task::yield`

```she
fn Task::yield()
```

_Defined at [`std/task.she:42`](https://github.com/jeromew21/she/blob/main/std/task.she#L42)_

### `Task::sleep_ms`

```she
fn Task::sleep_ms(ms: Int)
```

_Defined at [`std/task.she:46`](https://github.com/jeromew21/she/blob/main/std/task.she#L46)_

### `Channel::new[T]`

Creates an unbounded cooperative channel for fiber communication.

```she
ch := Channel::new[Int]();
Fiber::spawn(fn() { ch.send(42); });
val := ch.recv();
```

```she
fn Channel::new[T]() Channel[T]
```

_Defined at [`std/task.she:65`](https://github.com/jeromew21/she/blob/main/std/task.she#L65)_

### `Channel::buffered[T]`

```she
fn Channel::buffered[T](cap: Int) Channel[T]
```

_Defined at [`std/task.she:77`](https://github.com/jeromew21/she/blob/main/std/task.she#L77)_

### `Channel::send[T]`

```she
fn Channel::send[T](ch: Channel[T], val: T) Bool
```

_Defined at [`std/task.she:93`](https://github.com/jeromew21/she/blob/main/std/task.she#L93)_

### `Channel::recv[T]`

```she
fn Channel::recv[T](ch: Channel[T]) ?T
```

_Defined at [`std/task.she:114`](https://github.com/jeromew21/she/blob/main/std/task.she#L114)_

### `Channel::try_recv[T]`

```she
fn Channel::try_recv[T](ch: Channel[T]) ?T
```

_Defined at [`std/task.she:127`](https://github.com/jeromew21/she/blob/main/std/task.she#L127)_

### `Channel::close[T]`

```she
fn Channel::close[T](ch: Channel[T])
```

_Defined at [`std/task.she:137`](https://github.com/jeromew21/she/blob/main/std/task.she#L137)_

### `Channel::is_closed[T]`

```she
fn Channel::is_closed[T](ch: Channel[T]) Bool
```

_Defined at [`std/task.she:143`](https://github.com/jeromew21/she/blob/main/std/task.she#L143)_

### `Mutex::new[T]`

```she
fn Mutex::new[T](val: T) Mutex[T]
```

_Defined at [`std/task.she:153`](https://github.com/jeromew21/she/blob/main/std/task.she#L153)_

### `Mutex::with[T, R]`

```she
fn Mutex::with[T, R](m: Mutex[T], f: fn(T) R) R
```

_Defined at [`std/task.she:162`](https://github.com/jeromew21/she/blob/main/std/task.she#L162)_

### `Mutex::update[T]`

```she
fn Mutex::update[T](m: Mutex[T], f: fn(T) T)
```

_Defined at [`std/task.she:173`](https://github.com/jeromew21/she/blob/main/std/task.she#L173)_

### `Mutex::get[T]`

```she
fn Mutex::get[T](m: Mutex[T]) T
```

_Defined at [`std/task.she:183`](https://github.com/jeromew21/she/blob/main/std/task.she#L183)_

### `Mutex::set[T]`

```she
fn Mutex::set[T](m: Mutex[T], val: T)
```

_Defined at [`std/task.she:190`](https://github.com/jeromew21/she/blob/main/std/task.she#L190)_

### `Thread::spawn`

```she
fn Thread::spawn(f: fn()) Thread
```

_Defined at [`std/task.she:204`](https://github.com/jeromew21/she/blob/main/std/task.she#L204)_

### `Thread::join`

```she
fn Thread::join(t: Thread)
```

_Defined at [`std/task.she:210`](https://github.com/jeromew21/she/blob/main/std/task.she#L210)_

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

_Defined at [`std/task.she:223`](https://github.com/jeromew21/she/blob/main/std/task.she#L223)_

### `SyncMutex::new[T]`

```she
fn SyncMutex::new[T](val: T) SyncMutex[T]
```

_Defined at [`std/task.she:250`](https://github.com/jeromew21/she/blob/main/std/task.she#L250)_

### `SyncMutex::with[T, R]`

```she
fn SyncMutex::with[T, R](m: SyncMutex[T], f: fn(T) R) R
```

_Defined at [`std/task.she:258`](https://github.com/jeromew21/she/blob/main/std/task.she#L258)_

### `SyncMutex::update[T]`

```she
fn SyncMutex::update[T](m: SyncMutex[T], f: fn(T) T)
```

_Defined at [`std/task.she:265`](https://github.com/jeromew21/she/blob/main/std/task.she#L265)_

### `SyncMutex::get[T]`

```she
fn SyncMutex::get[T](m: SyncMutex[T]) T
```

_Defined at [`std/task.she:271`](https://github.com/jeromew21/she/blob/main/std/task.she#L271)_

### `SyncMutex::set[T]`

```she
fn SyncMutex::set[T](m: SyncMutex[T], val: T)
```

_Defined at [`std/task.she:278`](https://github.com/jeromew21/she/blob/main/std/task.she#L278)_

### `AtomicInt::new`

```she
fn AtomicInt::new(val: Int) AtomicInt
```

_Defined at [`std/task.she:288`](https://github.com/jeromew21/she/blob/main/std/task.she#L288)_

### `AtomicInt::get`

```she
fn AtomicInt::get(a: AtomicInt) Int
```

_Defined at [`std/task.she:293`](https://github.com/jeromew21/she/blob/main/std/task.she#L293)_

### `AtomicInt::set`

```she
fn AtomicInt::set(a: AtomicInt, val: Int)
```

_Defined at [`std/task.she:297`](https://github.com/jeromew21/she/blob/main/std/task.she#L297)_

### `AtomicInt::add`

```she
fn AtomicInt::add(a: AtomicInt, delta: Int) Int
```

_Defined at [`std/task.she:301`](https://github.com/jeromew21/she/blob/main/std/task.she#L301)_

### `AtomicInt::sub`

```she
fn AtomicInt::sub(a: AtomicInt, delta: Int) Int
```

_Defined at [`std/task.she:305`](https://github.com/jeromew21/she/blob/main/std/task.she#L305)_

### `AtomicInt::cas`

```she
fn AtomicInt::cas(a: AtomicInt, expected: Int, desired: Int) Bool
```

_Defined at [`std/task.she:309`](https://github.com/jeromew21/she/blob/main/std/task.she#L309)_
