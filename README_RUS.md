# `decimal` — decimal-арифметика на C

Учебный командный проект: реализация собственного типа `decimal` (без ошибок IEEE-754) и набора операций над ним в виде статической библиотеки на C (C11).


### Что внутри

- **Тип**: `decimal_t` как `int bits[4]` (96-битная мантисса + знак/scale).
- **Арифметика**: `decimal_add`, `decimal_sub`, `decimal_mul`, `decimal_div`.
- **Сравнения**: `decimal_is_less`, `decimal_is_less_or_equal`, `decimal_is_greater`, `decimal_is_greater_or_equal`, `decimal_is_equal`, `decimal_is_not_equal`.
- **Преобразования**: `decimal_from_int`, `decimal_from_float`, `decimal_to_int`, `decimal_to_float`.
- **Округления/прочее**: `decimal_floor`, `decimal_round`, `decimal_truncate`, `decimal_negate`.
- **Тесты**: unit-тесты на `Check`, отчёт покрытия через `gcov/lcov`.

### Быстрый старт

Сборка библиотеки:

```bash
make -C src
```

Запуск unit-тестов:

```bash
make -C src test
```

HTML-отчёт покрытия:

```bash
make -C src gcov_report
```

### Проект выполнен в команде:

- [Алёна](https://github.com/fairyofmiracle)
- [Валя](https://github.com/tbIprava)
- [Роман](https://github.com/HoshiBatista)
- [Андрей](quckbes)

> Сделано с терпением, ночными прогонами тестов и неизбежными спорами о том, где заканчивается `scale` и начинается здравый смысл.

