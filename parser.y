%{
#include <stdio.h>
#include <stdlib.h>
#include "ast.h"

// External declarations
extern int yylex();
extern int line_num;
extern FILE *yyin;
void yyerror(const char *s);

ASTNode *root = NULL; // The root of our AST
%}

%code requires {
#include "ast.h"
}

// --- Bison Declarations ---

// Define the types for our semantic values
%union {
    char *sval;
    int ival;
    double fval;
    ASTNode *node;
}

// Define tokens and their types
%token <sval> STRING_LITERAL IDENTIFIER
%token <ival> INT_LITERAL
%token <fval> FLOAT_LITERAL
%token STUDENT ID SCALE UNIVERSITY SCHOOL SUBJECT MARKS CREDITS
%token CALCULATE_GPA IF ELSE PRINT
%token ADD SUB MUL DIV ASSIGN
%token EQ NEQ GT LT GTE LTE
%token LBRACE RBRACE LPAREN RPAREN SEMI COMMA

// Define non-terminals and their types
%type <node> program student_list student_block statement_list statement
%type <node> scale_decl subject_decl gpa_calc assignment_stmt if_stmt print_stmt
%type <node> expression condition print_arg_list print_arg

// Operator precedence and associativity
%left ADD SUB
%left MUL DIV
%left GT LT GTE LTE EQ NEQ

%%

// --- Grammar Rules ---

program:
    student_list { root = $1; }
    ;

student_list:
    student_block { $$ = create_program_node($1, NULL); }
    | student_block student_list { $$ = create_program_node($1, $2); }
    ;

student_block:
    STUDENT STRING_LITERAL ID STRING_LITERAL LBRACE statement_list RBRACE {
        $$ = create_student_block_node($2, $4, $6);
        $$->line_number = line_num;
    }
    ;

statement_list:
    statement { $$ = create_statement_list_node($1, NULL); }
    | statement statement_list { $$ = create_statement_list_node($1, $2); }
    ;

statement:
    scale_decl { $$ = $1; }
    | subject_decl { $$ = $1; }
    | gpa_calc { $$ = $1; }
    | assignment_stmt { $$ = $1; }
    | if_stmt { $$ = $1; }
    | print_stmt { $$ = $1; }
    | SEMI { $$ = NULL; } // Empty statement
    ;

scale_decl:
    SCALE UNIVERSITY SEMI { $$ = create_scale_node("UNIVERSITY"); $$->line_number = line_num; }
    | SCALE SCHOOL SEMI { $$ = create_scale_node("SCHOOL"); $$->line_number = line_num; }
    ;

subject_decl:
    SUBJECT IDENTIFIER MARKS INT_LITERAL CREDITS INT_LITERAL SEMI { 
        $$ = create_subject_node($2, (double)$4, (double)$6);
        $$->line_number = line_num;
    }
    | SUBJECT IDENTIFIER MARKS FLOAT_LITERAL CREDITS INT_LITERAL SEMI {
        $$ = create_subject_node($2, $4, (double)$6);
        $$->line_number = line_num;
    }
    | SUBJECT IDENTIFIER MARKS INT_LITERAL CREDITS FLOAT_LITERAL SEMI {
        $$ = create_subject_node($2, (double)$4, $6);
        $$->line_number = line_num;
    }
     | SUBJECT IDENTIFIER MARKS FLOAT_LITERAL CREDITS FLOAT_LITERAL SEMI {
        $$ = create_subject_node($2, $4, $6);
        $$->line_number = line_num;
    }
    ;

gpa_calc:
    CALCULATE_GPA SEMI { $$ = create_calculate_gpa_node(); $$->line_number = line_num; }
    ;

assignment_stmt:
    IDENTIFIER ASSIGN expression SEMI { $$ = create_assignment_node($1, $3); $$->line_number = line_num; }
    ;

if_stmt:
    IF LPAREN condition RPAREN LBRACE statement_list RBRACE {
        $$ = create_if_node($3, $6, NULL);
        $$->line_number = line_num;
    }
    | IF LPAREN condition RPAREN LBRACE statement_list RBRACE ELSE LBRACE statement_list RBRACE {
        $$ = create_if_node($3, $6, $10);
        $$->line_number = line_num;
    }
    ;

print_stmt:
    PRINT print_arg_list SEMI { $$ = create_print_node($2); $$->line_number = line_num; }
    ;

print_arg_list:
    print_arg { $$ = create_print_arg_list($1, NULL); }
    | print_arg COMMA print_arg_list { $$ = create_print_arg_list($1, $3); }
    ;

print_arg:
    expression { $$ = $1; }
    | STRING_LITERAL { $$ = create_string_literal_node($1); $$->line_number = line_num; }
    ;

condition:
    expression { $$ = $1; } // e.g., if (my_var)
    | expression GT expression { $$ = create_expression_node($1, $3, OP_GT); $$->line_number = line_num; }
    | expression LT expression { $$ = create_expression_node($1, $3, OP_LT); $$->line_number = line_num; }
    | expression GTE expression { $$ = create_expression_node($1, $3, OP_GE); $$->line_number = line_num; }
    | expression LTE expression { $$ = create_expression_node($1, $3, OP_LE); $$->line_number = line_num; }
    | expression EQ expression { $$ = create_expression_node($1, $3, OP_EQ); $$->line_number = line_num; }
    | expression NEQ expression { $$ = create_expression_node($1, $3, OP_NE); $$->line_number = line_num; }
    ;

expression:
    INT_LITERAL { $$ = create_number_literal_node((double)$1); $$->line_number = line_num; }
    | FLOAT_LITERAL { $$ = create_number_literal_node($1); $$->line_number = line_num; }
    | IDENTIFIER { $$ = create_identifier_node($1); $$->line_number = line_num; }
    | LPAREN expression RPAREN { $$ = $2; }
    | expression ADD expression { $$ = create_expression_node($1, $3, OP_ADD); $$->line_number = line_num; }
    | expression SUB expression { $$ = create_expression_node($1, $3, OP_SUB); $$->line_number = line_num; }
    | expression MUL expression { $$ = create_expression_node($1, $3, OP_MUL); $$->line_number = line_num; }
    | expression DIV expression { $$ = create_expression_node($1, $3, OP_DIV); $$->line_number = line_num; }
    ;

%%

// --- C Code Section ---

void yyerror(const char *s) {
    fprintf(stderr, "Syntax Error on line %d: %s\n", line_num, s);
}

