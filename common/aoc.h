/* Shared helpers for every day: file loading, answer printing, debug logging. */
#ifndef AOC_H
#define AOC_H

#include <stddef.h>
#include <stdint.h>

/* The Makefile defines these per day. The fallbacks only exist so that the
 * editor's IntelliSense, which does not see the Makefile's -D flags, is happy. */
#ifndef AOC_DAY
#define AOC_DAY 0
#endif
#ifndef AOC_DAY_DIR
#define AOC_DAY_DIR "."
#endif

/* Read a whole file into a malloc'd, NUL-terminated buffer the caller frees.
 * If len is not NULL it receives the number of bytes read (excluding the NUL).
 * Returns NULL with errno set on failure. */
char *aoc_read_file(const char *path, size_t *len);

/* Print "Day <day> Part <part> Answer: <answer>". */
void aoc_print_answer(int day, int part, int64_t answer);

/* printf-style debug line on stderr, shown only when LOGLEVEL=DEBUG is set in
 * the environment:  LOGLEVEL=DEBUG make run DAY=1 */
void aoc_debug(const char *fmt, ...) __attribute__((format(printf, 1, 2)));

#endif /* AOC_H */
