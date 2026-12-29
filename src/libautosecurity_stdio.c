#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <errno.h>
#include "../include/errno_data.h"

#define LIBAUTOSECURITY_EXIT_FAILURE 50
#define LIBAUTOSECURITY_EXIT_SUCCESS 0	

#define LIBAUTOSECURITY_ARRAY_SIZE(arr) ( sizeof(arr) / sizeof( (arr)[0]) )

void libautosecurity_internal_default_error_handle(const char *func) {
	perror(func);
	printf("libautosecurity: %s\n",errno_info[errno]);
	exit(LIBAUTOSECURITY_EXIT_FAILURE);
}

FILE* s_fopen(const char *filename,const char *mode) {
	errno = 0;
	FILE *file = fopen(filename,mode);
	if (file == NULL) {
		libautosecurity_internal_default_error_handle("fopen");
	}
	return file;
}

void s_fclose(FILE *file) {
	if (file == NULL) {
		printf("libautosecurity [ERROR]: Invalid file stream\n");
		exit(LIBAUTOSECURITY_EXIT_FAILURE);
	}
	if ( (fclose(file)) != 0 ) {
		libautosecurity_internal_default_error_handle("fclose");
	}
}

size_t s_fread(void *ptr, size_t size, size_t nel, FILE *stream) {
	if (ptr == NULL || stream == NULL) {
		printf("libautosecurity [ERROR]: Invalid data pointer or file stream\n");
		exit(LIBAUTOSECURITY_EXIT_FAILURE);
	}
	clearerr(stream);
	errno = 0;
	size_t returned = fread(ptr,size,nel,stream);
	if (feof(stream) != 0) {
		printf("libautosecurity [WARNING]: EOF reached!\n");
	}
	if ( ferror(stream) != 0) {
		perror("fread");
		exit(LIBAUTOSECURITY_EXIT_FAILURE);
	}
	if (returned < sizeof(ptr)) {
		printf("libautosecurity [ERROR]: fread() returned less than bytes expected\n");
		exit(LIBAUTOSECURITY_EXIT_FAILURE);
	}
	return returned;
}

size_t s_fwrite(const void *ptr, size_t size, size_t nel, FILE *stream) {
	errno = 0;
	size_t returned = fwrite(ptr,size,nel,stream);
	if (ptr == NULL || stream == NULL) {
		printf("libautosecurity [ERROR]: Invalid data pointer or file stream\n");
		exit(LIBAUTOSECURITY_EXIT_FAILURE);
	}
	if (size == 0 || nel == 0) {
		printf("libautosecurity [ERROR]: 0 size or number of element counts\n");
		exit(LIBAUTOSECURITY_EXIT_FAILURE);
	}
	if (returned < nel) {
		if (errno != 0) {
			perror("fwrite");
			printf("libautosecurity [ERROR]: %s\n", errno_info[errno]);
		} else {
			fprintf(stderr, "libautosecurity (fwrite) [ERROR]: short write. bytes: %zu elements: %zu \n",returned, nel);
		}
		exit(LIBAUTOSECURITY_EXIT_FAILURE);
	}
	return returned;
}