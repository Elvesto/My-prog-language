#ifndef THREE_H_
#define THREE_H_

#include <stdio.h>
#include <stdint.h>

#include "tools.h"

enum TypeNode {
    OP_UNKNOWN = 0,
    OP_ADD = 1,
    OP_SUB = 2,
    OP_MUL = 3,
    OP_DIV = 4,
    OP_POW = 5,
    OP_FUNC = 6,
    OP_EQUAL = 7,
    END_STR = 8,
    IDENTIFIER = 9,
    NUM = 10,
    LPAR = 11,
    RPAR = 12,
    COMPARE_EQUAL = 13,
    LBRACE = 14,
    RBRACE = 15,
    OP_IF = 16,
    OP_WHILE = 17,
    OP_ELSE = 18,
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