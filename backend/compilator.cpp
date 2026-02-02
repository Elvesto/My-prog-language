#include "compilator.h"

#include <stdio.h>
#include <malloc.h>
#include <string.h>
#include <assert.h>

#include "tree.h"
#include "stack.h"
#include "nameTable.h"
#include "fileWork.h"

static int FindInTable(NameTable* table, char* target);
static int FindInStack(Stack* stack, char* target);
static int NumberFunc(Node* node, Stack* stack, FILE* f);
static int IdentifierFunc(Node* node, Stack* stack, FILE* f);
static int AddFunc(Node* node, Stack* stack, FILE* f);
static int SubFunc(Node* node, Stack* stack, FILE* f);
static int MulFunc(Node* node, Stack* stack, FILE* f);
static int DivFunc(Node* node, Stack* stack, FILE* f);
static int ScopeFunc(Node* node, Stack* stack, FILE* f);
static int VarFunc(Node* node, Stack* stack, FILE* f);
static int PrintFunc(Node* node, Stack* stack, FILE* f);
static int IfFunc(Node* node, Stack* stack, FILE* f);
static int WhileFunc(Node* node, Stack* stack, FILE* f);
static int FuncFunc(Node* node, Stack* stack, FILE* f);
static int CallFunc(Node* node, Stack* stack, FILE* f);


typedef int (*Event)(Node* node, Stack* stack, FILE* file);

struct Manager {
    TypeNode type;
    Event event;
};

static Manager power[]= {
    {.type = TOKEN_SCOPE, .event = ScopeFunc},
    {.type = TOKEN_NUM, .event = NumberFunc},
    {.type = TOKEN_IDENTIFIER, .event = IdentifierFunc},
    {.type = TOKEN_ADD, .event = AddFunc},
    {.type = TOKEN_SUB, .event = SubFunc},
    {.type = TOKEN_MUL, .event = MulFunc},
    {.type = TOKEN_DIV, .event = DivFunc},
    {.type = TOKEN_VAR, .event = VarFunc},
    {.type = TOKEN_PRINT, .event = PrintFunc},
    {.type = TOKEN_IF, .event = IfFunc},
    {.type = TOKEN_WHILE, .event = WhileFunc},
    {.type = TOKEN_FUNC, .event = FuncFunc},
    {.type = TOKEN_CALL, .event = CallFunc},
};

void Preparation(Node* root, FileObj asmFile) {
    if (root == NULL) { return; }

    Stack stackNameTable = {};
    StackInit(&stackNameTable, 128);
    NameTable* global = (NameTable*)calloc(1, sizeof(NameTable));
    NameTableInit(global, 128);
    StackPush(&stackNameTable, global);


    TreeToAsm(root, &stackNameTable, asmFile.file);

    StackPop(&stackNameTable);
    NameTableDestroy(global);
    FREE(global);
    StackDestroy(&stackNameTable);
}

int TreeToAsm(Node* node, Stack* stack, FILE* file) {
    if (node == NULL || stack == NULL || file == NULL) { return 0; }

    for (uint64_t i = 0; i < SIZE_ARR(power); i++) {
        if (node->data == power[i].type) {
            return power[i].event(node, stack, file);
        }
    }
    

    TreeToAsm(node->left, stack, file);
    TreeToAsm(node->right, stack, file);
    return 0;
}

int NumberFunc(Node* node, Stack* stack, FILE* f) {
    fprintf(f, "PUSH %g\n", node->value.typeNum);
    return 0;
}

int IdentifierFunc(Node* node, Stack* stack, FILE* f) {
    int adr = FindInStack(stack, node->value.varName);
    if (adr != -1)
        fprintf(f, "PUSH [%d]\n", adr);
    else {
        //Pizdec chto delat
    }
    return 0;
}

int AddFunc(Node* node, Stack* stack, FILE* f) {
    TreeToAsm(node->left, stack, f);
    TreeToAsm(node->right, stack, f);
    fprintf(f, "ADD\n");
    return 0;
}

int SubFunc(Node* node, Stack* stack, FILE* f) {
    TreeToAsm(node->left, stack, f);
    TreeToAsm(node->right, stack, f);
    fprintf(f, "SUB\n");
    return 0;
}

int MulFunc(Node* node, Stack* stack, FILE* f) {
    TreeToAsm(node->left, stack, f);
    TreeToAsm(node->right, stack, f);
    fprintf(f, "MUL\n");
    return 0;
}

int DivFunc(Node* node, Stack* stack, FILE* f) {
    TreeToAsm(node->left, stack, f);
    TreeToAsm(node->right, stack, f);
    fprintf(f, "DIV\n");
    return 0;
}

