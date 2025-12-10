#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symtab.h"

SymbolTable* create_symbol_table(SymbolTable *parent) {
    SymbolTable* table = (SymbolTable*) malloc(sizeof(SymbolTable));
    if (!table) {
        fprintf(stderr, "Memory allocation failed for symbol table\n");
        exit(1);
    }
    table->count = 0;
    table->parent = parent;
    for (int i = 0; i < MAX_SYMBOLS; i++) {
        table->symbols[i] = NULL;
    }
    return table;
}

void free_symbol_table(SymbolTable *table) {
    if (!table) return;
    for (int i = 0; i < table->count; i++) {
        if (table->symbols[i]) {
            free(table->symbols[i]->name);
            if (table->symbols[i]->scope) {
                free_symbol_table(table->symbols[i]->scope);
            }
            if (table->symbols[i]->subject_info) {
                free(table->symbols[i]->subject_info->code);
                free(table->symbols[i]->subject_info);
            }
            free_value(&table->symbols[i]->val);
            free(table->symbols[i]);
        }
    }
    free(table);
}

bool add_symbol(SymbolTable *table, Symbol *symbol) {
    if (table->count >= MAX_SYMBOLS) {
        fprintf(stderr, "Symbol table overflow\n");
        return false;
    }
    // Check for duplicates in the current scope
    for (int i = 0; i < table->count; i++) {
        if (strcmp(table->symbols[i]->name, symbol->name) == 0) {
            return false; // Duplicate symbol
        }
    }
    table->symbols[table->count++] = symbol;
    return true;
}

Symbol* add_or_update_symbol(SymbolTable *table, Symbol *symbol) {
    // Look for existing symbol in the current scope
    for (int i = 0; i < table->count; i++) {
        if (strcmp(table->symbols[i]->name, symbol->name) == 0) {
            // Symbol found, update it
            Symbol* old_sym = table->symbols[i];
            if (old_sym->type == SYM_VARIABLE && symbol->type == SYM_VARIABLE) {
                // Free the old value if it's a string
                free_value(&old_sym->val);
                // Update the value
                old_sym->val = symbol->val;
                // Free the now-unused new symbol container
                free(symbol->name);
                free(symbol);
                return old_sym;
            } else {
                // Cannot update non-variable or change type
                fprintf(stderr, "Semantic error: Cannot redefine symbol '%s'\n", symbol->name);
                return NULL;
            }
        }
    }
    // Symbol not found, add it
    if (table->count >= MAX_SYMBOLS) {
        fprintf(stderr, "Symbol table overflow\n");
        return NULL;
    }
    table->symbols[table->count++] = symbol;
    return symbol;
}

Symbol* lookup_symbol(SymbolTable *table, const char *name) {
    if (!table) return NULL;
    for (int i = 0; i < table->count; i++) {
        if (strcmp(table->symbols[i]->name, name) == 0) {
            return table->symbols[i];
        }
    }
    // If not found, check parent scope
    return lookup_symbol(table->parent, name);
}

Symbol* create_student_symbol(char *name) {
    Symbol* sym = (Symbol*) malloc(sizeof(Symbol));
    sym->name = strdup(name);
    sym->type = SYM_STUDENT;
    sym->scope = create_symbol_table(NULL); // Each student has an inner scope
    sym->val.type = TYPE_UNDEFINED;
    sym->subject_info = NULL;
    return sym;
}

Symbol* create_variable_symbol(char *name, Value val) {
    Symbol* sym = (Symbol*) malloc(sizeof(Symbol));
    sym->name = strdup(name);
    sym->type = SYM_VARIABLE;
    sym->scope = NULL;
    sym->val = val;
    sym->subject_info = NULL;
    return sym;
}

Symbol* create_subject_symbol(char *name, SubjectInfo* info) {
    Symbol* sym = (Symbol*) malloc(sizeof(Symbol));
    sym->name = strdup(name);
    sym->type = SYM_SUBJECT;
    sym->scope = NULL;
    sym->val.type = TYPE_UNDEFINED;
    sym->subject_info = info;
    return sym;
}

SubjectInfo* create_subject_info(char* code, double marks, double credits) {
    SubjectInfo* sub = (SubjectInfo*) malloc(sizeof(SubjectInfo));
    sub->code = strdup(code);
    sub->marks = marks;
    sub->credits = credits;
    sub->passed = marks >= 40; // Assuming 40 is the pass mark
    return sub;
}

void free_value(Value *val) {
    if (val && val->type == TYPE_STRING && val->value.stringValue) {
        free(val->value.stringValue);
    }
}
