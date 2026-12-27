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

_Defined at [`std/sqlite.she:124`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L124)_

### `SqliteDb::prepare`

```she
fn SqliteDb::prepare(db: SqliteDb, sql: String) SqliteStmt ! Error
```

_Defined at [`std/sqlite.she:148`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L148)_

### `SqliteDb::query`

```she
fn SqliteDb::query(db: SqliteDb, sql: String) [Map[String, String]] ! Error
```

_Defined at [`std/sqlite.she:169`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L169)_

### `SqliteDb::last_insert_rowid`

```she
fn SqliteDb::last_insert_rowid(db: SqliteDb) Int
```

_Defined at [`std/sqlite.she:186`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L186)_

### `SqliteDb::changes`

```she
fn SqliteDb::changes(db: SqliteDb) Int
```

_Defined at [`std/sqlite.she:193`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L193)_

### `SqliteDb::close`

```she
fn SqliteDb::close(db: SqliteDb)
```

_Defined at [`std/sqlite.she:200`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L200)_

### `SqliteStmt::bind_int`

```she
fn SqliteStmt::bind_int(st: SqliteStmt, idx: Int, val: Int) ! Error
```

_Defined at [`std/sqlite.she:212`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L212)_

### `SqliteStmt::bind_double`

```she
fn SqliteStmt::bind_double(st: SqliteStmt, idx: Int, val: Double) ! Error
```

_Defined at [`std/sqlite.she:222`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L222)_

### `SqliteStmt::bind_text`

```she
fn SqliteStmt::bind_text(st: SqliteStmt, idx: Int, val: String) ! Error
```

_Defined at [`std/sqlite.she:232`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L232)_

### `SqliteStmt::bind_null`

```she
fn SqliteStmt::bind_null(st: SqliteStmt, idx: Int) ! Error
```

_Defined at [`std/sqlite.she:246`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L246)_

### `SqliteStmt::step`

```she
fn SqliteStmt::step(st: SqliteStmt) Bool ! Error
```

_Defined at [`std/sqlite.she:256`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L256)_

### `SqliteStmt::reset`

```she
fn SqliteStmt::reset(st: SqliteStmt)
```

_Defined at [`std/sqlite.she:268`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L268)_

### `SqliteStmt::col_count`

```she
fn SqliteStmt::col_count(st: SqliteStmt) Int
```

_Defined at [`std/sqlite.she:276`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L276)_

### `SqliteStmt::col_name`

```she
fn SqliteStmt::col_name(st: SqliteStmt, col: Int) String
```

_Defined at [`std/sqlite.she:283`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L283)_

### `SqliteStmt::col_is_null`

```she
fn SqliteStmt::col_is_null(st: SqliteStmt, col: Int) Bool
```

_Defined at [`std/sqlite.she:290`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L290)_

### `SqliteStmt::col_int`

```she
fn SqliteStmt::col_int(st: SqliteStmt, col: Int) Int
```

_Defined at [`std/sqlite.she:297`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L297)_

### `SqliteStmt::col_double`

```she
fn SqliteStmt::col_double(st: SqliteStmt, col: Int) Double
```

_Defined at [`std/sqlite.she:304`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L304)_

### `SqliteStmt::col_text`

```she
fn SqliteStmt::col_text(st: SqliteStmt, col: Int) String
```

_Defined at [`std/sqlite.she:311`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L311)_

### `SqliteStmt::finalize`

```she
fn SqliteStmt::finalize(st: SqliteStmt)
```

_Defined at [`std/sqlite.she:321`](https://github.com/jeromew21/she/blob/main/std/sqlite.she#L321)_
