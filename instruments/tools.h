#ifndef TOOLS_H_
#define TOOLS_H_

#include <stdint.h>

#include "fileWork.h"

#define FREE(a) do { \
    free(a); a = NULL; \
} while (0)

#define DEBUG_LOG(msg) \
    printf("[DEBUG] [%s:%d] в функции %s(): %s\n", __FILE__, __LINE__, __func__, msg)

#define SIZE_ARR(a) sizeof(a) / sizeof(a[0])

uint64_t SizeofFile(FILE* file);

char* BufCreate(FileObj source);

#endif // TOOLS_H_