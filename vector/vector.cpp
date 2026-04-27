#include "vector.h"

#include <malloc.h>

#include "tools.h"

static const IndexType START_CAP = 32;

VectorErrors VectorInit(Vector* vector) {
    if (vector == NULL) {
        return INVALID_POINTER;
    }

    vector->arr = (Value_t*)calloc(START_CAP, sizeof(Value_t));
    if (vector->arr == NULL) {
        return ALLOCATION_FAILED;
    }
    vector->capacity = START_CAP;
    vector->size = 0;

    return GOOD;
}

VectorErrors VectorPush(Vector* vector, Value_t value) {
    if (vector == NULL) {
        return INVALID_POINTER;
    }

    if (vector->size == vector->capacity) {
        VectorErrors err = VectorResize(vector, vector->capacity * 2);
        if (err != GOOD) {
            return err;
        }
    }
    vector->arr[vector->size++] = value;

    return GOOD;
}

Value_t VectorAt(Vector* vector, IndexType idx, VectorErrors* err) {
    if (vector == NULL) {
        if (err != NULL) {
            *err = INVALID_POINTER;
        }
    }

    if (idx >= vector->capacity || idx < 0) {
        if (err != NULL) {
            *err = OUT_OF_MEMORY;
        }
    }

    return vector->arr[idx];   
}

VectorErrors VectorSetAt(Vector* vector, IndexType idx, Value_t value) {
    if (vector == NULL) {
        return INVALID_POINTER;
    }

    if (idx >= vector->capacity || idx < 0) {
        return OUT_OF_MEMORY;
    }

    vector->arr[idx] = value;

    return GOOD;
}

VectorErrors VectorResize(Vector* vector, IndexType newCap) {
    if (vector == NULL) {
        return INVALID_POINTER;
    }

    Value_t* temp = (Value_t*)realloc(vector->arr, (uint64_t)newCap*sizeof(Value_t));
    if (temp == NULL) {
        return ALLOCATION_FAILED;
    }
    vector->arr = temp;

    return GOOD;
}

VectorErrors VectorDestroy(Vector* vector) {
    if (vector == NULL) {
        return INVALID_POINTER;
    }

    for (int i = 0; i < vector->size; i++) {
        NodesDestroy(vector->arr[i]);
    }

    FREE(vector->arr);
    vector->capacity = -1;
    vector->size = -1;

    return GOOD;
}