#include "ast.h"

#include <stdio.h>

#include "tree.h"
#include "fileWork.h"

static const char* TypeNodeToStr(NodeType type);

const char* TypeNodeToStr(NodeType type) {
    switch (type) {
        case TOKEN_NUM:    return "NUMBER";
        case TOKEN_IDENTIFIER: return "IDENTIFIER";
        case TOKEN_ADD:    return "ADD (+)";
        case TOKEN_SUB:    return "SUB (-)";
        case TOKEN_MUL:    return "MUL (*)";
        case TOKEN_DIV:    return "DIV (/)";
        case TOKEN_VAR:    return "VAR (GOAL)";
        case TOKEN_EQUAL:  return "ASSIGN (=)";
        case TOKEN_IF:     return "IF (WISH)";
        case TOKEN_WHILE:  return "WHILE (UNTIL)";
        case TOKEN_SCOPE:  return "";
        case TOKEN_BRANCH: return "BRANCH";
        case TOKEN_FUNC:   return "RITUAL";
        case TOKEN_CALL:   return "CALL";
        case TOKEN_PRINT:  return "SAY";
        case TOKEN_RETURN: return "RESULT";
        default:           return "UNKNOWN";
    }
}

void PrintAST(Node* node, int recursiveLevel, FileObj astFile) {
    if (node == NULL) return;
    for (int i = 0; i < recursiveLevel - 1; i++) {
        fprintf(astFile.file, "   ");
    }
    fprintf(astFile.file, "%s", TypeNodeToStr(node->data));
    
    if (node->data == TOKEN_NUM) {
        fprintf(astFile.file, " %lg\n", node->value.typeNum);
    } else if (node->data == TOKEN_IDENTIFIER || node->data == TOKEN_FUNC) {
        fprintf(astFile.file, " %s\n", node->value.varName);
    } else {
        fprintf(astFile.file, "\n");
    }

    PrintAST(node->left, recursiveLevel + 1, astFile);
    PrintAST(node->right, recursiveLevel, astFile);
}