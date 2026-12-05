# cpp_join_server

[![CI](https://github.com/Shikaree68/cpp_join_server/actions/workflows/ci.yml/badge.svg)](https://github.com/Shikaree68/cpp_join_server/actions/workflows/ci.yml)


Асинхронный сервер с операциями над множествами.

## Работа:
При запуске нужно указать порт, в конфиге он "8000".
Создать табилцу можно командой CREATE <table>.
Вставить в таблиц можно INSERT <table> <id> <name>.
Получить пересечение таблиц INTERSECTION <table> <table>.
Получить симметричную разность SYMMETRIC_DIFFERENCE <table> <table>.

## Примеры:

CREATE A
Table A added.
INSERT A 1 "APPLE"
OK.
CREATE B 
Table B added.
INSERT B 1 "GREEN"
OK.
INSERT A 2 "ORANGE"
OK.
INTERSECTION A B
1,"APPLE","GREEN"
OK
SYMMETRIC_DIFFERENCE A B
2|"ORANGE"|     |
OK
INSERT B 3 "PINEAPPLE"
OK.
SYMMETRIC_DIFFERENCE A B
2|"ORANGE"|     |
3|      |"PINEAPPLE"|
OK