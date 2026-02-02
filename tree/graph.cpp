#include "graph.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "tree.h"

static const char* PATH_GRAPH = "./graphs/graph.gv";
// FIXME - naming
static int CreateNode(const Node* const node, FILE* graphFile);
static const char* DataToStr(NodeType data);
static const char* ValueToStr(const Node* node);

int GraphCreate(const Node* const tree, const char* dotName, int graphNumber) {
    assert(tree);
    assert(dotName);

    FILE* dotFile = fopen(dotName, "w");
    if (dotFile == NULL) {
        fprintf(stderr, "Graph not created\n");
        return -1; // FIXME уёбищная обработка ошибок
    }

    fprintf(dotFile, "digraph gh {\n");
    fprintf(dotFile, "graph [rankdir=TB];\n");
    
    CreateNode(tree, dotFile);

    fprintf(dotFile, "\n}\n");

    fclose(dotFile);

    char dotCompileStr[SIZE_STR_COMPILE_COMMAND] = {};
    snprintf(dotCompileStr, SIZE_STR_COMPILE_COMMAND, "dot -Tsvg %s -o images/graph%d.svg", dotName, graphNumber);

    system(dotCompileStr);

    return 0;
}

int TreeDump(Node* tree, FileObj dump) {
    if (tree == NULL) {
        fprintf(stderr, "NULLPTR was passed to the TreeDump\n");
        return -1;
    }

    static int counter = 1;

    fprintf(dump.file, "<pre>\n");

    fprintf(dump.file, "<h3> THREE DUMP №%d </h3>\n", counter);

    fprintf(dump.file, "THREE [%p]\n", tree);

    if (GraphCreate(tree, PATH_GRAPH, counter) != 0) {
        return NOT_OK;
    }

    fprintf(dump.file, "<img src=images/graph%d.svg>\n", counter);
    counter++;

    return OK;
}

// FIXME - static func
int CreateNode(const Node* const node, FILE* graphFile) {
    assert(node);
    assert(graphFile);
    static int counter = 1;
// FIXME - answer for edges
    const char* tempStr = ValueToStr(node);
    fprintf(graphFile, "\tnode%d [label=\"%s\\n value=%s \\n ", counter, DataToStr(node->data), tempStr);
    counter++;
    int temp = counter;
    fprintf(graphFile, "left = %p\\n right = %p\"];\n", node->left, node->right);
    if (node->left) {
        fprintf(graphFile, "\tnode%d -> node%d [color=red];\n", temp-1, counter);
        CreateNode(node->left, graphFile);
    }
    if (node->right) {
        fprintf(graphFile, "\tnode%d -> node%d [color=red];\n", temp-1, counter);
        CreateNode(node->right, graphFile);
    }

    return 0;
}

const char* DataToStr(NodeType data) {
    switch (data) {
        case TOKEN_VAR: return "VAR";
        case TOKEN_NUM: return "NUM";
        case TOKEN_ADD: return "ADD";
        case TOKEN_SUB: return "SUB";
        case TOKEN_MUL: return "MUL";
        case TOKEN_DIV: return "DIV";
        case TOKEN_FUNC: return "FUNC";
        case TOKEN_EQUAL: return "EQUAL";
        case TOKEN_IDENTIFIER: return "ID";
        case TOKEN_COMPARE_EQUAL: return "COMPEQ";
        case TOKEN_IF: return "IF";
        case TOKEN_WHILE: return "WHILE";
        case TOKEN_ELSE: return "ELSE";
        case TOKEN_PRINT: return "PRINT";
        case TOKEN_CALL: return "CALL";
        case TOKEN_RETURN: return "RET";
        case TOKEN_SCOPE: return "SCOPE";
        default: return "ERROR";
    }
}

const char* ValueToStr(const Node* node) {
    switch (node->data) {
        case TOKEN_IDENTIFIER: 
            return node->value.varName;
        case TOKEN_NUM: {
            char* temp = (char*)calloc(START_SIZE_ARRAY, sizeof(char));
            snprintf(temp, START_SIZE_ARRAY, "%lf", node->value.typeNum);
            return temp;
        }
        case TOKEN_FUNC: return node->value.varName;
        default: return NULL;
    }
    return NULL;
}