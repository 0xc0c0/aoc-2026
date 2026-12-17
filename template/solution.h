#ifndef SOLUTION_H
#define SOLUTION_H

#include <stddef.h>
#include <stdint.h>

/* The puzzle input in whatever shape makes the solving easy.
 * Reshape this freely for each day. */
typedef struct {
    size_t count;
} puzzle_t;

/* Parse the raw input text. Returns NULL on failure; free with free_data(). */
puzzle_t *parse_data(const char *text);
void free_data(puzzle_t *data);

int64_t get_part1_solution(const puzzle_t *data);
int64_t get_part2_solution(const puzzle_t *data);

#endif /* SOLUTION_H */
