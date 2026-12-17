# Advent of Code 2026

[![tests](https://github.com/0xc0c0/aoc-2026/actions/workflows/tests.yml/badge.svg)](https://github.com/0xc0c0/aoc-2026/actions/workflows/tests.yml)

My [Advent of Code 2026](https://adventofcode.com/2026) solutions, in C, with
unit tests for each day.

## Requirements

`gcc` and `make`. The test framework,
[Unity](https://github.com/ThrowTheSwitch/Unity) v2.7.0, is vendored in
`vendor/unity/`, so there is nothing to install.

## Usage

```sh
make new DAY=2      # create day02/ from template/
make test DAY=2     # build and run that day's unit tests
make run DAY=2      # run the solution against day02/input.txt
make test           # every day's tests
make help           # everything else
```

`DAY` accepts `2`, `02` or `day02`.

Puzzle inputs are personal and are not committed: after `make new`, paste yours
into `dayNN/input.txt`.

## Layout

```
Makefile            one build for every day
common/             aoc.h / aoc.c: file loading, answer printing, debug logging
vendor/unity/       the Unity test framework
template/           starting point copied by `make new`
dayNN/
    solution.h      the day's data type and function declarations
    solution.c      parse_data(), get_part1_solution(), get_part2_solution()
    main.c          reads input.txt, prints both answers
    test_solution.c Unity tests against the puzzle's worked examples
    test.txt        example input from the puzzle text
    test2.txt       second example, when part 2 has its own
    input.txt       personal puzzle input (git-ignored)
```

Each day builds two programs into `build/`: `solution` (from `main.c`) and
`test_solution` (from `test_solution.c`). Both link the day's `solution.c`,
plus any other `.c` file added to the day's directory.

## Build modes

The default `debug` build compiles with AddressSanitizer and
UndefinedBehaviorSanitizer, so out-of-bounds access, use-after-free, leaks and
integer overflow fail the tests with a stack trace instead of passing silently.

For a slow brute-force run, `make run DAY=2 BUILD=release` builds with `-O2` and
no sanitizers.

`LOGLEVEL=DEBUG make run DAY=2` turns on `aoc_debug()` output.

## VS Code

`.vscode/` has tasks and debugger configurations that act on the day whose file
is open: **Run Test Task** runs its tests, **Run Build Task** builds it, and
F5 debugs either the tests or the solution under gdb.

## CI

GitHub Actions runs the tests on every push to `main` and on pull requests.
Each day is its own job, so a run shows which days pass, and a failed
assertion, compiler warning or sanitizer report is annotated on the offending
line. CI compiles with `-Werror`; local builds only warn.
