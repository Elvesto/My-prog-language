#ifndef PARSER_H_
#define PARSER_H_

#include "tree.h"

struct Parser {
    Node** data;
    int64_t idx;
    int64_t size;
};

Node* ParseProgram(Parser* parser);

#endif // PARSER_H_