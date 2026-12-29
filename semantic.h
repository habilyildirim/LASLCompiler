#ifndef SEMANTIC_H
#define SEMANTIC_H
#include "parser.h"
#include <stdlib.h>

extern AST* var_buffer;
extern size_t var_counter;

extern AST* function_buffer;
extern size_t function_counter;

void semantic_main();

#endif
