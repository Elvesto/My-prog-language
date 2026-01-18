#include "tokenizator.h"

#include <ctype.h>
#include <string.h>
#include <malloc.h>

#include "colors.h"

static void SyntaxError(int line, char* buf, char* startLine);


//ХУЙНЯ, ПЕРЕДЕЛЫВАЙ - Требует рефакторинга
uint64_t lex(char* bufptr, Vector* tokens) {
    tokens->size = 0;
    int countLine = 0;
    char* startLine = bufptr;
    uint64_t countTokens = 0;
    
    while (bufptr[0] != '\0') {
        if (bufptr[0] == '/' && bufptr[1] == '*') {
            bufptr += 2;
            while ((bufptr[0] != '*' && bufptr[1] != '/')) {
                if (bufptr[1] == '\0') {
                    break;
                }
                bufptr++;
            }
            if (bufptr[1] != '\0') {
                bufptr += 2;
            } else {
                bufptr++;
                continue;
            }
            continue;
        }
        countTokens++;
        if (bufptr[0] == '(') {
            VectorPush(tokens, NewNode(LPAR));
            bufptr++;
            continue;
        }
        if (bufptr[0] == ')') {
            VectorPush(tokens, NewNode(RPAR));
            bufptr++;
            continue;
        }
        if (bufptr[0] == '{') {
            VectorPush(tokens, NewNode(LBRACE));
            bufptr++;
            continue;
        }
        if (bufptr[0] == '}') {
            VectorPush(tokens, NewNode(RBRACE));
            bufptr++;
            continue;
        }
        if (bufptr[0] == '=' && bufptr[1] == '=') {
            VectorPush(tokens, NewNode(COMPARE_EQUAL));
            bufptr += 2;
            continue;
        }
        if (bufptr[0] == '=') {
            VectorPush(tokens, NewNode(OP_EQUAL));
            bufptr++;
            continue;
        }
        if (bufptr[0] == '+') {
            VectorPush(tokens, NewNode(OP_ADD));
            bufptr++;
            continue;
        }
        if (bufptr[0] == '-') {
            VectorPush(tokens, NewNode(OP_SUB));
            bufptr++;
            continue;
        }
        if (bufptr[0] == '*') {
            VectorPush(tokens, NewNode(OP_MUL));
            bufptr++;
            continue;
        }
        if (strncmp(bufptr, "if", sizeof("if") - 1) == 0) {
            VectorPush(tokens, NewNode(OP_IF));
            bufptr += sizeof("if") - 1;
            continue;
        }
        if (strncmp(bufptr, "else", sizeof("else") - 1) == 0) {
            VectorPush(tokens, NewNode(OP_ELSE));
            bufptr += sizeof("else") - 1;
            continue;
        }
        if (strncmp(bufptr, "while", sizeof("while") - 1) == 0) {
            VectorPush(tokens, NewNode(OP_WHILE));
            bufptr += sizeof("while") - 1;
            continue;
        }
        if ('0' <= bufptr[0] && bufptr[0] <= '9') {
            int number = 0;
            do {
                number = number * 10 + bufptr[0] - '0';
                bufptr++;
            } while ('0' <= bufptr[0] && bufptr[0] <= '9');
            if (isalnum(bufptr[0])) {
                SyntaxError(countLine, bufptr, startLine);
                return countTokens - 1;
            }
            VectorPush(tokens, NewNodePro(NUM, {.typeNum = number * 1.0}, NULL, NULL));
            continue;
        }
        if (isalnum(bufptr[0])) {
            const char* str = bufptr;
            uint64_t sizeStr = 0;
            while (isalnum(bufptr[0])) {
                bufptr++;
                sizeStr++;
            }
            char* temp = strndup(str, sizeStr);
            if (temp == NULL) {
                fprintf(stderr, "STRING DUPLICATE ERROR\n");
            }
            VectorPush(tokens, NewNodePro(IDENTIFIER, {.varName = temp}, NULL, NULL));
            continue;
        }
        if (isspace(bufptr[0])) {
            while (isspace(bufptr[0])) {
                if (bufptr[0] == '\n') {
                    countLine++;
                    startLine = bufptr + 1;
                }
                bufptr++;
            }
            continue;
        }

        countTokens--;

        SyntaxError(countLine, bufptr, startLine);

        return countTokens;
    }

    return countTokens;
}

Vector Tokenizator(FileObj in) {
    Vector vector = {};
    VectorInit(&vector);

    char* buf = BufCreate(in);

    lex(buf, &vector);

    FREE(buf);

    return vector;
}

void SyntaxError(int line, char* buf, char* startLine) {
    printf(RED BOLD "SYNTAX ERROR test.bebra:%d" RESET "\n", line + 1);

    for (int i = 0; i < buf - startLine; i++) {
        printf("%c", startLine[i]);
    }
    printf(RED BOLD "%c" RESET, startLine[buf - startLine]);
    for (int64_t i = buf - startLine + 1; startLine[i] != '\n' && startLine[i]; i++) {
        printf("%c", startLine[i]);
    }
    printf("\n");
    for (int i = 0; i < buf - startLine; i++) {
        printf(RED BOLD "-" RESET);
    }
    printf(RED BOLD "^" RESET);
    for (int64_t i = buf - startLine + 1; startLine[i] && startLine[i] != '\n'; i++) {
        printf(RED "-" RESET);
    }
}