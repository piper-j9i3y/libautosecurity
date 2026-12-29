/* main.c
 * Probes libautosecurity with bad inputs. Adds no checks of its own.
 * Build: gcc main.c libautosecurity_stdio.o -o main
 * Run:   ./main <case>
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "include/libautosecurity_stdio.h"

#define TEST_FILE "probe.txt"

static void make_file(void)
{
    FILE *f = s_fopen(TEST_FILE, "w");
    s_fwrite("data\n", 1, 5, f);
    s_fclose(f);
}

int main(int argc, char **argv)
{
    FILE *f;
    char buf[16] = {0};
    size_t n;

    if (argc < 2) {
        printf("usage: %s <case>\n", argv[0]);
        printf("cases: null_filename null_mode empty_mode bad_mode "
               "missing_read null_fwrite_ptr null_fwrite_stream "
               "null_fread_ptr null_fread_stream null_fclose double_fclose "
               "use_after_close fwrite_overflow fread_overflow "
               "fopen_dir write_readonly\n");
        return 1;
    }

    if (strcmp(argv[1], "null_filename") == 0) {
        f = s_fopen(NULL, "w");
        printf("s_fopen(NULL, \"w\") returned %p\n", (void *)f);
    }
    else if (strcmp(argv[1], "null_mode") == 0) {
        f = s_fopen(TEST_FILE, NULL);
        printf("s_fopen(file, NULL) returned %p\n", (void *)f);
    }
    else if (strcmp(argv[1], "empty_mode") == 0) {
        f = s_fopen(TEST_FILE, "");
        printf("s_fopen(file, \"\") returned %p\n", (void *)f);
    }
    else if (strcmp(argv[1], "bad_mode") == 0) {
        f = s_fopen(TEST_FILE, "rw");
        printf("s_fopen(file, \"rw\") returned %p\n", (void *)f);
    }
    else if (strcmp(argv[1], "missing_read") == 0) {
        f = s_fopen("no_such_file.txt", "r");
        printf("s_fopen(missing, \"r\") returned %p (errno=%d)\n",
               (void *)f, errno);
    }
    else if (strcmp(argv[1], "null_fwrite_ptr") == 0) {
        make_file();
        f = s_fopen(TEST_FILE, "w");
        n = s_fwrite(NULL, 1, 4, f);
        printf("s_fwrite(NULL, 1, 4) returned %zu\n", n);
    }
    else if (strcmp(argv[1], "null_fwrite_stream") == 0) {
        n = s_fwrite("abcd", 1, 4, NULL);
        printf("s_fwrite(..., NULL) returned %zu\n", n);
    }
    else if (strcmp(argv[1], "null_fread_ptr") == 0) {
        make_file();
        f = s_fopen(TEST_FILE, "r");
        n = s_fread(NULL, 1, 4, f);
        printf("s_fread(NULL, 1, 4) returned %zu\n", n);
    }
    else if (strcmp(argv[1], "null_fread_stream") == 0) {
        n = s_fread(buf, 1, sizeof(buf), NULL);
        printf("s_fread(..., NULL) returned %zu\n", n);
    }
    else if (strcmp(argv[1], "null_fclose") == 0) {
        s_fclose(NULL);
        printf("s_fclose(NULL) returned normally\n");
    }
    else if (strcmp(argv[1], "double_fclose") == 0) {
        make_file();
        f = s_fopen(TEST_FILE, "r");
        s_fclose(f);
        s_fclose(f);
        printf("second s_fclose returned normally\n");
    }
    else if (strcmp(argv[1], "use_after_close") == 0) {
        make_file();
        f = s_fopen(TEST_FILE, "r");
        s_fclose(f);
        n = s_fread(buf, 1, sizeof(buf), f);
        printf("s_fread on closed handle returned %zu\n", n);
    }
    else if (strcmp(argv[1], "fwrite_overflow") == 0) {
        make_file();
        f = s_fopen(TEST_FILE, "w");
        n = s_fwrite("abc", 2, (size_t)-1 / 2 + 1, f);
        printf("overflowing s_fwrite returned %zu\n", n);
    }
    else if (strcmp(argv[1], "fread_overflow") == 0) {
        make_file();
        f = s_fopen(TEST_FILE, "r");
        n = s_fread(buf, 2, (size_t)-1 / 2 + 1, f);
        printf("overflowing s_fread returned %zu\n", n);
    }
    else if (strcmp(argv[1], "fopen_dir") == 0) {
        f = s_fopen(".", "w");
        printf("s_fopen(\".\", \"w\") returned %p\n", (void *)f);
    }
    else if (strcmp(argv[1], "write_readonly") == 0) {
        make_file();
        f = s_fopen(TEST_FILE, "r");
        n = s_fwrite("x", 1, 1, f);
        printf("s_fwrite on read-only handle returned %zu\n", n);
    }
    else {
        printf("unknown case: %s\n", argv[1]);
        return 1;
    }

    return 0;
}
