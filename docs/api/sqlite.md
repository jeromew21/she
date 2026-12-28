# `std/sqlite.she`

std/sqlite.she - Thin SQLite3 FFI bindings (link with `-lsqlite3`)

Quick start:

```she
import "std/sqlite.she";

// Build with: shec build app.she -o app -lsqlite3
db := try Sqlite::open(":memory:");
defer db.close();
try db.exec("CREATE TABLE users (id INTEGER PRIMARY KEY, name TEXT);");
try db.exec("INSERT INTO users (name) VALUES ('Ada'), ('Grace');");
rows := try db.query("SELECT id, name FROM users ORDER BY id;");
for row in rows {
    println(row.get("name") ?? "");
}
```

```she
import "std/sqlite.she";
```

## Types

### `Sqlite` (Struct)

Namespace for opening SQLite databases.

```she
Sqlite :: struct {}
```

_Defined at [`std/sqlite.she:71`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L71)_

### `SqliteDb` (Struct)

Open SQLite3 database connection.

```she
SqliteDb :: struct {
    handle: Ptr[u8],
    closed: Bool,
}
```

_Defined at [`std/sqlite.she:74`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L74)_

### `SqliteStmt` (Struct)

Prepared SQLite3 statement supporting typed parameter binding and row iteration.

```she
SqliteStmt :: struct {
    handle: Ptr[u8],
    db_handle: Ptr[u8],
    finalized: Bool,
}
```

_Defined at [`std/sqlite.she:80`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L80)_

## Functions

### `Sqlite::open`

```she
fn Sqlite::open(path: String) SqliteDb ! Error
```

_Defined at [`std/sqlite.she:101`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L101)_

### `SqliteDb::exec`

```she
fn SqliteDb::exec(db: SqliteDb, sql: String) ! Error
```

_Defined at [`std/sqlite.she:127`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L127)_

### `SqliteDb::prepare`

```she
fn SqliteDb::prepare(db: SqliteDb, sql: String) SqliteStmt ! Error
```

_Defined at [`std/sqlite.she:154`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L154)_

### `SqliteDb::query`

```she
fn SqliteDb::query(db: SqliteDb, sql: String) [Map[String, String]] ! Error
```

_Defined at [`std/sqlite.she:178`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L178)_

### `SqliteDb::last_insert_rowid`

```she
fn SqliteDb::last_insert_rowid(db: SqliteDb) Int
```

_Defined at [`std/sqlite.she:195`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L195)_

### `SqliteDb::changes`

```she
fn SqliteDb::changes(db: SqliteDb) Int
```

_Defined at [`std/sqlite.she:202`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L202)_

### `SqliteDb::close`

```she
fn SqliteDb::close(db: SqliteDb)
```

_Defined at [`std/sqlite.she:209`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L209)_

### `SqliteStmt::bind_int`

```she
fn SqliteStmt::bind_int(st: SqliteStmt, idx: Int, val: Int) ! Error
```

_Defined at [`std/sqlite.she:221`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L221)_

### `SqliteStmt::bind_double`

```she
fn SqliteStmt::bind_double(st: SqliteStmt, idx: Int, val: Double) ! Error
```

_Defined at [`std/sqlite.she:231`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L231)_

### `SqliteStmt::bind_text`

```she
fn SqliteStmt::bind_text(st: SqliteStmt, idx: Int, val: String) ! Error
```

_Defined at [`std/sqlite.she:241`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L241)_

### `SqliteStmt::bind_null`

```she
fn SqliteStmt::bind_null(st: SqliteStmt, idx: Int) ! Error
```

_Defined at [`std/sqlite.she:255`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L255)_

### `SqliteStmt::step`

```she
fn SqliteStmt::step(st: SqliteStmt) Bool ! Error
```

_Defined at [`std/sqlite.she:265`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L265)_

### `SqliteStmt::reset`

```she
fn SqliteStmt::reset(st: SqliteStmt)
```

_Defined at [`std/sqlite.she:277`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L277)_

### `SqliteStmt::col_count`

```she
fn SqliteStmt::col_count(st: SqliteStmt) Int
```

_Defined at [`std/sqlite.she:285`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L285)_

### `SqliteStmt::col_name`

```she
fn SqliteStmt::col_name(st: SqliteStmt, col: Int) String
```

_Defined at [`std/sqlite.she:292`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L292)_

### `SqliteStmt::col_is_null`

```she
fn SqliteStmt::col_is_null(st: SqliteStmt, col: Int) Bool
```

_Defined at [`std/sqlite.she:299`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L299)_

### `SqliteStmt::col_int`

```she
fn SqliteStmt::col_int(st: SqliteStmt, col: Int) Int
```

_Defined at [`std/sqlite.she:306`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L306)_

### `SqliteStmt::col_double`

```she
fn SqliteStmt::col_double(st: SqliteStmt, col: Int) Double
```

_Defined at [`std/sqlite.she:313`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L313)_

### `SqliteStmt::col_text`

```she
fn SqliteStmt::col_text(st: SqliteStmt, col: Int) String
```

_Defined at [`std/sqlite.she:320`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L320)_

### `SqliteStmt::finalize`

```she
fn SqliteStmt::finalize(st: SqliteStmt)
```

_Defined at [`std/sqlite.she:330`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L330)_
