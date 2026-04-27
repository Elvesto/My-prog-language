#ifndef VECTOR_H_
#define VECTOR_H_

#include <stdint.h>

#include "tree.h"

typedef Node* Value_t;
typedef int64_t IndexType;

struct Vector {
    Value_t* arr;
    IndexType size;
    IndexType capacity;
};

enum VectorErrors {
    GOOD = 1,
    INVALID_POINTER = 2,
    ALLOCATION_FAILED = 3,
    OUT_OF_MEMORY = 4
};

VectorErrors VectorInit(Vector* vector);

VectorErrors VectorPush(Vector* vector, Value_t value);

Value_t VectorAt(Vector* vector, IndexType idx, VectorErrors* err);

VectorErrors VectorSetAt(Vector* vector, IndexType idx, Value_t value);

VectorErrors VectorResize(Vector* vector, IndexType newCap);

VectorErrors VectorDestroy(Vector* vector);


#endif // VECTOR_H_