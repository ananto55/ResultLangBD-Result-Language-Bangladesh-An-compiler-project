#ifndef AST_H
#define AST_H

// Enum for AST node types
typedef enum {
    NODE_PROGRAM,
    NODE_STUDENT_BLOCK,
    NODE_STATEMENT_LIST,
    NODE_SCALE,
    NODE_SUBJECT,
    NODE_CALCULATE_GPA,
    NODE_ASSIGNMENT,
    NODE_IF,
    NODE_PRINT,
    NODE_EXPRESSION,
    NODE_IDENTIFIER,
    NODE_STRING_LITERAL,
    NODE_NUMBER_LITERAL
} NodeType;

// Enum for operator types in expressions
typedef enum {
    OP_ADD, OP_SUB, OP_MUL, OP_DIV,
    OP_GT, OP_LT, OP_GE, OP_LE, OP_EQ, OP_NE
} OperatorType;

// Forward declarations
struct ASTNode;

// Generic AST Node structure
typedef struct ASTNode {
    NodeType type;
    struct ASTNode *left;
    struct ASTNode *right;
    char *value;  // For identifiers, string literals, etc.
    double numberValue; // For numeric literals
    OperatorType op; // For expressions
    int line_number;
} ASTNode;

// Function prototypes for creating AST nodes
ASTNode* create_program_node(ASTNode *student_block, ASTNode *next_program);
ASTNode* create_student_block_node(char *name, char *id, ASTNode *statements);
ASTNode* create_statement_list_node(ASTNode *statement, ASTNode *next_statement);
ASTNode* create_scale_node(char *scale_name);
ASTNode* create_subject_node(char *code, double marks, double credits);
ASTNode* create_calculate_gpa_node();
ASTNode* create_assignment_node(char *var_name, ASTNode *expression);
ASTNode* create_if_node(ASTNode *condition, ASTNode *if_body, ASTNode *else_body);
ASTNode* create_print_node(ASTNode *arg_list);
ASTNode* create_expression_node(ASTNode *left, ASTNode *right, OperatorType op);
ASTNode* create_identifier_node(char *name);
ASTNode* create_string_literal_node(char *value);
ASTNode* create_number_literal_node(double value);
ASTNode* create_print_arg_list(ASTNode* arg, ASTNode* next_arg);

// Function to free the AST
void free_ast(ASTNode *node);

#endif // AST_H
