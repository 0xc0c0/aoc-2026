#include "solution.h"

#include "aoc.h"

#include <stdlib.h>

puzzle_t *parse_data(const char *text)
{
    (void)text; /* TODO: parse */

    puzzle_t *data = calloc(1, sizeof *data);
    if (data == NULL) {
        return NULL;
    }
    return data;
}

void free_data(puzzle_t *data)
{
    if (data == NULL) {
        return;
    }
    free(data);
}

int64_t get_part1_solution(const puzzle_t *data)
{
    (void)data; /* TODO: part 1 */
    return 0;
}

int64_t get_part2_solution(const puzzle_t *data)
{
    (void)data; /* TODO: part 2 */
    return 0;
}
