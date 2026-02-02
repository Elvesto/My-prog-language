#ifndef NAME_TABLE_H_
#define NAME_TABLE_H_

#include <stdint.h>

enum TypeName { FUNC, VAR };
struct Name {
    TypeName type;
    char* name;
    int address;
};

struct NameTable {
    Name* data;
    int freeAddressVar;
    int freeAddressFunc;
    uint64_t size;
    uint64_t capacity;
};

//TODO 
int NameTableInit(NameTable* arr, uint64_t capacity);

int NameTablePush(NameTable* arr, Name value);

NameTable* NameTableNewCap(NameTable* arr, uint64_t newSize);

NameTable* NameTableRealloc(NameTable* arr);

int NameTableDestroy(NameTable* arr);

#endif // NAME_TABLE_H_