#include "symbol_table.h"
#include <string.h>

Scope *global_scope = NULL;
Scope *current_scope = NULL;

// Initialize symbol table
void init_symbol_table() {
    global_scope = create_scope(SCOPE_GLOBAL, "global", NULL);
    current_scope = global_scope;
}

// Hash function
unsigned int hash(const char *str) {
    unsigned int hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c;
    return hash % HASH_TABLE_SIZE;
}

// Create a new scope
Scope* create_scope(ScopeType type, const char *name, Scope *parent) {
    // Add debug output
    printf("DEBUG: Attempting to create scope - type=%d, name=%s\n", 
           type, name ? name : "NULL");
    
    Scope *scope = malloc(sizeof(Scope));
    if (!scope) {
        fprintf(stderr, "Memory allocation failed for scope\n");
        fprintf(stderr, "DEBUG: Failed to allocate %zu bytes\n", sizeof(Scope));
        exit(1);
    }
    
    printf("DEBUG: Scope created successfully at %p\n", (void*)scope);
    
    scope->type = type;
    scope->name = name ? strdup(name) : NULL;
    
    if (name && !scope->name) {
        fprintf(stderr, "DEBUG: strdup failed for name: %s\n", name);
        free(scope);
        exit(1);
    }
    
    scope->parent = parent;
    scope->next_sibling = NULL;
    scope->first_child = NULL;
    scope->owner = NULL;
    
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        scope->symbol_table[i] = NULL;
    }
    
    // Add as child to parent
    if (parent) {
        printf("DEBUG: Adding scope as child to parent %p\n", (void*)parent);
        if (parent->first_child == NULL) {
            parent->first_child = scope;
        } else {
            Scope *sibling = parent->first_child;
            while (sibling->next_sibling) {
                sibling = sibling->next_sibling;
            }
            sibling->next_sibling = scope;
        }
    }
    
    printf("DEBUG: Scope setup complete\n");
    return scope;
}

// Enter a scope
void enter_scope(Scope *scope) {
    current_scope = scope;
}

// Exit current scope
void exit_scope() {
    if (current_scope && current_scope->parent) {
        current_scope = current_scope->parent;
    }
}

// Lookup symbol in scope hierarchy
SymbolEntry* lookup_symbol(const char *name, Scope *scope) {
    if (!scope) return NULL;
    
    unsigned int index = hash(name);
    SymbolEntry *entry = scope->symbol_table[index];
    
    while (entry) {
        if (strcmp(entry->name, name) == 0) {
            return entry;
        }
        entry = entry->next;
    }
    
    // Search in parent scope
    return lookup_symbol(name, scope->parent);
}

// Lookup symbol only in current scope
SymbolEntry* lookup_symbol_current_scope_only(const char *name) {
    if (!current_scope) return NULL;
    
    unsigned int index = hash(name);
    SymbolEntry *entry = current_scope->symbol_table[index];
    
    while (entry) {
        if (strcmp(entry->name, name) == 0) {
            return entry;
        }
        entry = entry->next;
    }
    
    return NULL;
}

// Lookup symbol in a specific class
SymbolEntry* lookup_symbol_in_class(const char *name, const char *class_name) {
    // First find the class
    SymbolEntry *class_entry = lookup_symbol(class_name, current_scope);
    if (!class_entry || class_entry->kind != SYM_CLASS) {
        return NULL;
    }
    
    // Search in class scope
    if (class_entry->class_scope) {
        unsigned int index = hash(name);
        SymbolEntry *entry = class_entry->class_scope->symbol_table[index];
        
        while (entry) {
            if (strcmp(entry->name, name) == 0) {
                return entry;
            }
            entry = entry->next;
        }
    }
    
    // Search in parent classes
    for (int i = 0; i < class_entry->parent_count; i++) {
        SymbolEntry *found = lookup_symbol_in_class(name, class_entry->parent_classes[i]);
        if (found) return found;
    }
    
    return NULL;
}

