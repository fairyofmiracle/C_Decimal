# `decimal` — decimal arithmetic in C

A team educational project: an implementation of a custom `decimal` type (aimed at avoiding IEEE-754 floating-point rounding pitfalls) shipped as a static C library (C11), with a full set of core operations and unit tests.

Русская версия: [`README_RUS.md`](README_RUS.md)

### What’s included

- **Type**: `decimal_t` as `int bits[4]` (96-bit mantissa + sign/scale).
- **Arithmetic**: `decimal_add`, `decimal_sub`, `decimal_mul`, `decimal_div`.
- **Comparisons**: `decimal_is_less`, `decimal_is_less_or_equal`, `decimal_is_greater`, `decimal_is_greater_or_equal`, `decimal_is_equal`, `decimal_is_not_equal`.
- **Converters**: `decimal_from_int`, `decimal_from_float`, `decimal_to_int`, `decimal_to_float`.
- **Rounding/other**: `decimal_floor`, `decimal_round`, `decimal_truncate`, `decimal_negate`.
- **Tests**: unit tests with `Check`, coverage reports via `gcov/lcov`.

### Quick start

Build the library:

```bash
make -C src
```

Run unit tests:

```bash
make -C src test
```

Generate HTML coverage report:

```bash
make -C src gcov_report
```

### Team

Built by:

- [Alyona](https://github.com/fairyofmiracle)
- [Valya](https://github.com/tbIprava)
- [Roman](https://github.com/HoshiBatista)
- [Andrey](quckbes)

> Built with patience, late-night test runs, and the kind of debates that only a `decimal` bit layout can provoke.
