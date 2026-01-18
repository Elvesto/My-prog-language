#include "tools.h"

#include <sys/stat.h>
#include <assert.h>
#include <malloc.h>

uint64_t SizeofFile(FILE* file) {
    assert(file);

    struct stat info;
    if (fstat(fileno(file), &info) != 0) {
        fprintf(stderr, "Something went wrong:(\n");
        return 0;
    }

    return (uint64_t)info.st_size;
}

char* BufCreate(FileObj source) {
    uint64_t sizeFile = SizeofFile(source.file);

    char* buf = (char*)calloc(sizeFile + 1, sizeof(char));
    if (buf == NULL) {
        fprintf(stderr, "Something went wrong:(\n");
        return NULL;
    }

    fread(buf, sizeof(char), sizeFile, source.file);

    buf[sizeFile] = '\0';
    
    return buf;
}