// Insert a symbol into current scope
SymbolEntry* insert_symbol(const char *name, SymbolKind kind, DataType type, int line, int col) {
    if (!current_scope) return NULL;
    
    unsigned int index = hash(name);
    
    // Create new entry
    SymbolEntry *entry = (SymbolEntry*)malloc(sizeof(SymbolEntry));
    if (!entry) {
        fprintf(stderr, "Memory allocation failed for symbol entry\n");
        exit(1);
    }
    
    entry->name = strdup(name);
    entry->kind = kind;
    entry->type = type;
    entry->class_type = NULL;
    entry->array_dims = 0;
    entry->array_sizes = NULL;
    entry->params = NULL;
    entry->next_param = NULL;
    entry->param_count = 0;
    entry->return_type = TYPE_UNKNOWN;
    entry->return_class_type = NULL;
    entry->class_scope = NULL;
    entry->parent_classes = NULL;
    entry->parent_count = 0;
    entry->visibility = VIS_PUBLIC;
    entry->line_num = line;
    entry->col_num = col;
    entry->defined = 0;
    
    // Insert at beginning of chain
    entry->next = current_scope->symbol_table[index];
    current_scope->symbol_table[index] = entry;
    
    return entry;
}

// Insert a variable
SymbolEntry* insert_variable(const char *name, DataType type, const char *class_type, 
                              int array_dims, int line, int col) {
    SymbolEntry *entry = insert_symbol(name, SYM_VARIABLE, type, line, col);
    if (entry) {
        entry->class_type = class_type ? strdup(class_type) : NULL;
        entry->array_dims = array_dims;
        if (array_dims > 0) {
            entry->array_sizes = (int*)calloc(array_dims, sizeof(int));
        }
    }
    return entry;
}

// Insert a function
SymbolEntry* insert_function(const char *name, DataType return_type, 
                              const char *return_class_type, int line, int col) {
    SymbolEntry *entry = insert_symbol(name, SYM_FUNCTION, TYPE_VOID, line, col);
    if (entry) {
        entry->return_type = return_type;
        entry->return_class_type = return_class_type ? strdup(return_class_type) : NULL;
    }
    return entry;
}

// Insert a class
SymbolEntry* insert_class(const char *name, int line, int col) {
    SymbolEntry *entry = insert_symbol(name, SYM_CLASS, TYPE_CLASS, line, col);
    if (entry) {
        entry->class_scope = create_scope(SCOPE_CLASS, name, current_scope);
        entry->class_scope->owner = entry;
    }
    return entry;
}

// Add parameter to function
int add_parameter(SymbolEntry *func, const char *param_name, DataType param_type, 
                  const char *class_type, int array_dims, int line, int col) {
    if (!func || func->kind != SYM_FUNCTION) return 0;
    
    SymbolEntry *param = (SymbolEntry*)malloc(sizeof(SymbolEntry));
    if (!param) return 0;
    
    param->name = strdup(param_name);
    param->kind = SYM_PARAMETER;
    param->type = param_type;
    param->class_type = class_type ? strdup(class_type) : NULL;
    param->array_dims = array_dims;
    param->line_num = line;
    param->col_num = col;
    param->next_param = NULL;
    
    // Add to parameter list
    if (func->params == NULL) {
        func->params = param;
    } else {
        SymbolEntry *last = func->params;
        while (last->next_param) {
            last = last->next_param;
        }
        last->next_param = param;
    }
    func->param_count++;
    
    return 1;
}

// Add parent class
int add_parent_class(SymbolEntry *class_entry, const char *parent_name) {
    if (!class_entry || class_entry->kind != SYM_CLASS) return 0;
    
    class_entry->parent_count++;
    class_entry->parent_classes = (char**)realloc(class_entry->parent_classes, 
                                                    class_entry->parent_count * sizeof(char*));
    class_entry->parent_classes[class_entry->parent_count - 1] = strdup(parent_name);
    
    return 1;
}

// Print symbol table
void print_symbol_table(FILE *output) {
    fprintf(output, "\n========== SYMBOL TABLE ==========\n");
    print_scope(global_scope, 0, output);
    fprintf(output, "==================================\n\n");
}

