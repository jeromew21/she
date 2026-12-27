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

_Defined at [`std/sqlite.she:94`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L94)_

### `SqliteDb::exec`

```she
fn SqliteDb::exec(db: SqliteDb, sql: String) ! Error
```

_Defined at [`std/sqlite.she:114`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L114)_

### `SqliteDb::prepare`

```she
fn SqliteDb::prepare(db: SqliteDb, sql: String) SqliteStmt ! Error
```

_Defined at [`std/sqlite.she:135`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L135)_

### `SqliteDb::query`

```she
fn SqliteDb::query(db: SqliteDb, sql: String) [Map[String, String]] ! Error
```

_Defined at [`std/sqlite.she:153`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L153)_

### `SqliteDb::last_insert_rowid`

```she
fn SqliteDb::last_insert_rowid(db: SqliteDb) Int
```

_Defined at [`std/sqlite.she:170`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L170)_

### `SqliteDb::changes`

```she
fn SqliteDb::changes(db: SqliteDb) Int
```

_Defined at [`std/sqlite.she:177`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L177)_

### `SqliteDb::close`

```she
fn SqliteDb::close(db: SqliteDb)
```

_Defined at [`std/sqlite.she:184`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L184)_

### `SqliteStmt::bind_int`

```she
fn SqliteStmt::bind_int(st: SqliteStmt, idx: Int, val: Int) ! Error
```

_Defined at [`std/sqlite.she:196`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L196)_

### `SqliteStmt::bind_double`

```she
fn SqliteStmt::bind_double(st: SqliteStmt, idx: Int, val: Double) ! Error
```

_Defined at [`std/sqlite.she:206`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L206)_

### `SqliteStmt::bind_text`

```she
fn SqliteStmt::bind_text(st: SqliteStmt, idx: Int, val: String) ! Error
```

_Defined at [`std/sqlite.she:216`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L216)_

### `SqliteStmt::bind_null`

```she
fn SqliteStmt::bind_null(st: SqliteStmt, idx: Int) ! Error
```

_Defined at [`std/sqlite.she:230`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L230)_

### `SqliteStmt::step`

```she
fn SqliteStmt::step(st: SqliteStmt) Bool ! Error
```

_Defined at [`std/sqlite.she:240`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L240)_

### `SqliteStmt::reset`

```she
fn SqliteStmt::reset(st: SqliteStmt)
```

_Defined at [`std/sqlite.she:252`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L252)_

### `SqliteStmt::col_count`

```she
fn SqliteStmt::col_count(st: SqliteStmt) Int
```

_Defined at [`std/sqlite.she:260`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L260)_

### `SqliteStmt::col_name`

```she
fn SqliteStmt::col_name(st: SqliteStmt, col: Int) String
```

_Defined at [`std/sqlite.she:267`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L267)_

### `SqliteStmt::col_is_null`

```she
fn SqliteStmt::col_is_null(st: SqliteStmt, col: Int) Bool
```

_Defined at [`std/sqlite.she:274`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L274)_

### `SqliteStmt::col_int`

```she
fn SqliteStmt::col_int(st: SqliteStmt, col: Int) Int
```

_Defined at [`std/sqlite.she:281`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L281)_

### `SqliteStmt::col_double`

```she
fn SqliteStmt::col_double(st: SqliteStmt, col: Int) Double
```

_Defined at [`std/sqlite.she:288`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L288)_

### `SqliteStmt::col_text`

```she
fn SqliteStmt::col_text(st: SqliteStmt, col: Int) String
```

_Defined at [`std/sqlite.she:295`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L295)_

### `SqliteStmt::finalize`

```she
fn SqliteStmt::finalize(st: SqliteStmt)
```

_Defined at [`std/sqlite.she:305`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L305)_
