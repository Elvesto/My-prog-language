#include "tree.h"

#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#include "tools.h"

static TreeError PrintNode(Node* node, FILE* stream);

TreeError TreeInit(Tree* tree, NodeType value) {
    assert(tree);

    tree->root = (Node*)calloc(COUNT_START_ELEMENT, sizeof(Node));
    if (tree->root == NULL) {
        fprintf(stderr, "ALLOCATION ERROR\n");
        return ALLOCATION_ERROR;
    }

    //tree->dumpFile = OpenDumpFile(dumpFileName);

    tree->root->data = value;
    tree->root->left = NULL;
    tree->root->right = NULL; 
    tree->root->parent = NULL;

    return OK;
}

TreeError TreeDestroy(Tree* tree) {
    assert(tree);

    // DEBUG_LOG ("%s", "Tree destroy");

    NodesDestroy(tree->root);

    //CloseDumpFile(tree->dumpFile);

    return OK;
}

TreeError UploadTree(Tree* tree, FILE* stream) {
    assert(tree);
    assert(stream);

    PrintNode(tree->root, stream);

    return OK;
}

TreeError PrintNode(Node* node, FILE* stream) {
    assert(node);
    fprintf(stream, "(");
    fprintf(stream, "\"%d\"", node->data);
    if (node->left) {
        printf("\n\t");
        PrintNode(node->left, stream);
    } else {
        fprintf(stream, "nil ");
    }
    if (node->right) {
        printf("\n\t");
        PrintNode(node->right, stream);
    } else {
        fprintf(stream, "nil ");
    }
    fprintf(stream, ")");

    return OK;
}

TreeError NodesDestroy(Node* node) {
    assert(node);
    static int countDestroy = 0;

    // DEBUG_LOG("node = %p", node);
    if (node->left) {
        // DEBUG_LOG("\t\tnode->left = %p", node->left);
        NodesDestroy(node->left);
        node->left = NULL;
    }
    if (node->right) {
        // DEBUG_LOG("\t\t node->right = %p", node->right);
        NodesDestroy(node->right);
        node->right = NULL;
    }

    node->parent = NULL;
    if (node->data == TOKEN_IDENTIFIER) {
        FREE(node->value.varName);
    }
    FREE(node);

    countDestroy++;
    // printf("%d\n", countDestroy);

    return OK;
}


Node* NewNode(NodeType value) {
    Node* node = (Node*)calloc(COUNT_START_ELEMENT, sizeof(Node)); // FIXME - NULL ( -1 ball k ocenke)
    if (node == NULL) {
        fprintf(stderr, "AllOCATION NODE DID'T HAPPEN\n");
        return NULL;
    }
    node->data = value;
    node->left = NULL;
    node->right = NULL;
    node->parent = NULL;

    return node;
}

int Definition(Node* node) {
    assert(node);

    if (node->parent) {
        printf("%d, ", node->data);
        if (node->parent->right == node) {
            printf("не ");
        }
        Definition(node->parent);
    } else {
        printf("%d, ", node->data);
    }

    // printf("%s ", node->data);

    return 0;
}

Node* Search(Node* node, TypeNode target) {
    assert(node);
    assert(node->data);

    Node* temp = {};
    
    if (target == node->data) {
        return node;
    }
    if (node->left) {
        temp = Search(node->left, target);
        if (temp != NULL) { return temp; }
    }
    if (node->right) {
        temp = Search(node->right, target);
        if (temp != NULL) { return temp; }
    }

    return NULL;
}

Node* NewNodePro(NodeType nodeType, ValueType value, Node* left, Node* right) {
    Node* node = NewNode(nodeType);
    if (node == NULL) {
        return NULL;
    }
    node->value = value;
    node->left = left;
    node->right = right;

    return node;
}

void CopyNode(Node* node1, Node* node2) {
    node1->data = node2->data;
    node1->value = node2->value;
    node1->right = node2->right;
    node1->left = node2->left;
}

void FreeNode(Node* node) {
    assert(node);
    node->left = node->right = node->parent = NULL;
    free(node);
}