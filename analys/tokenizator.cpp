#include "tokenizator.h"

#include <ctype.h>
#include <string.h>
#include <malloc.h>
#include <stdlib.h>

#include "colors.h"
#include "tree.h"

enum StateCircle {
    SKIP = 1,
    NO_SKIP = 0,
};

struct Keyword {
    const char* word;
    TypeNode type;
};

static const Keyword KEYWORDS[] = {
    { "wish",                   TOKEN_IF },
    { "otherwise",              TOKEN_ELSE },
    { "until_exhausted",        TOKEN_WHILE },
    { "say",                    TOKEN_PRINT },
    { "listen",                 TOKEN_INPUT },
    { "lets_get_started",       TOKEN_LBRACE },
    { "finished_with_this",     TOKEN_RBRACE },
    { "goal",                   TOKEN_VAR },
    { "ritual",                 TOKEN_FUNC },
    { "result",                 TOKEN_RETURN },
};

static void SyntaxError(int line, char* buf, char* startLine);
static StateCircle SkipComments(char** currChar);
static int LexKeyword(char** ptr, Vector* tokens);

int LexKeyword(char** ptr, Vector* tokens) {
    for (uint64_t i = 0; i < SIZE_ARR(KEYWORDS); i++) {
        uint64_t keywordLen = strlen(KEYWORDS[i].word);
        if (strncmp(*ptr, KEYWORDS[i].word, keywordLen) == 0 && !isalnum((*ptr)[keywordLen])) {
            VectorPush(tokens, NewNode(KEYWORDS[i].type));
            *ptr += keywordLen;
            return 1;
        }
    }
    return 0;
}

uint64_t Lex(char* bufptr, Vector* tokens) {
    tokens->size = 0;
    int countLine = 0;
    char* startLine = bufptr;
    uint64_t countTokens = 0;
    
    while (bufptr[0] != '\0') {
        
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

        if (SkipComments(&bufptr)) {
            continue;
        }
        countTokens++;
        
        if (LexKeyword(&bufptr, tokens)) {
            continue;
        }

        if (isdigit(*bufptr)) {
            char* end;
            double val = strtod(bufptr, &end);
            if (isalnum(*end)) {
                SyntaxError(countLine, end, startLine);
                return countTokens - 1;
            }
            VectorPush(tokens, NewNodePro(TOKEN_NUM, {.typeNum = val}, NULL, NULL));
            bufptr = end;
            continue;
        }

        if (isalpha(*bufptr) || *bufptr == '_') {
            char* start = bufptr;
            while (isalnum(*bufptr) || *bufptr == '_') bufptr++;
            char* name = strndup(start, (uint64_t)(bufptr - start));
            if (name == NULL) {
                DEBUG_LOG("STRING DUPLICATE ERROR!");
            }
            VectorPush(tokens, NewNodePro(TOKEN_IDENTIFIER, {.varName = name}, NULL, NULL));
            continue;
        }

        switch (bufptr[0]) {
            case '(': VectorPush(tokens, NewNode(TOKEN_LPAR));   bufptr++; break;
            case ')': VectorPush(tokens, NewNode(TOKEN_RPAR));   bufptr++; break;
            case '+': VectorPush(tokens, NewNode(TOKEN_ADD));    bufptr++; break;
            case '-': VectorPush(tokens, NewNode(TOKEN_SUB));    bufptr++; break;
            case '*': VectorPush(tokens, NewNode(TOKEN_MUL));    bufptr++; break;
            case '=':
                if (bufptr[1] == '=') {
                    VectorPush(tokens, NewNode(TOKEN_COMPARE_EQUAL));
                    bufptr += 2;
                } else {
                    VectorPush(tokens, NewNode(TOKEN_EQUAL));
                    bufptr++;
                }
                break;
            default:
                SyntaxError(countLine, bufptr, startLine);
                return --countTokens;
        }
    }

    return countTokens;
}

Vector Tokenizator(FileObj in) {
    Vector vector = {};
    VectorInit(&vector);

    char* buf = BufCreate(in);

    Lex(buf, &vector);

    FREE(buf);

    return vector;
}

void SyntaxError(int line, char* buf, char* startLine) {
    // FIXME Хард код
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

StateCircle SkipComments(char** currChar) {
    char* bufptr = *currChar;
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
            *currChar = bufptr;
            return SKIP;
        }
        *currChar = bufptr;
        return SKIP;
    }
    *currChar = bufptr;
    return NO_SKIP;
}