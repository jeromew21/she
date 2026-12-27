# 10. Concurrency and Parallelism

`std/task.she` provides two complementary concurrency models:

1. **Cooperative stackful fibers** (`Scope`, `Task[T]`, `Channel[T]`, `Mutex[T]`) multiplexed onto an event loop backed by non-blocking `poll` / `WSAPoll` I/O.
2. **Preemptive OS threads** (`Thread`, `SyncMutex[T]`, `AtomicInt`, `AtomicBool`) for CPU-bound multi-core parallelism.

## 10.1 Structured Concurrency with Fibers (`Scope`, `Task[T]`)

Fibers are launched inside a `Scope::run(fn(s: Scope) { ... })` block. `Scope::run` does not return until every fiber spawned or forked within `s` has completed, preventing detached background tasks from outliving their lexical context.

- `s.spawn(fn() { ... })` launches a fire-and-forget fiber attached to `s`.
- `s.fork(fn() T { ... })` launches a fiber returning a `Task[T]` handle whose result is retrieved via `.join()`.
- `Task::sleep_ms(ms)` suspends only the current fiber, allowing other fibers to make progress.

```she
import "std/task.she";

fn main() {
    Scope::run(fn(s: Scope) {
        t1 := s.fork(fn() Int {
            Task::sleep_ms(20);
            return 20;
        });
        t2 := s.fork(fn() Int {
            Task::sleep_ms(10);
            return 22;
        });
        println(t1.join() + t2.join()); // 42
    });
}
```

## 10.2 Fiber Synchronization: `Channel[T]` and `Mutex[T]`

`Channel[T]` provides typed message passing between cooperative fibers:

- **Unbuffered (`Channel::new[T]()`)**: Synchronous rendezvous (`cap = 0`). `ch.send(v)` suspends the sending fiber until another fiber receives the value with `ch.recv()`. Because there is no buffer, a sender and receiver must run in separate fibers (e.g. two `s.spawn` tasks)—sending and receiving sequentially in the same fiber would deadlock.
- **Buffered (`Channel::buffered[T](cap)`)**: Bounded queue with capacity `cap` (at least `1`). `ch.send(v)` returns immediately as long as fewer than `cap` items are queued, and only suspends when the buffer is full (providing backpressure). This is useful for producer-consumer pipelines or decoupling bursty producers from consumers.
- **Receiving & Closing**: `ch.recv()` suspends until a value arrives or the channel is closed, returning `?T` (`null` once closed and drained). `ch.try_recv()` is non-blocking and returns `null` immediately if the channel is empty. `ch.close()` wakes all waiting senders and receivers; `ch.send(v)` returns `false` on a closed channel.

- `Mutex::new(initial)` protects a value of type `T` across fibers via `.get()`, `.set(v)`, `.with(fn(v: T) R)`, and `.update(fn(v: T) T)` (reentrant for the owning fiber).

```she
import "std/task.she";

fn main() {
    ch := Channel::buffered[Int](4);
    total := Mutex::new(0);

    Scope::run(fn(s: Scope) {
        s.spawn(fn() {
            for i in 1..6 {
                ch.send(i * 10); // buffers up to 4 items before yielding
            }
            ch.close();
        });

        s.spawn(fn() {
            while v := ch.recv() {
                total.update(fn(cur: Int) Int { return cur + v; });
            }
        });
    });

    println(total.get()); // 150
}
```

Standard networking modules (`std/http.she`, `std/ws.she`, `std/net.she`, `std/pulse.she`) integrate with the fiber scheduler so non-blocking socket connect, TLS, reads, and writes yield cooperatively to other fibers when run inside `Scope::run` (DNS resolution via `getaddrinfo` and `std/fs.she` file I/O remain synchronous).

### Example: Concurrent Multi-URL HTTP Fetcher (`std/http.she`)

```she
import "std/http.she";
import "std/task.she";
import "std/fmt.she";

FetchResult :: struct {
    url: String,
    status: Int,
    bytes: Int,
    err: String,
}

fn main() {
    urls := [
        "https://example.com",
        "https://httpbin.org/status/200",
    ];

    Scope::run(fn(s: Scope) {
        tasks: [Task[FetchResult]] = [];
        for url in urls {
            u := url;
            tasks.append(s.fork(fn() FetchResult {
                res := Http::get(u) catch err {
                    return { .url = u, .status = 0, .bytes = 0, .err = err.message() };
                };
                return { .url = u, .status = res.status, .bytes = res.body.length(), .err = "" };
            }));
        }

        for t in tasks {
            r := t.join();
            if r.err != "" {
                Fmt::printf("GET %s failed: %s\n", r.url, r.err);
            } else {
                Fmt::printf("GET %s -> HTTP %d (%d bytes)\n", r.url, r.status, r.bytes);
            }
        }
    });
}
```

## 10.3 OS Threads, `SyncMutex[T]`, `AtomicInt`, and `AtomicBool`

For CPU-bound workloads that benefit from multiple hardware cores:

- `Thread::spawn(fn() { ... })` starts an OS thread and returns a `Thread` handle (joined via `t.join()`).
- `Thread::parallel_for(count, num_threads, fn(start: Int, end: Int) { ... })` partitions `[0, count)` across `num_threads` OS threads and waits for all chunks to complete.
- `SyncMutex::new(val)` provides OS-level mutual exclusion (`with`, `get`, `set`, `update`) safe and reentrant across OS threads.
- `AtomicInt::new(val)` provides lock-free sequentially-consistent atomic integer operations (`get`, `set`, `add`, `sub`, `swap`, `cas`).
- `AtomicBool::new(val)` provides lock-free sequentially-consistent atomic boolean flags (`get`, `set`, `swap`, `cas`) for cancellation, shutdown, and one-shot signaling across OS threads.

```she
import "std/task.she";

fn main() {
    sum := AtomicInt::new(0);
    claimed := AtomicBool::new(false);

    Thread::parallel_for(1000, 4, fn(start: Int, end: Int) {
        local := 0;
        for i in start..end {
            local += i;
        }
        sum.add(local);
        if !claimed.swap(true) {
            // Exactly one worker observes `false -> true`
        }
    });
    println(sum.get());      // 499500
    println(claimed.get());  // true
}
```

---

Previous: [Chapter 9 — Memory Model, References, and Slices](09-memory-references-and-slices.md) | Next: [Chapter 11 — Metaprogramming, Attributes, and Reflection](11-metaprogramming-and-reflection.md)
