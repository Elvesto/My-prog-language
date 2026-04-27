#ifndef TOOLS_H_
#define TOOLS_H_

#include <stdint.h>

#include "fileWork.h"

#define FREE(a) do { \
    free(a); a = NULL; \
} while (0)

uint64_t SizeofFile(FILE* file);

char* BufCreate(FileObj source);

#endif // TOOLS_H_