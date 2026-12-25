# `std/log.she`

std/log.she - High-throughput async logger inspired by `spdlog`

Supports background worker thread batching, bounded queues with overflow policies,
colored console sinks, rotating file sinks, custom sinks, and flush-on-level triggers.

```she
import "std/log.she";
```

## Types

### `LogLevel` (Enum)

Severity level for log filtering and auto-flush triggers.

```she
LogLevel :: enum {
    Trace = 0,
    Debug = 1,
    Info = 2,
    Warn = 3,
    Error = 4,
    Critical = 5,
    Off = 6,
}
```

_Defined at [`std/log.she:54`](https://github.com/jeromew21/she/blob/main/std/log.she#L54)_

### `AsyncOverflowPolicy` (Enum)

Queue overflow behavior when the async queue reaches `max_queue`.

```she
AsyncOverflowPolicy :: enum {
    Block = 0,
    DropOldest = 1,
    DropNewest = 2,
}
```

_Defined at [`std/log.she:65`](https://github.com/jeromew21/she/blob/main/std/log.she#L65)_

### `LogRecord` (Struct)

A single structured log event passed through the async queue.

```she
LogRecord :: struct {
    level: LogLevel,
    logger_name: String,
    msg: String,
    timestamp_ms: Int,
}
```

_Defined at [`std/log.she:72`](https://github.com/jeromew21/she/blob/main/std/log.she#L72)_

### `LogSink` (Struct)

Output destination for formatted log records.

```she
LogSink :: struct {
    kind: Int, // 0 = stdout, 1 = stderr, 2 = file, 3 = rotating_file, 4 = custom
    color: Bool,
    path: String,
    max_bytes: Int,
    max_files: Int,
    custom_cb: ?fn(LogRecord),
}
```

_Defined at [`std/log.she:80`](https://github.com/jeromew21/she/blob/main/std/log.she#L80)_

### `Logger` (Struct)

Asynchronous logger backed by a dedicated OS worker thread and batched sink I/O.

```she
import "std/log.she";

log := Logger::async("app", 4096);
log.add_sink(LogSink::stdout(true));
log.add_sink(LogSink::rotating_file("logs/app.log", 1048576, 3));
log.info("server started");
log.shutdown();
```

```she
Logger :: struct {
    name: String,
    min_level: AtomicInt,
    flush_level: AtomicInt,
    max_queue: Int,
    overflow: AsyncOverflowPolicy,
    queue_mtx: SyncMutex[[LogRecord]],
    sinks_mtx: SyncMutex[[LogSink]],
    dropped: AtomicInt,
    enqueued_seq: AtomicInt,
    flushed_seq: AtomicInt,
    closed: AtomicInt,
    worker: ?Thread,
}
```

_Defined at [`std/log.she:100`](https://github.com/jeromew21/she/blob/main/std/log.she#L100)_

### `Log` (Struct)

Namespace for the global default async logger (`Log::info`, `Log::flush`, `Log::shutdown`).

```she
Log :: struct {}
```

_Defined at [`std/log.she:521`](https://github.com/jeromew21/she/blob/main/std/log.she#L521)_

## Functions

### `LogLevel::to_string`

Converts a `LogLevel` to its uppercase label (`"INFO"`, `"WARN"`, etc.).

```she
fn LogLevel::to_string(lvl: LogLevel) String
```

_Defined at [`std/log.she:118`](https://github.com/jeromew21/she/blob/main/std/log.she#L118)_

### `LogLevel::to_int`

Converts a `LogLevel` to its numeric rank (`0..6`).

```she
fn LogLevel::to_int(lvl: LogLevel) Int
```

_Defined at [`std/log.she:131`](https://github.com/jeromew21/she/blob/main/std/log.she#L131)_

### `LogLevel::parse`

Parses a case-insensitive level string (`"trace"`, `"debug"`, `"info"`, `"warn"`, `"error"`, `"critical"`, `"off"`).

```she
fn LogLevel::parse(s: String) LogLevel
```

_Defined at [`std/log.she:144`](https://github.com/jeromew21/she/blob/main/std/log.she#L144)_

### `LogSink::stdout`

Creates a stdout console sink (`color = true` enables ANSI level colors).

```she
fn LogSink::stdout(color: Bool) LogSink
```

_Defined at [`std/log.she:174`](https://github.com/jeromew21/she/blob/main/std/log.she#L174)_

### `LogSink::stderr`

Creates a stderr console sink (`color = true` enables ANSI level colors).

```she
fn LogSink::stderr(color: Bool) LogSink
```

_Defined at [`std/log.she:187`](https://github.com/jeromew21/she/blob/main/std/log.she#L187)_

### `LogSink::file`

Creates an append-only file sink at `path` (creating parent directories if needed).

```she
fn LogSink::file(path: String) LogSink
```

_Defined at [`std/log.she:200`](https://github.com/jeromew21/she/blob/main/std/log.she#L200)_

### `LogSink::rotating_file`

Creates a size-based rotating file sink (`path` -> `path.1` .. `path.<max_files>`).

```she
fn LogSink::rotating_file(path: String, max_bytes: Int, max_files: Int) LogSink
```

_Defined at [`std/log.she:217`](https://github.com/jeromew21/she/blob/main/std/log.she#L217)_

### `LogSink::custom`

Creates a custom sink that invokes `cb(record)` on the background logger thread.

```she
fn LogSink::custom(cb: fn(LogRecord)) LogSink
```

_Defined at [`std/log.she:238`](https://github.com/jeromew21/she/blob/main/std/log.she#L238)_

### `LogRecord::format`

Formats a `LogRecord` as `[YYYY-MM-DDTHH:MM:SS.mmmZ] [LEVEL] [logger] message`.

```she
fn LogRecord::format(rec: LogRecord, colored: Bool) String
```

_Defined at [`std/log.she:253`](https://github.com/jeromew21/she/blob/main/std/log.she#L253)_

### `Logger::with_policy`

Creates an async `Logger` with `name`, bounded `max_queue` capacity, and overflow `policy`.
Starts a dedicated background worker thread immediately.

```she
fn Logger::with_policy(name: String, max_queue: Int, policy: AsyncOverflowPolicy) Logger
```

_Defined at [`std/log.she:371`](https://github.com/jeromew21/she/blob/main/std/log.she#L371)_

### `Logger::async`

Creates an async `Logger` with `DropOldest` overflow policy (non-blocking).

```she
fn Logger::async(name: String, max_queue: Int) Logger
```

_Defined at [`std/log.she:398`](https://github.com/jeromew21/she/blob/main/std/log.she#L398)_

### `Logger::stdout_color`

Creates a standard async `Logger` with a colored stdout sink and 8,192-record queue.

```she
fn Logger::stdout_color(name: String) Logger
```

_Defined at [`std/log.she:403`](https://github.com/jeromew21/she/blob/main/std/log.she#L403)_

### `Logger::add_sink`

Adds an output `LogSink` to `l`.

```she
fn Logger::add_sink(l: Logger, sink: LogSink)
```

_Defined at [`std/log.she:410`](https://github.com/jeromew21/she/blob/main/std/log.she#L410)_

### `Logger::set_level`

Sets the minimum `LogLevel` emitted by `l`.

```she
fn Logger::set_level(l: Logger, lvl: LogLevel)
```

_Defined at [`std/log.she:418`](https://github.com/jeromew21/she/blob/main/std/log.she#L418)_

### `Logger::flush_on`

Sets the auto-flush threshold level (default: `LogLevel::Error`).

```she
fn Logger::flush_on(l: Logger, lvl: LogLevel)
```

_Defined at [`std/log.she:423`](https://github.com/jeromew21/she/blob/main/std/log.she#L423)_

### `Logger::dropped_count`

Returns the number of records dropped due to queue overflow.

```she
fn Logger::dropped_count(l: Logger) Int
```

_Defined at [`std/log.she:428`](https://github.com/jeromew21/she/blob/main/std/log.she#L428)_

### `Logger::flush`

Blocks until all records enqueued so far have been written to all sinks.

```she
fn Logger::flush(l: Logger)
```

_Defined at [`std/log.she:433`](https://github.com/jeromew21/she/blob/main/std/log.she#L433)_

### `Logger::shutdown`

Flushes all pending log records, stops the background worker thread, and joins it.

```she
fn Logger::shutdown(l: Logger)
```

_Defined at [`std/log.she:444`](https://github.com/jeromew21/she/blob/main/std/log.she#L444)_

### `Logger::log`

Enqueues a log message at `lvl` asynchronously (returns immediately unless `Block` policy is full).

```she
fn Logger::log(l: Logger, lvl: LogLevel, msg: String)
```

_Defined at [`std/log.she:458`](https://github.com/jeromew21/she/blob/main/std/log.she#L458)_

### `Logger::trace`

```she
fn Logger::trace(l: Logger, msg: String)
```

_Defined at [`std/log.she:511`](https://github.com/jeromew21/she/blob/main/std/log.she#L511)_

### `Logger::debug`

```she
fn Logger::debug(l: Logger, msg: String)
```

_Defined at [`std/log.she:512`](https://github.com/jeromew21/she/blob/main/std/log.she#L512)_

### `Logger::info`

```she
fn Logger::info(l: Logger, msg: String)
```

_Defined at [`std/log.she:513`](https://github.com/jeromew21/she/blob/main/std/log.she#L513)_

### `Logger::warn`

```she
fn Logger::warn(l: Logger, msg: String)
```

_Defined at [`std/log.she:514`](https://github.com/jeromew21/she/blob/main/std/log.she#L514)_

### `Logger::error`

```she
fn Logger::error(l: Logger, msg: String)
```

_Defined at [`std/log.she:515`](https://github.com/jeromew21/she/blob/main/std/log.she#L515)_

### `Logger::critical`

```she
fn Logger::critical(l: Logger, msg: String)
```

_Defined at [`std/log.she:516`](https://github.com/jeromew21/she/blob/main/std/log.she#L516)_

### `Log::default`

Returns the global default async `Logger` (lazy-initialized with colored stdout).

```she
fn Log::default() Logger
```

_Defined at [`std/log.she:537`](https://github.com/jeromew21/she/blob/main/std/log.she#L537)_

### `Log::set_level`

Sets the minimum level on the global default logger.

```she
fn Log::set_level(lvl: LogLevel)
```

_Defined at [`std/log.she:542`](https://github.com/jeromew21/she/blob/main/std/log.she#L542)_

### `Log::trace`

```she
fn Log::trace(msg: String)
```

_Defined at [`std/log.she:543`](https://github.com/jeromew21/she/blob/main/std/log.she#L543)_

### `Log::debug`

```she
fn Log::debug(msg: String)
```

_Defined at [`std/log.she:544`](https://github.com/jeromew21/she/blob/main/std/log.she#L544)_

### `Log::info`

```she
fn Log::info(msg: String)
```

_Defined at [`std/log.she:545`](https://github.com/jeromew21/she/blob/main/std/log.she#L545)_

### `Log::warn`

```she
fn Log::warn(msg: String)
```

_Defined at [`std/log.she:546`](https://github.com/jeromew21/she/blob/main/std/log.she#L546)_

### `Log::error`

```she
fn Log::error(msg: String)
```

_Defined at [`std/log.she:547`](https://github.com/jeromew21/she/blob/main/std/log.she#L547)_

### `Log::critical`

```she
fn Log::critical(msg: String)
```

_Defined at [`std/log.she:548`](https://github.com/jeromew21/she/blob/main/std/log.she#L548)_

### `Log::flush`

```she
fn Log::flush()
```

_Defined at [`std/log.she:549`](https://github.com/jeromew21/she/blob/main/std/log.she#L549)_

### `Log::shutdown`

```she
fn Log::shutdown()
```

_Defined at [`std/log.she:550`](https://github.com/jeromew21/she/blob/main/std/log.she#L550)_
