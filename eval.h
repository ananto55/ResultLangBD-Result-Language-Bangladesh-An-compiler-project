#ifndef EVAL_H
#define EVAL_H

#include "ast.h"
#include "symtab.h"

// The main function to start interpretation.
void interpret(ASTNode *root, SymbolTable *global_scope);

#endif // EVAL_H
