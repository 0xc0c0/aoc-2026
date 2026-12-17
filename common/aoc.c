#include "aoc.h"

#include <errno.h>
#include <inttypes.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *aoc_read_file(const char *path, size_t *len)
{
    FILE *f = fopen(path, "rb");
    if (f == NULL) {
        return NULL;
    }

    /* Grow-as-we-read rather than seek-to-end, so pipes work too. */
    char *buf = NULL;
    size_t cap = 0;
    size_t used = 0;
    for (;;) {
        if (used + 1 >= cap) { /* always keep one byte spare for the NUL */
            size_t new_cap = cap ? cap * 2 : 4096;
            char *grown = realloc(buf, new_cap);
            if (grown == NULL) {
                int saved = errno;
                free(buf);
                fclose(f);
                errno = saved;
                return NULL;
            }
            buf = grown;
            cap = new_cap;
        }
        size_t got = fread(buf + used, 1, cap - used - 1, f);
        if (got == 0) {
            break;
        }
        used += got;
    }

    if (ferror(f)) {
        int saved = errno;
        free(buf);
        fclose(f);
        errno = saved;
        return NULL;
    }
    fclose(f);

    buf[used] = '\0';
    if (len != NULL) {
        *len = used;
    }
    return buf;
}

void aoc_print_answer(int day, int part, int64_t answer)
{
    printf("Day %d Part %d Answer: %" PRId64 "\n", day, part, answer);
}

void aoc_debug(const char *fmt, ...)
{
    static int enabled = -1;
    if (enabled < 0) {
        const char *level = getenv("LOGLEVEL");
        enabled = level != NULL && strcmp(level, "DEBUG") == 0;
    }
    if (!enabled) {
        return;
    }

    va_list args;
    va_start(args, fmt);
    fputs("DEBUG: ", stderr);
    vfprintf(stderr, fmt, args);
    fputc('\n', stderr);
    va_end(args);
}
