#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "eval.h"
#include "ast.h"
#include "symtab.h"

// Forward declarations
Value eval_node(ASTNode *node, SymbolTable *scope);

// --- GPA Calculation ---

// Convert marks to grade points (Bangladesh University Scale)
double marks_to_grade_points(double marks) {
    if (marks >= 80) return 4.00;
    if (marks >= 75) return 3.75;
    if (marks >= 70) return 3.50;
    if (marks >= 65) return 3.25;
    if (marks >= 60) return 3.00;
    if (marks >= 55) return 2.75;
    if (marks >= 50) return 2.50;
    if (marks >= 45) return 2.25;
    if (marks >= 40) return 2.00;
    return 0.00; // Fail
}

void calculate_gpa_for_student(SymbolTable *student_scope) {
    double total_points = 0;
    double total_credits = 0;
    int failed_subjects = 0;

    // Iterate through symbols in the student's scope to find subjects
    for (int i = 0; i < student_scope->count; i++) {
        Symbol *sym = student_scope->symbols[i];
        if (sym && sym->type == SYM_SUBJECT) {
            SubjectInfo *info = sym->subject_info;
            double grade_points = marks_to_grade_points(info->marks);
            
            if (grade_points == 0.0) {
                failed_subjects++;
            }

            total_points += grade_points * info->credits;
            total_credits += info->credits;
        }
    }

    double gpa = (total_credits > 0) ? (total_points / total_credits) : 0.0;

    // Store results in the symbol table
    Value gpa_val;
    gpa_val.type = TYPE_NUMBER;
    gpa_val.value.numberValue = gpa;
    add_or_update_symbol(student_scope, create_variable_symbol("gpa", gpa_val));

    Value failed_val;
    failed_val.type = TYPE_NUMBER;
    failed_val.value.numberValue = failed_subjects;
    add_or_update_symbol(student_scope, create_variable_symbol("failed_subjects", failed_val));
}


// --- Node Evaluation ---

Value eval_expression(ASTNode *node, SymbolTable *scope) {
    Value left = eval_node(node->left, scope);
    Value right = eval_node(node->right, scope);
    Value result;
    result.type = TYPE_NUMBER;

    // Ensure both are numbers
    if (left.type != TYPE_NUMBER || right.type != TYPE_NUMBER) {
        fprintf(stderr, "Runtime Error: Non-numeric operand in expression.\n");
        result.value.numberValue = 0;
        return result;
    }

    switch (node->op) {
        case OP_ADD: result.value.numberValue = left.value.numberValue + right.value.numberValue; break;
        case OP_SUB: result.value.numberValue = left.value.numberValue - right.value.numberValue; break;
        case OP_MUL: result.value.numberValue = left.value.numberValue * right.value.numberValue; break;
        case OP_DIV: result.value.numberValue = left.value.numberValue / right.value.numberValue; break;
        case OP_GT:  result.value.numberValue = left.value.numberValue > right.value.numberValue; break;
        case OP_LT:  result.value.numberValue = left.value.numberValue < right.value.numberValue; break;
        case OP_GE:  result.value.numberValue = left.value.numberValue >= right.value.numberValue; break;
        case OP_LE:  result.value.numberValue = left.value.numberValue <= right.value.numberValue; break;
        case OP_EQ:  result.value.numberValue = left.value.numberValue == right.value.numberValue; break;
        case OP_NE:  result.value.numberValue = left.value.numberValue != right.value.numberValue; break;
    }
    return result;
}

void eval_print(ASTNode *node, SymbolTable *scope) {
    ASTNode *arg_list = node->left;
    while (arg_list) {
        Value val = eval_node(arg_list->left, scope);
        if (val.type == TYPE_NUMBER) {
            printf("%.2f", val.value.numberValue);
        } else if (val.type == TYPE_STRING) {
            printf("%s", val.value.stringValue);
        }
        arg_list = arg_list->right;
        if (arg_list) {
            printf(" "); // Space between print arguments
        }
    }
    printf("\n");
}

void eval_if(ASTNode *node, SymbolTable *scope) {
    ASTNode *condition_node = (ASTNode *)node->value;
    Value condition_result = eval_node(condition_node, scope);

    if (condition_result.type == TYPE_NUMBER && condition_result.value.numberValue != 0) {
        // Execute if-body
        eval_node(node->left, scope);
    } else if (node->right) {
        // Execute else-body
        eval_node(node->right, scope);
    }
}

Value eval_node(ASTNode *node, SymbolTable *scope) {
    Value result;
    result.type = TYPE_UNDEFINED;

    if (!node) return result;

    switch (node->type) {
        case NODE_PROGRAM:
            eval_node(node->left, scope);  // First student
            eval_node(node->right, scope); // Next student
            break;
            
        case NODE_STUDENT_BLOCK: {
            Symbol *student_sym = lookup_symbol(scope, node->value);
            eval_node(node->left, student_sym->scope); // Evaluate statements in student's scope
            break;
        }

        case NODE_STATEMENT_LIST:
            eval_node(node->left, scope);
            eval_node(node->right, scope);
            break;
            
        case NODE_CALCULATE_GPA:
            calculate_gpa_for_student(scope);
            break;

        case NODE_IF:
            eval_if(node, scope);
            break;

        case NODE_PRINT:
            eval_print(node, scope);
            break;
            
        case NODE_EXPRESSION:
            return eval_expression(node, scope);

        case NODE_IDENTIFIER: {
            Symbol *sym = lookup_symbol(scope, node->value);
            if (!sym) {
                fprintf(stderr, "Runtime Error: Undefined variable '%s'.\n", node->value);
                return result;
            }
            return sym->val;
        }

        case NODE_NUMBER_LITERAL:
            result.type = TYPE_NUMBER;
            result.value.numberValue = node->numberValue;
            return result;

        case NODE_STRING_LITERAL:
            result.type = TYPE_STRING;
            result.value.stringValue = node->value;
            return result;
        
        // These nodes are handled by their parents
        case NODE_SUBJECT:
        case NODE_SCALE:
        case NODE_ASSIGNMENT:
             break;

        default:
            fprintf(stderr, "Warning: Unhandled AST node type %d in evaluation.\n", node->type);
    }

    return result;
}


void interpret(ASTNode *root, SymbolTable *global_scope) {
    if (!root || !global_scope) return;
    
    printf("\n--- Starting Interpretation ---\n");
    eval_node(root, global_scope);
    printf("--- Interpretation Finished ---\n");
}
