#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sema.h"
#include "ast.h"
#include "symtab.h"

// Define the global error counter
int semantic_errors = 0;

// Forward declarations for recursive traversal
void traverse_node(ASTNode *node, SymbolTable *current_scope);
void traverse_statement_list(ASTNode *node, SymbolTable *current_scope);

// --- Semantic Check Functions ---

void check_subject(ASTNode *subject_node, SymbolTable *student_scope) {
    char *code = subject_node->value;
    double marks = ((ASTNode*)subject_node->left)->numberValue;
    double credits = ((ASTNode*)subject_node->right)->numberValue;
    int line = subject_node->line_number;

    // 1. Check for valid marks (0-100)
    if (marks < 0 || marks > 100) {
        fprintf(stderr, "Semantic Error (line %d): Marks for subject '%s' must be between 0 and 100, but got %.2f.\n", line, code, marks);
        semantic_errors++;
    }

    // 2. Check for valid credits (> 0)
    if (credits <= 0) {
        fprintf(stderr, "Semantic Error (line %d): Credits for subject '%s' must be positive, but got %.2f.\n", line, code, credits);
        semantic_errors++;
    }

    // 3. Check for duplicate subject
    if (lookup_symbol(student_scope, code) != NULL) {
        fprintf(stderr, "Semantic Error (line %d): Duplicate subject code '%s' for the same student.\n", line, code);
        semantic_errors++;
    } else {
        // Add subject to the student's symbol table.
        SubjectInfo *info = create_subject_info(code, marks, credits);
        Symbol *subject_sym = create_subject_symbol(code, info);
        add_symbol(student_scope, subject_sym);
    }
}


// --- AST Traversal Functions ---

void traverse_student_block(ASTNode *node, SymbolTable *global_scope) {
    char *student_name = node->value;
    char *student_id = ((ASTNode*)node->right)->value;
    
    // Create a symbol for the student in the global scope
    Symbol *student_sym = create_student_symbol(student_name);
    student_sym->scope->parent = global_scope; // Link to global scope
    
    // Add student ID as a variable in the student's scope
    Value id_val;
    id_val.type = TYPE_STRING;
    id_val.value.stringValue = strdup(student_id);
    add_symbol(student_sym->scope, create_variable_symbol("student_id", id_val));
    
    if (!add_symbol(global_scope, student_sym)) {
        fprintf(stderr, "Semantic Error: Duplicate student name '%s'.\n", student_name);
        semantic_errors++;
        // Don't process this block further if the student is a duplicate
        return;
    }
    
    // Traverse the statements within the student block
    traverse_statement_list(node->left, student_sym->scope);
}

void traverse_statement_list(ASTNode *node, SymbolTable *current_scope) {
    if (!node) return; 
    
    if (node->type == NODE_STATEMENT_LIST) {
        traverse_node(node->left, current_scope);
        traverse_node(node->right, current_scope);
    } else {
        traverse_node(node, current_scope);
    }
}

void traverse_node(ASTNode *node, SymbolTable *current_scope) {
    if (!node) return;

    switch (node->type) {
        case NODE_PROGRAM:
            traverse_node(node->left, current_scope);  // First student block
            traverse_node(node->right, current_scope); // Rest of the program
            break;
            
        case NODE_STUDENT_BLOCK:
            traverse_student_block(node, current_scope);
            break;

        case NODE_STATEMENT_LIST:
            traverse_statement_list(node, current_scope);
            break;

        case NODE_SUBJECT:
            check_subject(node, current_scope);
            break;

        // For now, we don't need to do anything for these nodes during semantic analysis,
        // but they would be handled here if they had semantic rules.
        case NODE_SCALE:
        case NODE_CALCULATE_GPA:
        case NODE_ASSIGNMENT:
        case NODE_IF:
        case NODE_PRINT:
        case NODE_EXPRESSION:
        case NODE_IDENTIFIER:
        case NODE_STRING_LITERAL:
        case NODE_NUMBER_LITERAL:
            // No action needed in this phase. The interpreter will handle them.
            break;

        default:
            fprintf(stderr, "Warning: Unhandled AST node type %d in semantic analysis.\n", node->type);
    }
}


// --- Main Analysis Function ---

SymbolTable* analyze(ASTNode *root_node) {
    if (!root_node) {
        fprintf(stderr, "Cannot analyze an empty AST.\n");
        return NULL;
    }

    // Create the global symbol table
    SymbolTable *global_scope = create_symbol_table(NULL);
    
    // Start traversal from the root
    printf("Starting semantic analysis...\n");
    traverse_node(root_node, global_scope);
    printf("Semantic analysis finished.\n");
    
    return global_scope;
}
