#include <stdio.h>

#include "fileWork.h"
#include "vector.h"
#include "tokenizator.h"

int main(const int argc, const char* argv[]) {
    FileObj sourceCode = {}, astFile = {};
    if (argc == 3) {
        sourceCode = OpenFile(argv[1], "r");
        if (sourceCode.file == NULL || sourceCode.name == NULL) {
            fprintf(stderr, "File Source Code not open\n");
            return -1;
        }
        astFile = OpenFile(argv[2], "w");
        if (astFile.file == NULL || astFile.name == NULL) {
            fprintf(stderr, "File AST Tree not open\n");
            return -1;
        }
    } else {
        fprintf(stderr, "Incrorrect input\n");
        return -1;
    }

    Vector vector = Tokenizator(sourceCode);

    VectorDestroy(&vector);

    printf("\n\nCommit?\n\n");
    return 0;
}