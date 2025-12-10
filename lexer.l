%{
#include "parser.tab.h"
#include <string.h>

extern int line_num;

// Helper function to copy string and remove quotes
char* process_string_literal(const char* text) {
    int len = strlen(text);
    char* str = (char*)malloc(len - 1);
    strncpy(str, text + 1, len - 2);
    str[len - 2] = '\0';
    return str;
}
%}

%option noyywrap

/* Basic patterns */
DIGIT    [0-9]
ALPHA    [a-zA-Z_]
ALPHANUM [a-zA-Z0-9_]

%%

"student"       { return STUDENT; }
"id"            { return ID; }
"scale"         { return SCALE; }
"UNIVERSITY"    { return UNIVERSITY; }
"SCHOOL"        { return SCHOOL; }
"subject"       { return SUBJECT; }
"marks"         { return MARKS; }
"credits"       { return CREDITS; }
"calculate_gpa" { return CALCULATE_GPA; }
"if"            { return IF; }
"else"          { return ELSE; }
"print"         { return PRINT; }

{DIGIT}+\.{DIGIT}+  { yylval.fval = atof(yytext); return FLOAT_LITERAL; }
{DIGIT}+          { yylval.ival = atoi(yytext); return INT_LITERAL; }
\"[^\"]*\"        { yylval.sval = process_string_literal(yytext); return STRING_LITERAL; }

{ALPHA}{ALPHANUM}* { yylval.sval = strdup(yytext); return IDENTIFIER; }

"+"             { return ADD; }
"-"             { return SUB; }
"*"             { return MUL; }
"/"             { return DIV; }
"="             { return ASSIGN; }
"=="            { return EQ; }
"!="            { return NEQ; }
">"             { return GT; }
"<"             { return LT; }
">="            { return GTE; }
"<="            { return LTE; }

"{"             { return LBRACE; }
"}"             { return RBRACE; }
"("             { return LPAREN; }
")"             { return RPAREN; }
";"             { return SEMI; }
","             { return COMMA; }

\n              { line_num++; }
[ \t\r]+        { /* Ignore whitespace */ }

"//".*          { /* Ignore single-line comments */ }

.               { fprintf(stderr, "Line %d: Unexpected character: %s\n", line_num, yytext); }

%%
