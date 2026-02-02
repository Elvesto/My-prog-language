#include "fileWork.h"

FileObj OpenFile(const char* name, const char* mode) {
    FileObj fileObject = {};
    fileObject.file = fopen(name, mode);
    if (fileObject.file == NULL) {
        fileObject.name = NULL;
        return fileObject;
    }
    fileObject.name = name;
    
    return fileObject;
}

void CloseFile(FileObj file) {
    if (file.file == NULL) return;
    
    fclose(file.file);
    file.name = NULL;

    return;
}