/* Unit tests for this day, run against the worked examples from the puzzle.
 *
 *   test.txt   the example input from the puzzle text
 *   test2.txt  a second example, for days where part 2 gives a new one
 */
#include "aoc.h"
#include "solution.h"
#include "unity.h"

#include <stdlib.h>

#define EXAMPLE(name) AOC_DAY_DIR "/" name

static char *text;     /* raw example text */
static puzzle_t *data; /* the same, parsed */

/* Load and parse an example file, replacing whatever is currently loaded. */
static void use_example(const char *path)
{
    free_data(data);
    free(text);
    data = NULL;

    text = aoc_read_file(path, NULL);
    TEST_ASSERT_NOT_NULL_MESSAGE(text, path);
    data = parse_data(text);
    TEST_ASSERT_NOT_NULL_MESSAGE(data, "parse_data returned NULL");
}

/* Unity calls setUp before and tearDown after every test. tearDown still runs
 * when an assertion fails, so nothing leaks on a failing test. */
void setUp(void)
{
    use_example(EXAMPLE("test.txt"));
}

void tearDown(void)
{
    free_data(data);
    free(text);
    data = NULL;
    text = NULL;
}

static void test_parse_input(void)
{
    TEST_IGNORE_MESSAGE("TODO: assert on the shape of the parsed example");
    TEST_ASSERT_EQUAL_size_t(0, data->count);
}

static void test_part1(void)
{
    TEST_IGNORE_MESSAGE("TODO: fill in the example's part 1 answer");
    TEST_ASSERT_EQUAL_INT64(0, get_part1_solution(data));
}

static void test_part2(void)
{
    TEST_IGNORE_MESSAGE("TODO: fill in the example's part 2 answer");
    /* use_example(EXAMPLE("test2.txt")); */
    TEST_ASSERT_EQUAL_INT64(0, get_part2_solution(data));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_parse_input);
    RUN_TEST(test_part1);
    RUN_TEST(test_part2);
    return UNITY_END();
}
