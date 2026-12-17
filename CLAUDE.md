# Advent of Code 2026 (C)

## How to help here

The owner is solving these puzzles themselves, as C practice. Unless explicitly
asked otherwise:

- **Do not write or rewrite puzzle solutions** (`dayNN/solution.c`, the parsing,
  the algorithm). Do not volunteer the algorithm or the answer.
- **Review when asked**: correctness bugs, memory safety, undefined behaviour,
  C idiom, and test coverage. Point at the line and explain the problem; let
  the owner make the fix.
- When asked for a hint, give the smallest nudge that unblocks, not the solution.
- Build tooling, the `common/` helpers, the template, and editor config are fair
  game to edit directly.

## Commands

- `make test DAY=n` - build and run one day's unit tests (`n`, `0n` or `day0n`)
- `make test` - all days plus `common/`
- `make run DAY=n` - run against `dayNN/input.txt`
- `make new DAY=n` - create a day from `template/`
- `BUILD=release` for `-O2` without sanitizers; `V=1` for full compiler commands
- CI (`.github/workflows/tests.yml`) runs each day as its own job with
  `CFLAGS=-Werror`; reproduce locally with `make test DAY=n CFLAGS=-Werror`

## Conventions

- C17 with `-D_POSIX_C_SOURCE=200809L`; warnings: `-Wall -Wextra -Wpedantic
  -Wshadow -Wconversion -Wformat=2 -Wstrict-prototypes -Wmissing-prototypes`.
  Code should compile without warnings.
- Debug builds run under ASan + UBSan; a sanitizer report is a real bug.
- Tests use Unity (`vendor/unity/`, v2.7.0, do not edit). Each test file has its
  own `main()` listing tests with `RUN_TEST`; a new test must be added there.
- `dayNN/main.c` holds `main()`; `solution.c` holds the logic so the tests can
  link it. Extra `.c` files in a day directory are linked automatically.
- `input.txt` is git-ignored (the repo is public; inputs must not be published).
  Do not commit puzzle inputs or copy puzzle text into the repo.
