#ifndef SEMA_H
#define SEMA_H

#include "ast.h"
#include "symtab.h"

// Global counter for semantic errors
extern int semantic_errors;

// The main function to start semantic analysis.
// It returns the global symbol table, populated with all student data.
SymbolTable* analyze(ASTNode *root);

#endif // SEMA_H
