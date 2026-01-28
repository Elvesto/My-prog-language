#include "parser.h"

#include <string.h>

static Node* CurrentToken(Parser* p);
static Node* GetToken(Parser* p);
static Node* ValidateToken(Parser* p, NodeType type, const char* message);

static Node* ParseNumber(Parser* p);
static Node* ParseIdentifier(Parser* p);
static Node* ParseScope(Parser* p);
static Node* ParseFunc(Parser* p);
static Node* ParseStatement(Parser* p);
static Node* ParseIf(Parser* p);
static Node* ParseWhile(Parser* p);
static Node* ParseVAR(Parser* p);
static Node* ParseOut(Parser* p);
static Node* ParseExpression(Parser* p);
static Node* ParseMul(Parser* p);
static Node* ParseFactor(Parser* p);
static Node* ParseCall(Parser* p);
static Node* ParseAssignment(Parser* p);
static Node* ParseReturn(Parser* p);

static Node* ParseIdentifierStatement(Parser* p);


Node* CurrentToken(Parser* p) {
    if (p->idx >= p->size) { return NULL;}

    return p->data[p->idx];
}

Node* GetToken(Parser* p) {
    Node* curr = CurrentToken(p);
    if (curr != NULL) { p->idx++; }

    return curr;
}

Node* ValidateToken(Parser* p, NodeType type, const char* message) {
    if (CurrentToken(p) && CurrentToken(p)->data == type) {
        return GetToken(p);
    }

    printf("SYNTAX ERROR: %s (num line: %ld)\n", message, p->idx);
    return NULL;
}



Node* ParseNumber(Parser* p) {
    Node* temp = ValidateToken(p, TOKEN_NUM, "Expected number");

    temp->left = NULL;
    temp->right = NULL;

    return temp;
}

Node* ParseIdentifier(Parser* p) {
    Node* temp = ValidateToken(p, TOKEN_IDENTIFIER, "Expected Identifier");

    temp->left = NULL;
    temp->right = NULL;

    return temp;
}

Node* ParseFactor(Parser* p) {
    Node* temp = CurrentToken(p);
    if (temp == NULL) { return NULL; }

    if (temp->data == TOKEN_NUM) {
        return ParseNumber(p);
    }
    
    if (temp->data == TOKEN_IDENTIFIER) {
        Node* next = (p->idx + 1 < p->size) ? p->data[p->idx + 1] : NULL;
        if (next && next->data == TOKEN_LPAR) {
            return ParseCall(p);
        }

        return ParseIdentifier(p);
    }

    if (temp->data == TOKEN_LPAR) {
        if (ValidateToken(p, TOKEN_LPAR, "Expected '('") == NULL) {
            return NULL;
        }

        Node* expr = ParseExpression(p);

        if (ValidateToken(p, TOKEN_RPAR, "Expected ')'") == NULL) {
            return NULL;
        }
        
        return expr;
    }

    fprintf(stderr, "Syntax Error: %d at %ld\n", temp->data, p->idx);
    return NULL;
}

Node* ParseMul(Parser* p) {
    Node* temp = ParseFactor(p);
    while (CurrentToken(p) != NULL && 
    (CurrentToken(p)->data == TOKEN_MUL || CurrentToken(p)->data == TOKEN_DIV)) {
    
        Node* op = GetToken(p);
        op->left = temp;
        op->right = ParseFactor(p);

        temp = op;

        if (temp->left) { temp->left->parent = temp; }
        if (temp->right) { temp->right->parent = temp; }
    }

    return temp;
}

Node* ParseExpression(Parser* p) {
    Node* temp = ParseMul(p);
    while (CurrentToken(p) != NULL && 
    (CurrentToken(p)->data == TOKEN_ADD || CurrentToken(p)->data == TOKEN_SUB ||
    CurrentToken(p)->data == TOKEN_COMPARE_EQUAL)) {
    
        Node* op = GetToken(p);
        op->left = temp;
        op->right = ParseMul(p);

        temp = op;

        if (temp->left) { temp->left->parent = temp; }
        if (temp->right) { temp->right->parent = temp; }
    }

    return temp;
}