int ScopeFunc(Node* node, Stack* stack, FILE* f) {
    NameTable* local = (NameTable*)calloc(1, sizeof(NameTable));
    NameTableInit(local, 64);
    StackPush(stack, local);
    
    TreeToAsm(node->left, stack, f);
    TreeToAsm(node->right, stack, f);

    StackPop(stack);
    NameTableDestroy(local);
    FREE(local);

    return 0;
}

int FindInTable(NameTable* table, char* target) {
    if (!table || !target) {
        return -1;
    }
    for (uint64_t i = 0; i < table->size; i++) {
        if (strcmp(table->data[i].name, target) == 0) {
            return table->data[i].address;
        }
    }
    return -1;
}
int FindInStack(Stack* stack, char* target) {
    if (!stack || !target || stack->size == 0) {
        return -1;
    }
    for (int64_t i = stack->size - 1; i >= 0; i--) {
        NameTable* curr = stack->data[i];

        int res = FindInTable(curr, target);
        if (res != -1) {
            return res;
        }
    }

    printf("COMPILATION ERROR: Variable %s does not exist\n", target);
    return -1;
}

int VarFunc(Node* node, Stack* stack, FILE* f) {
    TreeToAsm(node->right, stack, f);

    NameTable* curr = stack->data[stack->size - 1];

    char* varName = node->left->value.varName;
    NameTablePush(curr, {});
    curr->data[curr->size - 1].name = strdup(varName);
    curr->data[curr->size - 1].address = curr->freeAddressVar++;
    /*curr->data[curr->size].name = strdup(varName);
    curr->data[curr->size].address = curr->freeAddressVar++;
    curr->size++;*/

    fprintf(f, "POP [%d] ; переменная %s\n", curr->freeAddressVar - 1, varName);

    return 0;
}

int PrintFunc(Node* node, Stack* stack, FILE* f) {
    TreeToAsm(node->left, stack, f);
    fprintf(f, "OUT\n");
    return 0;
}

int IfFunc(Node* node, Stack* stack, FILE* f) {

    int label1 = stack->data[0]->freeAddressFunc++;
    int label2 = stack->data[0]->freeAddressFunc++;
    TreeToAsm(node->left, stack, f);
    
    fprintf(f, "PUSH 0\n");
    fprintf(f, "JE %d\n", label1);

    TreeToAsm(node->right->left, stack, f);

    fprintf(f, "JMP %d\n", label2);
    fprintf(f, "%d:\n", label1);

    if (node->right->right) {
        TreeToAsm(node->right->right, stack, f);
    }
    fprintf(f, "%d:\n", label2);

    return 0;
}

int WhileFunc(Node* node, Stack* stack, FILE* f) {
    int label1 = stack->data[0]->freeAddressFunc++;
    int label2 = stack->data[0]->freeAddressFunc++;
    fprintf(f, "%d:", label1);
    
    TreeToAsm(node->left, stack, f);

    fprintf(f, "PUSH 0\n");
    fprintf(f, "JE %d\n", label2);

    TreeToAsm(node->right, stack, f);

    fprintf(f, "JMP %d\n", label1);
    fprintf(f, "%d:\n", label2);

    return 0;
}

int FuncFunc(Node* node, Stack* stack, FILE* f) {
    if (!stack || stack->size == 0 || stack->data[0] == NULL) {
        return -1;
    }

    NameTable* global = stack->data[0];

    int label = global->freeAddressFunc++;

    NameTablePush(global, {});
    global->data[global->size - 1].name = strdup(node->value.varName);
    global->data[global->size - 1].address = label;
    global->data[global->size - 1].type = FUNC;

    fprintf(f, "%d:\n", label);
    
    NameTable* local = (NameTable*)calloc(1, sizeof(NameTable));
    NameTableInit(local, 64);
    StackPush(stack, local);

    if (node->left != NULL) {
        char* argName = node->left->value.varName;

        int argAddr = local->freeAddressVar++;
        NameTablePush(local, {});
        local->data[local->size - 1].name = strdup(argName);
        local->data[local->size - 1].address = argAddr;
        local->data[local->size - 1].type = VAR;

        fprintf(f, "PUSH [RDX]\n");
        fprintf(f, "POP [%d]\n", argAddr);
    }

    TreeToAsm(node->right, stack, f);

    fprintf(f, "RET\n");

    StackPop(stack);
    NameTableDestroy(local);
    FREE(local);

    return 0;
}

int CallFunc(Node* node, Stack* stack, FILE* f) {
    if (node->left != NULL) {
        TreeToAsm(node->left, stack, f);
        fprintf(f, "POP [RDX]\n");
    }

    int addr = FindInTable(stack->data[0], node->value.varName);
    if (addr == -1) {
        printf("COMPILATION ERROR: Function %s not found\n", node->value.varName);
        return -1;
    }

    fprintf(f, "CALL %d\n", addr);
    return 0;
}