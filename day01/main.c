/* Runs the day's solution against input.txt (or the file named in argv[1]).
 * Kept apart from solution.c so the tests can link the solution without
 * dragging in a second main(). */
#include "aoc.h"
#include "solution.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    const char *path = argc > 1 ? argv[1] : AOC_DAY_DIR "/input.txt";

    char *text = aoc_read_file(path, NULL);
    if (text == NULL) {
        perror(path);
        return EXIT_FAILURE;
    }
    if (text[0] == '\0') {
        fprintf(stderr, "%s is empty - paste your puzzle input into it\n", path);
        free(text);
        return EXIT_FAILURE;
    }

    puzzle_t *data = parse_data(text);
    if (data == NULL) {
        fprintf(stderr, "could not parse %s\n", path);
        free(text);
        return EXIT_FAILURE;
    }

    aoc_print_answer(AOC_DAY, 1, get_part1_solution(data));
    aoc_print_answer(AOC_DAY, 2, get_part2_solution(data));

    free_data(data);
    free(text);
    return EXIT_SUCCESS;
}
