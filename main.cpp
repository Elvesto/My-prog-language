#include <stdio.h>

#include <malloc.h>

#include "fileWork.h"
#include "vector.h"
#include "tokenizator.h"
#include "parser.h"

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

    Parser parser = {vector.arr, 0, vector.size};

    Node* root = ParseProgram(&parser);

    printf("------------AST------------\n");

    NodesDestroy(root);

    FREE(vector.arr);

    printf("\n\nCommit?\n\n");
    return 0;
}