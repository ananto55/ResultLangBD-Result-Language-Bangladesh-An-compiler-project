#ifndef SYMTAB_H
#define SYMTAB_H

#include <stdbool.h>

// The maximum number of symbols we can store
#define MAX_SYMBOLS 256

// Forward declaration
struct Symbol;

// Structure to hold information about a subject
typedef struct {
    char *code;
    double marks;
    double credits;
    bool passed;
} SubjectInfo;

// A variant type for different kinds of values
typedef struct {
    enum {
        TYPE_UNDEFINED,
        TYPE_NUMBER,
        TYPE_STRING
    } type;
    union {
        double numberValue;
        char *stringValue;
    } value;
} Value;

// Structure for a symbol in our table
typedef struct Symbol {
    char *name; // Symbol name (e.g., student name, variable name, subject code)
    enum {
        SYM_STUDENT,
        SYM_VARIABLE,
        SYM_SUBJECT
    } type;

    // A student symbol will have a nested scope
    struct SymbolTable *scope; 

    // A variable symbol will have a value
    Value val;
    
    // A subject symbol will have subject info
    SubjectInfo *subject_info;

} Symbol;


// The Symbol Table structure (a simple array-based implementation)
typedef struct SymbolTable {
    Symbol *symbols[MAX_SYMBOLS];
    int count;
    struct SymbolTable *parent; // Parent scope
} SymbolTable;


// --- Function Prototypes ---

// Symbol Table functions
SymbolTable* create_symbol_table(SymbolTable *parent);
void free_symbol_table(SymbolTable *table);
bool add_symbol(SymbolTable *table, Symbol *symbol);
Symbol* add_or_update_symbol(SymbolTable *table, Symbol *symbol);
Symbol* lookup_symbol(SymbolTable *table, const char *name);

// Symbol creation functions
Symbol* create_student_symbol(char *name);
Symbol* create_variable_symbol(char *name, Value val);
Symbol* create_subject_symbol(char *name, SubjectInfo* info);
SubjectInfo* create_subject_info(char* code, double marks, double credits);

// Helper to manage values
void free_value(Value *val);

#endif // SYMTAB_H
