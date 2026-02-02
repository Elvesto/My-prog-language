#include "nameTable.h"

#include <malloc.h>
#include <assert.h>
#include <stdint.h>

#include "tools.h"

int NameTableInit(NameTable* arr, uint64_t capacity) {
    assert(arr);
    assert(capacity > 0);

    arr->data = (Name*)calloc(capacity, sizeof(Name));
    arr->capacity = capacity;
    arr->size = 0;
    
    assert(arr->data);

    return 0;
}

int NameTablePush(NameTable* arr, Name value) {
    if (arr->size == arr->capacity - 1) {
        arr = NameTableRealloc(arr);
    }
    arr->data[arr->size++] = value;
    return 0;
}

NameTable* NameTableRealloc(NameTable* arr) {
    assert(arr);

    return NameTableNewCap(arr, arr->capacity * 2);
}

NameTable* NameTableNewCap(NameTable* arr, uint64_t newCap) {
    assert(arr);
    assert(newCap > arr->capacity);
    
    arr->capacity = newCap;

    Name* temp = (Name*)realloc(arr->data, arr->capacity * sizeof(Name));
    if (!temp) {
        NameTableDestroy(arr);
        fprintf(stderr, "PIZDEC\n");
        return NULL;
    }
    arr->data = temp;

    assert(arr->data);

    return arr;
}

int NameTableDestroy(NameTable* arr) {
    assert(arr);

    for (uint64_t i = 0; i < arr->size; i++) {
        FREE(arr->data[i].name);
    }

    free(arr->data);
    arr->capacity = 0;
    arr->size = 0;

    return 0;
}