Node* ParseOut(Parser* p) {
    Node* temp = ValidateToken(p, TOKEN_PRINT, "expected \"SAY\"");
    if (temp == NULL) { return NULL; }

    temp->left = ParseExpression(p);
    if (temp->left) {
        temp->left->parent = temp;
    }

    return temp;
}

Node* ParseAssignment(Parser* p) {
    Node* var = ValidateToken(p, TOKEN_IDENTIFIER, "Expected Identifier");
    Node* temp = ValidateToken(p, TOKEN_EQUAL, "Expected '='");
    if (var == NULL || temp == NULL) { return NULL; }
    
    temp->left = var;
    temp->right = ParseExpression(p);

    if (temp->left) {
        temp->left->parent = temp;
    }
    if (temp->right) {
        temp->right->parent = temp;
    }

    return temp;
}

Node* ParseVAR(Parser* p) {
    Node* var = ValidateToken(p, TOKEN_VAR, "Expected \"goal\"");
    Node* temp = ValidateToken(p, TOKEN_IDENTIFIER, "Expected Identifier");
    if (var == NULL || temp == NULL) { return NULL; }

    var->left = temp;

    ValidateToken(p, TOKEN_EQUAL, "Expected '='");

    var->right = ParseExpression(p);

    if (var->left) {
        var->left->parent = var;
    }
    if (var->right) {
        var->right->parent = var;
    }

    return var;
}

Node* ParseCall(Parser* p) {
    Node* temp = GetToken(p);
    Node* call = NewNode(TOKEN_CALL);
    call->value.varName = strdup(temp->value.varName);

    if (ValidateToken(p, TOKEN_LPAR, "Expected '('") == NULL) {
        return NULL;
    }
    
    if (CurrentToken(p) && CurrentToken(p)->data != TOKEN_RPAR) {
        call->left = ParseExpression(p);
        if (call->left) {
            call->left->parent = call;
        }
    }
    
    if (ValidateToken(p, TOKEN_RPAR, "Expected ')'") == NULL) {
        return NULL;
    }

    return call;
}

Node* ParseReturn(Parser* p) {
    Node* temp = ValidateToken(p, TOKEN_RETURN, "Expected \"result\"");
    if (temp == NULL) { return NULL; }

    temp->left = ParseExpression(p);
    if (temp->left) {
        temp->left->parent = temp;
    }

    return temp;
}

Node* ParseIdentifierStatement(Parser* p) {
    Node* temp = CurrentToken(p);
    Node* next = (p->idx + 1 < p->size) ? p->data[p->idx + 1] : NULL;

    if (next && next->data == TOKEN_LPAR) {
        return ParseCall(p);
    }
    if (next && next->data == TOKEN_EQUAL) {
        return ParseAssignment(p);
    }

    fprintf(stderr, "Syntax Error: %s\n", (temp != NULL ? temp->value.varName : "lol"));
    return NULL;
}

Node* ParseStatement(Parser* p) {
    Node* temp = CurrentToken(p);
    if (!temp) { return NULL; }
    
    switch (temp->data) {
        case TOKEN_PRINT: return ParseOut(p);
        case TOKEN_VAR: return ParseVAR(p);
        case TOKEN_IF: return ParseIf(p);
        case TOKEN_WHILE: return ParseWhile(p);
        case TOKEN_RETURN: return ParseReturn(p);
        case TOKEN_IDENTIFIER: return ParseIdentifierStatement(p);
        case TOKEN_LBRACE: return ParseScope(p);
        case TOKEN_ADD: case TOKEN_SUB: case TOKEN_MUL: case TOKEN_DIV: case TOKEN_POW:
        case TOKEN_FUNC: case TOKEN_EQUAL: case TOKEN_END_STR: case TOKEN_NUM: case TOKEN_LPAR:
        case TOKEN_RPAR: case TOKEN_COMPARE_EQUAL: case TOKEN_RBRACE: case TOKEN_ELSE: 
        case TOKEN_CALL: case TOKEN_BRANCH: case TOKEN_SCOPE: case TOKEN_INPUT: case TOKEN_UNKNOWN:
        default: return ParseExpression(p);
    } 
}

