<p align="center"><sub><b>Русский</b> · <a href="readme.en.md">English</a></sub></p>

# cpp_join_server

[![CI](https://github.com/Shikaree68/cpp_join_server/actions/workflows/ci.yml/badge.svg)](https://github.com/Shikaree68/cpp_join_server/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)

Асинхронный TCP-сервер на **C++20** и **Boost.Asio** для работы с таблицами
«ключ — значение» и операциями над множествами.

## Возможности

- Асинхронная обработка нескольких TCP-подключений на одном `io_context`.
- Несколько именованных таблиц, у каждой — отображение `id → строка`.
- Пересечение и симметрическая разность таблиц.
- Потокобезопасный доступ к базе через `std::mutex`.
- Линейный текстовый протокол: одна команда — одна строка.

## Команды

| Команда | Назначение |
| :--- | :--- |
| `CREATE <table>` | Создать таблицу |
| `INSERT <table> <id> <name>` | Вставить или заменить строку с ключом `id` |
| `TRUNCATE <table>` | Очистить таблицу |
| `INTERSECTION <t1> <t2>` | Пересечение таблиц по ключам |
| `SYMMETRIC_DIFFERENCE <t1> <t2>` | Симметрическая разность таблиц |

`id` — целое число, `name` — одно слово без пробелов.

### Формат ответов

- `CREATE` — `Table <name> added.` или `Table <name> already exists.`
- `INSERT` — `OK.` или `No such table: <name>.`
- `TRUNCATE` — `Table <name> truncated.` или `Table <name> does not exist.`
- `INTERSECTION` — строки `id,name1,name2`, затем `OK`.
- `SYMMETRIC_DIFFERENCE` — строки `id|name1|name2|` (отсутствующая сторона
  пустая), затем `OK`.
- Ошибки: `ERR unknown command`, `ERR invalid arguments`,
  `ERR no such table: <name>`.

## Сборка

Нужны компилятор с поддержкой C++20, CMake 3.22+ и Boost (Asio, System).

```bash
sudo apt install build-essential cmake libboost-all-dev

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

## Запуск

```bash
./build/cpp_join_server 8000
```

Пример сессии:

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

`\t` здесь — символ табуляции в пустой ячейке.

## Тесты

Интеграционный тест поднимает собранный сервер на свободном порту, подключается
по TCP и проверяет все команды, включая работу с двумя соединениями сразу:

```bash
python3 tests/integration_test.py build/cpp_join_server
```

Тест не требует сторонних библиотек и запускается в CI после сборки.

## Структура

```text
main.cpp              — точка входа, парсинг порта
server.h              — acceptor и создание сессий
database/database.*   — таблицы и операции над ними
database/session.*    — чтение команд и отправка ответов
```

## Лицензия

MIT. Подробности — в файле [LICENSE](LICENSE).
