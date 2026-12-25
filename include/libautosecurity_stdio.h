#ifndef LIBAUTOSECURITY_STDIO_H
#define LIBAUTOSECURITY_STDIO_H

#include <stdio.h>

#define LIBAUTOSECURITY_EXIT_FAILURE 50
#define LIBAUTOSECURITY_EXIT_SUCCESS 0	

#define LIBAUTOSECURITY_ARRAY_SIZE(arr) ( sizeof(arr) / sizeof( (arr)[0]) )

FILE* s_fopen(const char *filename,const char *mode);
void s_fclose(FILE *file);
size_t s_fread(void *ptr, size_t size, size_t nel, FILE *stream) ;
size_t s_fwrite(const void *ptr, size_t size, size_t nel, FILE *stream);

#endif