Node* ParseIf(Parser* p) {
    Node* res = ValidateToken(p, TOKEN_IF, "Expected \"wish\"");
    if (res == NULL) { return NULL; }
    
    if (ValidateToken(p, TOKEN_LPAR, "Expected '('") == NULL) { return NULL; }
    res->left = ParseExpression(p);
    if (ValidateToken(p, TOKEN_RPAR, "Expected ')'") == NULL) { return NULL; }

    Node* temp = NewNode(TOKEN_BRANCH);
    res->right = temp;

    temp->left = ParseScope(p);
    if (temp->left) { temp->left->parent = temp; }

    if (CurrentToken(p) && CurrentToken(p)->data == TOKEN_ELSE) {
        GetToken(p);
        temp->right = ParseScope(p);
        if (temp->right) { temp->right->parent = temp; }
    }

    if (res->left) {
        res->left->parent = res;
    }
    if (res->right) {
        res->right->parent = res;
    }

    return res;
}

Node* ParseWhile(Parser* p) {
    Node* temp = ValidateToken(p, TOKEN_WHILE, "Expected \"until_exhausted\"");
    if (temp == NULL) { return NULL; }

    if (ValidateToken(p, TOKEN_LPAR, "Expected '('") == NULL) { return NULL; }
    temp->left = ParseExpression(p);
    if (ValidateToken(p, TOKEN_RPAR, "Expected ')'") == NULL) { return NULL; }

    temp->right = ParseScope(p);

    if (temp->left) {
        temp->left->parent = temp;
    }
    if (temp->right) {
        temp->right->parent = temp;
    }

    return temp;
}

Node* ParseFunc(Parser* p) {
    Node* temp = ValidateToken(p, TOKEN_FUNC, "Expected \"ritual\"");
    Node* name = ValidateToken(p, TOKEN_IDENTIFIER, "Expected identifier");
    if (temp == NULL || name == NULL) { return NULL; }
    temp->value.varName = strdup(name->value.varName);

    if (ValidateToken(p, TOKEN_LPAR, "Expected '('") == NULL) { return NULL; }
    if (CurrentToken(p) && (CurrentToken(p)->data != TOKEN_RPAR)) { 
        temp->left = ParseIdentifier(p); 
    } else { 
        temp->left = NULL; 
    }

    if (temp->left) {temp->left->parent = temp; }

    if (ValidateToken(p, TOKEN_RPAR, "Expected ')'") == NULL) { return NULL; }

    temp->right = ParseScope(p);
    if (temp->right) {temp->right->parent = temp; }

    return temp;
}

Node* ParseScope(Parser* p) {
    if (ValidateToken(p, TOKEN_LBRACE, "Expected \"lets_get_started\"") == NULL) { return NULL; }

    Node* root = NULL;
    Node* curr = NULL;

    while (CurrentToken(p) && CurrentToken(p)->data != TOKEN_RBRACE) {
        Node* temp = NewNode(TOKEN_SCOPE);

        Node* stmnt = ParseStatement(p); 
        if (stmnt == NULL) {
            fprintf(stderr, "Bad Statement\n");
            GetToken(p);
            continue;
        }
        temp->left = stmnt;
        if (temp->left) {temp->left->parent = temp; }
        
        if (root == NULL) {
            root = temp;
        } else {
            curr->right = temp;
            if (curr->right) {curr->right->parent = curr; }
        }

        curr = temp;
    }

    if (ValidateToken(p, TOKEN_RBRACE, "Expected \"finished_with_this\"") == NULL) { return NULL; }
    return root;
}

Node* ParseProgram(Parser* p) {
    Node* root = NULL;
    Node* current = NULL;

    while (p->idx < p->size) {
        Node* temp = NewNode(TOKEN_SCOPE);
        
        Node* element = NULL;
        Node* token = CurrentToken(p);
        
        if (!token) break;

        if (token->data == TOKEN_FUNC) {
            element = ParseFunc(p);
        } else {
            element = ParseStatement(p);
        }

        if (element) {
            temp->left = element;
            if (temp->left) {temp->left->parent = temp; }
            
            if (root == NULL) {
                root = temp;
            } else {
                current->right = temp;
                if (current->right) {current->right->parent = current; }
            }
            current = temp;
        } else {
            GetToken(p);
        }
    }

    return root;
}