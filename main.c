#include <stdio.h>
#include <stdlib.h>
#include "parser.tab.h"
#include "ast.h"
#include "sema.h"
#include "symtab.h"
#include "eval.h"

// External variables and functions
extern FILE *yyin;
extern ASTNode *root;
extern int yyparse();

int line_num = 1; // Line number counter

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_file.resbd>\n", argv[0]);
        return 1;
    }

    // Open the input file
    yyin = fopen(argv[1], "r");
    if (!yyin) {
        perror(argv[1]);
        return 1;
    }

    // Start parsing
    if (yyparse() != 0) {
        fprintf(stderr, "Parsing failed.\n");
        fclose(yyin);
        return 1;
    }

    fclose(yyin);

    printf("Parsing completed successfully. AST was built.\n");
    
    // Perform semantic analysis
    SymbolTable *global_scope = analyze(root);
    if (!global_scope) {
        fprintf(stderr, "Semantic analysis failed critically.\n");
        free_ast(root);
        return 1;
    }

    // Stop if there were semantic errors
    if (semantic_errors > 0) {
        fprintf(stderr, "\nCompilation stopped due to %d semantic errors.\n", semantic_errors);
        free_symbol_table(global_scope);
        free_ast(root);
        return 1; // Indicate failure
    }

    // Interpret the program
    interpret(root, global_scope);
    printf("DEBUG: Interpretation finished.\n");

    // Clean up
    free_symbol_table(global_scope);
    printf("DEBUG: Symbol table freed.\n");
    free_ast(root);
    printf("DEBUG: AST freed.\n");

    return 0;
}
