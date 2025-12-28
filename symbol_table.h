#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include "ast.h"
#include <stdio.h>

#define HASH_TABLE_SIZE 211

// Symbol kinds
typedef enum {
    SYM_VARIABLE,
    SYM_PARAMETER,
    SYM_FUNCTION,
    SYM_CLASS,
    SYM_ATTRIBUTE
} SymbolKind;

// Scope types
typedef enum {
    SCOPE_GLOBAL,
    SCOPE_CLASS,
    SCOPE_FUNCTION,
    SCOPE_BLOCK
} ScopeType;

// Symbol table entry
typedef struct SymbolEntry {
    char *name;
    SymbolKind kind;
    DataType type;
    char *class_type;  // For user-defined types
    int array_dims;
    int *array_sizes;
    
    // For functions
    struct SymbolEntry *params;  // Parameter list
    struct SymbolEntry *next_param;
    int param_count;
    DataType return_type;
    char *return_class_type;
    
    // For classes
    struct Scope *class_scope;  // Class member scope
    char **parent_classes;
    int parent_count;
    
    // Visibility
    Visibility visibility;
    
    // Location info
    int line_num;
    int col_num;
    int defined;  // Flag to check if declared vs defined
    
    // Hash table chain
    struct SymbolEntry *next;
    
} SymbolEntry;

// Scope structure
typedef struct Scope {
    ScopeType type;
    char *name;
    struct Scope *parent;
    struct Scope *next_sibling;
    struct Scope *first_child;
    
    // Hash table for symbols
    SymbolEntry *symbol_table[HASH_TABLE_SIZE];
    
    // Additional info
    SymbolEntry *owner;  // Function or class that owns this scope
    
} Scope;

// Global symbol table management
extern Scope *global_scope;
extern Scope *current_scope;

// Function prototypes
void init_symbol_table();
void cleanup_symbol_table();

Scope* create_scope(ScopeType type, const char *name, Scope *parent);
void enter_scope(Scope *scope);
void exit_scope();

unsigned int hash(const char *str);
SymbolEntry* lookup_symbol(const char *name, Scope *scope);
SymbolEntry* lookup_symbol_current_scope_only(const char *name);
SymbolEntry* lookup_symbol_in_class(const char *name, const char *class_name);

SymbolEntry* insert_symbol(const char *name, SymbolKind kind, DataType type, int line, int col);
SymbolEntry* insert_variable(const char *name, DataType type, const char *class_type, 
                              int array_dims, int line, int col);
SymbolEntry* insert_function(const char *name, DataType return_type, 
                              const char *return_class_type, int line, int col);
SymbolEntry* insert_class(const char *name, int line, int col);

int add_parameter(SymbolEntry *func, const char *param_name, DataType param_type, 
                  const char *class_type, int array_dims, int line, int col);
int add_parent_class(SymbolEntry *class_entry, const char *parent_name);

void print_symbol_table(FILE *output);
void print_scope(Scope *scope, int indent, FILE *output);
void print_symbol_entry(SymbolEntry *entry, FILE *output);

// Type checking utilities
int types_compatible(DataType t1, const char *class1, DataType t2, const char *class2);
DataType get_result_type(OperatorType op, DataType t1, DataType t2);
int is_numeric_type(DataType type);
int is_valid_array_index_type(DataType type);

#endif // SYMBOL_TABLE_H