#ifndef COMPILATOR_H_
#define COMPILATOR_H_

#include "tree.h"
#include "stack.h"

void Preparation(Node* root, FileObj asmFile);

int TreeToAsm(Node* root, Stack* stack, FILE* file);

#endif // COMPILATOR_H_