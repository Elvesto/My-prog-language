#include <stdio.h>

#include <malloc.h>

#include "fileWork.h"
#include "vector.h"
#include "tokenizator.h"
#include "parser.h"
#include "ast.h"
#include "graph.h"
#include "compilator.h"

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

    FileObj dumpTree = {.name = "fileDump.html", .file = fopen("fileDump.html", "w+")};

    Node* root = ParseProgram(&parser);

    FileObj asmFile = {.name = "result.asm", .file = fopen("result.asm", "w+")};

    Preparation(root, asmFile);

    for (int i = 0; i < parser.idx; i++) {
        if (parser.data[i]->data == TOKEN_IDENTIFIER) {
            FREE(parser.data[i]->value.varName);
        }
        if (parser.data[i]->right && (parser.data[i]->right->data == TOKEN_BRANCH || parser.data[i]->right->data == TOKEN_SCOPE || parser.data[i]->right->data == TOKEN_CALL)) {
            FreeNode(parser.data[i]->right);
        }
        FreeNode(parser.data[i]);
    }

    VectorDestroy(&vector);

    // printf("------------AST------------\n");

    // PrintAST(root, 0, astFile);

    // TreeDump(root, dumpTree);

    CloseFile(sourceCode);
    CloseFile(astFile);
    CloseFile(dumpTree);
    CloseFile(asmFile);

    //NodesDestroy(root);

    printf("\n\nCommit?\n\n");
    return 0;
}