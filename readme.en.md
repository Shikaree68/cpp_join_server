<p align="center"><sub><a href="readme.md">Русский</a> · <b>English</b></sub></p>

# cpp_join_server

[![CI](https://github.com/Shikaree68/cpp_join_server/actions/workflows/ci.yml/badge.svg)](https://github.com/Shikaree68/cpp_join_server/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)

An asynchronous TCP server built with **C++20** and **Boost.Asio** for working
with key–value tables and set operations.

## Features

- Asynchronous handling of multiple TCP connections on a single `io_context`.
- Multiple named tables, each mapping `id → string`.
- Table intersection and symmetric difference.
- Thread-safe database access via `std::mutex`.
- Simple line-oriented text protocol: one command per line.

## Commands

| Command | Purpose |
| :--- | :--- |
| `CREATE <table>` | Create a table |
| `INSERT <table> <id> <name>` | Insert or replace a row with key `id` |
| `TRUNCATE <table>` | Clear a table |
| `INTERSECTION <t1> <t2>` | Intersection of two tables by key |
| `SYMMETRIC_DIFFERENCE <t1> <t2>` | Symmetric difference of two tables |

`id` is an integer, `name` is a single word without spaces.

### Response format

- `CREATE` — `Table <name> added.` or `Table <name> already exists.`
- `INSERT` — `OK.` or `No such table: <name>.`
- `TRUNCATE` — `Table <name> truncated.` or `Table <name> does not exist.`
- `INTERSECTION` — lines `id,name1,name2`, then `OK`.
- `SYMMETRIC_DIFFERENCE` — lines `id|name1|name2|` (missing side is empty),
  then `OK`.
- Errors: `ERR unknown command`, `ERR invalid arguments`,
  `ERR no such table: <name>`.

## Build

Requires a C++20 compiler, CMake 3.22+ and Boost (Asio, System).

```bash
sudo apt install build-essential cmake libboost-all-dev

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

## Run

```bash
./build/cpp_join_server 8000
```

Example session:

```text
$ nc localhost 8000
CREATE A
Table A added.
CREATE B
Table B added.
INSERT A 1 apple
OK.
INSERT A 2 orange
OK.
INSERT B 1 green
OK.
INSERT B 3 pineapple
OK.
INTERSECTION A B
1,apple,green
OK
SYMMETRIC_DIFFERENCE A B
2|orange|\t|
3|\t|pineapple|
OK
```

Here `\t` is a tab character in the empty cell.

## Tests

The integration test starts the built server on a free port, connects over TCP
and checks every command, including two simultaneous connections:

```bash
python3 tests/integration_test.py build/cpp_join_server
```

It uses only the Python standard library and runs in CI after the build.

## Project layout

```text
main.cpp              — entry point, port parsing
server.h              — acceptor and session creation
database/database.*   — tables and set operations
database/session.*    — command reading and response writing
```

## License

MIT. See [LICENSE](LICENSE) for details.
