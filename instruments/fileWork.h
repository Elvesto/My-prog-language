#ifndef FILE_WORK_H_
#define FILE_WORK_H_

#include <stdio.h>

struct FileObj {
    const char* name;
    FILE* file;
};

FileObj OpenFile(const char* name, const char* mode); 

void CloseFile(FileObj file);

#endif // FILE_WORK_H_