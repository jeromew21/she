# 10. Concurrency and Parallelism

`std/task.she` provides two complementary concurrency models:

1. **Cooperative stackful fibers** (`Scope`, `Task[T]`, `Channel[T]`, `Mutex[T]`) multiplexed onto an event loop backed by non-blocking `poll` / `WSAPoll` I/O.
2. **Preemptive OS threads** (`Thread`, `SyncMutex[T]`, `AtomicInt`) for CPU-bound multi-core parallelism.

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

- `Channel::new[T]()` creates a typed message-passing channel. `ch.send(v)` enqueues a value, `ch.close()` signals completion, and `ch.recv()` returns `?T` (`null` once closed and drained).
- `Mutex::new(initial)` protects a value of type `T` across fibers via `.get()`, `.set(v)`, `.with(fn(v: T) R)`, and `.update(fn(v: T) T)`.

```she
import "std/task.she";

fn main() {
    ch := Channel::new[Int]();
    total := Mutex::new(0);

    Scope::run(fn(s: Scope) {
        s.spawn(fn() {
            for i in 1..6 {
                ch.send(i * 10);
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

Standard networking modules (`std/http.she`, `std/ws.she`, `std/net.she`, `std/pulse.she`) integrate with the fiber scheduler so blocking reads and writes yield cooperatively to other fibers.

### Example: Simple `wget`-Style HTTP GET (`std/http.she`)

```she
import "std/http.she";
import "std/fs.she";
import "std/os.she";
import "std/fmt.she";

fn main() {
    args := Os::args();
    url := "https://example.com";
    out_path := "index.html";
    if args.length() >= 2 { url = args[1]; }
    if args.length() >= 3 { out_path = args[2]; }

    res := Http::get(url);
    if res.error != "" {
        Fmt::printf("GET %s failed: %s\n", url, res.error);
        exit(1);
    }
    Fmt::printf("HTTP %d (%d bytes) -> %s\n", res.status, res.body.length(), out_path);
    Fs::write_file(out_path, res.body) catch err {
        Fmt::printf("Failed to write %s: %s\n", out_path, err.message());
        exit(1);
    };
}
```

## 10.3 OS Threads, `SyncMutex[T]`, and `AtomicInt`

For CPU-bound workloads that benefit from multiple hardware cores:

- `Thread::spawn(fn() { ... })` starts an OS thread and returns a `Thread` handle (joined via `t.join()`).
- `Thread::parallel_for(count, num_threads, fn(start: Int, end: Int) { ... })` partitions `[0, count)` across `num_threads` OS threads and waits for all chunks to complete.
- `SyncMutex::new(val)` provides OS-level mutual exclusion (`with`, `get`, `set`) safe across OS threads.
- `AtomicInt::new(val)` provides lock-free atomic integer operations (`get`, `set`, `add`).

```she
import "std/task.she";

fn main() {
    sum := AtomicInt::new(0);
    Thread::parallel_for(1000, 4, fn(start: Int, end: Int) {
        local := 0;
        for i in start..end {
            local += i;
        }
        sum.add(local);
    });
    println(sum.get()); // 499500
}
```

---

Previous: [Chapter 9 — Memory Model, References, and Slices](09-memory-references-and-slices.md) | Next: [Chapter 11 — Metaprogramming, Attributes, and Reflection](11-metaprogramming-and-reflection.md)
