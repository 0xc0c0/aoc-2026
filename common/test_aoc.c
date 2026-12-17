/* Unit tests for the shared helpers in aoc.c. */
#include "aoc.h"
#include "unity.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static char path[] = "/tmp/aoc_test_XXXXXX";
static char *text;

/* Create a temp file holding `bytes` and leave its name in `path`. */
static void write_temp(const char *bytes, size_t n)
{
    strcpy(path, "/tmp/aoc_test_XXXXXX");
    int fd = mkstemp(path);
    TEST_ASSERT_TRUE_MESSAGE(fd >= 0, "mkstemp failed");
    FILE *f = fdopen(fd, "wb");
    TEST_ASSERT_NOT_NULL(f);
    TEST_ASSERT_EQUAL_size_t(n, fwrite(bytes, 1, n, f));
    fclose(f);
}

void setUp(void)
{
    text = NULL;
    path[0] = '\0';
}

void tearDown(void)
{
    free(text);
    if (path[0] != '\0') {
        unlink(path);
    }
}

static void test_read_file_returns_contents_and_length(void)
{
    write_temp("12\n34\n", 6);

    size_t len = 0;
    text = aoc_read_file(path, &len);

    TEST_ASSERT_NOT_NULL(text);
    TEST_ASSERT_EQUAL_size_t(6, len);
    TEST_ASSERT_EQUAL_STRING("12\n34\n", text);
}

static void test_read_file_empty_file_gives_empty_string(void)
{
    write_temp("", 0);

    text = aoc_read_file(path, NULL);

    TEST_ASSERT_NOT_NULL(text);
    TEST_ASSERT_EQUAL_STRING("", text);
}

static void test_read_file_larger_than_first_buffer(void)
{
    enum { N = 10000 }; /* forces at least one realloc */
    char *big = malloc(N);
    TEST_ASSERT_NOT_NULL(big);
    memset(big, 'x', N);
    write_temp(big, N);
    free(big);

    size_t len = 0;
    text = aoc_read_file(path, &len);

    TEST_ASSERT_NOT_NULL(text);
    TEST_ASSERT_EQUAL_size_t(N, len);
    TEST_ASSERT_EQUAL_size_t(N, strlen(text));
    TEST_ASSERT_EQUAL_CHAR('x', text[N - 1]);
}

static void test_read_file_missing_file_returns_null(void)
{
    errno = 0;
    text = aoc_read_file("/nonexistent/aoc/input.txt", NULL);

    TEST_ASSERT_NULL(text);
    TEST_ASSERT_EQUAL_INT(ENOENT, errno);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_read_file_returns_contents_and_length);
    RUN_TEST(test_read_file_empty_file_gives_empty_string);
    RUN_TEST(test_read_file_larger_than_first_buffer);
    RUN_TEST(test_read_file_missing_file_returns_null);
    return UNITY_END();
}
