#ifndef TOKENIZATOR_H_
#define TOKENIZATOR_H_

#include <stdint.h>

#include "vector.h"

uint64_t lex(char* bufptr, Vector* tokens);

Vector Tokenizator(FileObj in);

#endif // TOKENIZATOR_H_