#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "ast.h"
#include "symbol_table.h"
#include <stdio.h>

// Error and warning tracking
typedef struct {
    char *message;
    int line_num;
    int col_num;
    int is_warning;
} SemanticMessage;

typedef struct {
    SemanticMessage *messages;
    int count;
    int capacity;
    int error_count;
    int warning_count;
} SemanticReport;

// Global semantic report
extern SemanticReport *semantic_report;
extern FILE *semantic_error_file;

// Initialize semantic analyzer
void init_semantic_analyzer();
void cleanup_semantic_analyzer();

// Error reporting
void report_error(const char *format, int line, int col, ...);
void report_warning(const char *format, int line, int col, ...);
void print_semantic_report(FILE *output);

// Main semantic analysis phases
int analyze_program(ASTNode *root);

// Phase 1: Build symbol table
void build_symbol_table(ASTNode *node);
void process_class_decl(ASTNode *node);
void process_impl_def(ASTNode *node);
void process_func_def(ASTNode *node);
void process_var_decl(ASTNode *node, SymbolKind kind);

// Phase 2: Type checking
void type_check(ASTNode *node);
DataType check_expression(ASTNode *node);
DataType check_variable(ASTNode *node);
DataType check_function_call(ASTNode *node);
void check_statement(ASTNode *node);
void check_assignment(ASTNode *node);
void check_if_statement(ASTNode *node);
void check_while_statement(ASTNode *node);
void check_return_statement(ASTNode *node);

// Validation helpers
int validate_array_access(ASTNode *var_node, SymbolEntry *symbol);
int validate_function_call(ASTNode *call_node, SymbolEntry *func);
int check_main_function();
int check_circular_inheritance(SymbolEntry *class_entry);

// Utility functions
DataType get_type_from_node(ASTNode *type_node);
char* get_class_name_from_type_node(ASTNode *type_node);
SymbolEntry* get_current_function();
SymbolEntry* get_current_class();

#endif // SEMANTIC_H