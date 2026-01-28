#ifndef THREE_H_
#define THREE_H_

#include <stdio.h>
#include <stdint.h>

#include "tools.h"

enum TypeNode {
    TOKEN_UNKNOWN = 0,
    TOKEN_ADD = 1,
    TOKEN_SUB = 2,
    TOKEN_MUL = 3,
    TOKEN_DIV = 4,
    TOKEN_POW = 5,
    TOKEN_FUNC = 6,
    TOKEN_EQUAL = 7,
    TOKEN_END_STR = 8,
    TOKEN_IDENTIFIER = 9,
    TOKEN_NUM = 10,
    TOKEN_LPAR = 11,
    TOKEN_RPAR = 12,
    TOKEN_COMPARE_EQUAL = 13,
    TOKEN_LBRACE = 14,
    TOKEN_RBRACE = 15,
    TOKEN_IF = 16,
    TOKEN_WHILE = 17,
    TOKEN_ELSE = 18,
    TOKEN_PRINT = 19,
    TOKEN_INPUT = 20,
    TOKEN_VAR = 21,
    TOKEN_CALL = 22,
    TOKEN_RETURN = 23,
    TOKEN_BRANCH = 24,
    TOKEN_SCOPE = 25,
};

union ValueType {
    double typeNum;
    //TypeOperation typeOp;
    char* varName;
};

typedef TypeNode NodeType;

const int COUNT_START_ELEMENT = 1;
const int START_SIZE_ARRAY = 32;

enum TreeError {
    OK,
    ALLOCATION_ERROR,
    NOT_OK
};

struct Node {
    Node* parent;
    NodeType data;
    ValueType value;
    Node* left;
    Node* right;
};
// FIXME Field with FILE* dump_file
// typedef Node Tree;
struct Tree {
    Node* root;
    uint64_t size;
};

TreeError TreeInit(Tree* tree, NodeType value);

TreeError TreeDestroy(Tree* tree);

TreeError UploadTree(Tree* tree, FILE* stream);

//TreeError NodeInsert(Node* root, NodeType value);

TreeError NodesDestroy(Node* node);

Node* NewNode(NodeType value);

int Definition(Node* node);

Node* Search(Node* node, TypeNode target);

void Compare(Node* node1, Node* node2);

//void ParseType(Node* node, const char* idx);

Node* NewNodePro(NodeType NodeType, ValueType value, Node* left, Node* right);

void CopyNode(Node* node1, Node* node2);

void FreeNode(Node* node);

#endif // THREE_H_