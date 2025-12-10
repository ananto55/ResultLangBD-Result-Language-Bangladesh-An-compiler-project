#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

// Helper to create a generic node
ASTNode* create_node(NodeType type) {
    ASTNode* node = (ASTNode*) malloc(sizeof(ASTNode));
    if (!node) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    memset(node, 0, sizeof(ASTNode));
    node->type = type;
    return node;
}

ASTNode* create_program_node(ASTNode *student_block, ASTNode *next_program) {
    ASTNode* node = create_node(NODE_PROGRAM);
    node->left = student_block;
    node->right = next_program;
    return node;
}

ASTNode* create_student_block_node(char *name, char *id, ASTNode *statements) {
    ASTNode* node = create_node(NODE_STUDENT_BLOCK);
    node->value = name; // Student name
    // We'll store the ID in the 'right' part for now. A better way is a dedicated field.
    ASTNode* id_node = create_identifier_node(id);
    node->right = (struct ASTNode*)id_node;
    node->left = statements;
    return node;
}

ASTNode* create_statement_list_node(ASTNode *statement, ASTNode *next_statement) {
    ASTNode* node = create_node(NODE_STATEMENT_LIST);
    node->left = statement;
    node->right = next_statement;
    return node;
}

ASTNode* create_scale_node(char *scale_name) {
    ASTNode* node = create_node(NODE_SCALE);
    node->value = strdup(scale_name);
    return node;
}

ASTNode* create_subject_node(char *code, double marks, double credits) {
    ASTNode* node = create_node(NODE_SUBJECT);
    node->value = code;
    // We use left for marks and right for credits
    node->left = (struct ASTNode*)create_number_literal_node(marks);
    node->right = (struct ASTNode*)create_number_literal_node(credits);
    return node;
}

ASTNode* create_calculate_gpa_node() {
    return create_node(NODE_CALCULATE_GPA);
}

ASTNode* create_assignment_node(char *var_name, ASTNode *expression) {
    ASTNode* node = create_node(NODE_ASSIGNMENT);
    node->value = var_name;
    node->left = expression;
    return node;
}

ASTNode* create_if_node(ASTNode *condition, ASTNode *if_body, ASTNode *else_body) {
    ASTNode* node = create_node(NODE_IF);
    node->left = if_body;
    node->right = else_body;
    // A bit of a hack: storing condition in value
    node->value = (char*)condition;
    return node;
}

ASTNode* create_print_node(ASTNode *arg_list) {
    ASTNode* node = create_node(NODE_PRINT);
    node->left = arg_list;
    return node;
}

ASTNode* create_expression_node(ASTNode *left, ASTNode *right, OperatorType op) {
    ASTNode* node = create_node(NODE_EXPRESSION);
    node->left = left;
    node->right = right;
    node->op = op;
    return node;
}

ASTNode* create_identifier_node(char *name) {
    ASTNode* node = create_node(NODE_IDENTIFIER);
    node->value = name;
    return node;
}

ASTNode* create_string_literal_node(char *value) {
    ASTNode* node = create_node(NODE_STRING_LITERAL);
    node->value = value;
    return node;
}

ASTNode* create_number_literal_node(double value) {
    ASTNode* node = create_node(NODE_NUMBER_LITERAL);
    node->numberValue = value;
    return node;
}

ASTNode* create_print_arg_list(ASTNode* arg, ASTNode* next_arg) {
    // Using a statement list node for simplicity
    return create_statement_list_node(arg, next_arg);
}

void free_ast(ASTNode *node) {
    if (!node) return;

    // Based on node type, free specific fields
    switch (node->type) {
        case NODE_STUDENT_BLOCK:
            free(node->value); // name
            break;
        case NODE_SCALE:
        case NODE_SUBJECT:
        case NODE_ASSIGNMENT:
        case NODE_IDENTIFIER:
        case NODE_STRING_LITERAL:
            if (node->value) free(node->value);
            break;
        default:
            // for other nodes, value is not owned by this node
            break;
    }
    
    if (node->type == NODE_IF) {
        free_ast((ASTNode*)node->value); // condition
    }

    free_ast(node->left);
    free_ast(node->right);
    free(node);
}