// Print scope recursively
void print_scope(Scope *scope, int indent, FILE *output) {
    if (!scope) return;
    
    for (int i = 0; i < indent; i++) fprintf(output, "  ");
    fprintf(output, "Scope: %s (%s)\n", scope->name ? scope->name : "unnamed",
            scope->type == SCOPE_GLOBAL ? "GLOBAL" :
            scope->type == SCOPE_CLASS ? "CLASS" :
            scope->type == SCOPE_FUNCTION ? "FUNCTION" : "BLOCK");
    
    // Print symbols in this scope
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        SymbolEntry *entry = scope->symbol_table[i];
        while (entry) {
            for (int j = 0; j < indent + 1; j++) fprintf(output, "  ");
            print_symbol_entry(entry, output);
            entry = entry->next;
        }
    }
    
    // Print child scopes
    Scope *child = scope->first_child;
    while (child) {
        print_scope(child, indent + 1, output);
        child = child->next_sibling;
    }
}

// Print symbol entry
void print_symbol_entry(SymbolEntry *entry, FILE *output) {
    fprintf(output, "%-15s | ", entry->name);
    
    switch(entry->kind) {
        case SYM_VARIABLE:
            fprintf(output, "Variable    | ");
            break;
        case SYM_PARAMETER:
            fprintf(output, "Parameter   | ");
            break;
        case SYM_FUNCTION:
            fprintf(output, "Function    | ");
            break;
        case SYM_CLASS:
            fprintf(output, "Class       | ");
            break;
        case SYM_ATTRIBUTE:
            fprintf(output, "Attribute   | ");
            break;
    }
    
    fprintf(output, "%-10s", data_type_to_string(entry->type));
    
    if (entry->class_type) {
        fprintf(output, "(%s)", entry->class_type);
    }
    
    if (entry->array_dims > 0) {
        fprintf(output, " [array:%d]", entry->array_dims);
    }
    
    if (entry->kind == SYM_FUNCTION) {
        fprintf(output, " -> %s", data_type_to_string(entry->return_type));
        fprintf(output, " (params:%d)", entry->param_count);
    }
    
    fprintf(output, " | Line %d\n", entry->line_num);
}

// Type compatibility checking
int types_compatible(DataType t1, const char *class1, DataType t2, const char *class2) {
    // Exact match
    if (t1 == t2) {
        if (t1 == TYPE_CLASS && class1 && class2) {
            return strcmp(class1, class2) == 0;
        }
        return 1;
    }
    
    // Integer and float are compatible (with implicit conversion)
    if ((t1 == TYPE_INTEGER && t2 == TYPE_FLOAT) ||
        (t1 == TYPE_FLOAT && t2 == TYPE_INTEGER)) {
        return 1;
    }
    
    // Check inheritance (simplified - would need full implementation)
    if (t1 == TYPE_CLASS && t2 == TYPE_CLASS && class1 && class2) {
        // Would check if class2 inherits from class1
        return 0;
    }
    
    return 0;
}

// Get result type of operation
DataType get_result_type(OperatorType op, DataType t1, DataType t2) {
    // Relational operators always return integer (treated as boolean)
    if (op == OP_EQ || op == OP_NE || op == OP_LT || 
        op == OP_GT || op == OP_LE || op == OP_GE) {
        if (is_numeric_type(t1) && is_numeric_type(t2)) {
            return TYPE_INTEGER;
        }
        return TYPE_ERROR;
    }
    
    // Logical operators
    if (op == OP_AND || op == OP_OR) {
        if (is_numeric_type(t1) && is_numeric_type(t2)) {
            return TYPE_INTEGER;
        }
        return TYPE_ERROR;
    }
    
    // Arithmetic operators
    if (op == OP_ADD || op == OP_SUB || op == OP_MULT || op == OP_DIV) {
        if (t1 == TYPE_FLOAT || t2 == TYPE_FLOAT) {
            return TYPE_FLOAT;
        }
        if (t1 == TYPE_INTEGER && t2 == TYPE_INTEGER) {
            return TYPE_INTEGER;
        }
        return TYPE_ERROR;
    }
    
    return TYPE_ERROR;
}

// Check if type is numeric
int is_numeric_type(DataType type) {
    return type == TYPE_INTEGER || type == TYPE_FLOAT;
}

// Check if type is valid for array indexing
int is_valid_array_index_type(DataType type) {
    return type == TYPE_INTEGER;
}

// Cleanup symbol table
void cleanup_symbol_table() {
    // Would implement proper cleanup here
    // Free all scopes and symbol entries
}