#ifndef STACK_H_
#define STACK_H_

#include <stdio.h>

#include "nameTable.h"

#define STACK_DUMP(stack, error) stackDump(stack, __FILE__, __FUNCTION__, __LINE__, error);

typedef NameTable* TypeElement;

const float RESIZE = 2.0;

typedef struct {
    TypeElement* data;
    long long size;
    long long capacity;
} Stack;

enum StackError{
    STACK_OK = 0,
    SIZE_ERROR = 1,
    PTR_ERROR = 2,
    SEG_ERROR = 3,
    GET_POIZON = 4
};

StackError StackInit(Stack* stack, long long capacity);

StackError StackPush(Stack* stack, TypeElement value);

TypeElement StackPop(Stack* stack, StackError* error = NULL);

StackError StackDestroy(Stack* stack);

const char* errorToString(StackError error);

StackError StackRealloc(Stack* stack, float factor);



#endif // STACK_H_