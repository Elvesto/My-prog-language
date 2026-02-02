#include "stack.h"

#include <malloc.h>
#include <stdlib.h>

StackError StackInit(Stack* stack, long long capacity) {
    if (stack == NULL) {
        return PTR_ERROR;
    }

    if (capacity < 0) {
        return SIZE_ERROR;
    }

    stack->data = (TypeElement*)calloc((size_t)capacity, sizeof(TypeElement));
    if (stack->data == NULL) {
        return PTR_ERROR;
    }
    
    stack->capacity = capacity;
    stack->size = 0;

    return STACK_OK;
}

StackError StackPush(Stack* stack, TypeElement value) {

    long long index = stack->size;
    if (index >= stack->capacity) {
        StackRealloc(stack, RESIZE);
    }

    stack->data[stack->size++] = value;
    
    return STACK_OK;
}

TypeElement StackPop(Stack* stack, StackError* error) {
    
    TypeElement temp = {};

    temp = (stack->data)[--stack->size];
    stack->data[stack->size] = NULL;

    if (stack->size < stack->capacity / 4) {
        if (StackRealloc(stack, 1 / RESIZE) != 0) {
            if (error)
                *error = PTR_ERROR;
            return {};
        }
    }
    return temp;
}

StackError StackDestroy(Stack* stack) {
    if (stack == NULL) {
        return PTR_ERROR;
    }
    
    free(stack->data);
    stack->data = NULL;
    stack->capacity = -1;
    stack->size = -1;

    return STACK_OK;
}

const char* errorToString(StackError error) {
    switch (error) {
        case STACK_OK: return "NO PROBLEMS";
        case SIZE_ERROR: return "SIZE_ERROR";
        case PTR_ERROR: return "PTR_ERROR";
        case SEG_ERROR: return "SEG_ERROR";
        case GET_POIZON: return "TRY GETTING POIZON";
        default: return "RAZRAB DAUN V STEKE";
    }
}

//FIXME Одна функция StackRealloc
StackError StackRealloc(Stack* stack, float factor) {

    TypeElement* temp = (TypeElement*)realloc(stack->data, (unsigned long long)((double)stack->capacity * factor * sizeof(TypeElement)));
    if (temp == NULL) {
        return PTR_ERROR;
    }
    stack->data = temp;
    stack->capacity = (long long)((double)stack->capacity * factor);

    return STACK_OK;
}