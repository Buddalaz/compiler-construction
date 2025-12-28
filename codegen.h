#ifndef CODEGEN_H
#define CODEGEN_H

#include "ast.h"
#include "symbol_table.h"
#include <stdio.h>

// Register management
#define MAX_REGISTERS 8

typedef struct {
    char *name;
    int in_use;
    int last_used;  // For LRU spilling
} Register;

typedef struct {
    Register regs[MAX_REGISTERS];
    int use_counter;
} RegisterPool;

// Label generation
typedef struct {
    int if_label_count;
    int while_label_count;
    int temp_label_count;
} LabelGenerator;

// Code generation context
typedef struct {
    FILE *output;
    RegisterPool *reg_pool;
    LabelGenerator *labels;
    SymbolEntry *current_function;
    int stack_offset;
    int temp_count;
} CodeGenContext;

// Initialize code generator
void init_codegen(const char *output_file);
void cleanup_codegen();

// Main code generation function
void generate_code(ASTNode *root);

// Code generation for different node types
void gen_program(ASTNode *node, CodeGenContext *ctx);
void gen_function(ASTNode *node, CodeGenContext *ctx);
void gen_statement(ASTNode *node, CodeGenContext *ctx);
void gen_expression(ASTNode *node, CodeGenContext *ctx, char *result_reg);
void gen_assignment(ASTNode *node, CodeGenContext *ctx);
void gen_if_statement(ASTNode *node, CodeGenContext *ctx);
void gen_while_statement(ASTNode *node, CodeGenContext *ctx);
void gen_function_call(ASTNode *node, CodeGenContext *ctx, char *result_reg);
void gen_return_statement(ASTNode *node, CodeGenContext *ctx);

// Helper functions
void gen_prologue(CodeGenContext *ctx, const char *func_name, int frame_size);
void gen_epilogue(CodeGenContext *ctx);
void compute_offsets(Scope *scope);
int get_variable_offset(const char *var_name);
char* new_label(CodeGenContext *ctx, const char *prefix);
char* new_temp(CodeGenContext *ctx);

// Register management
void init_register_pool(RegisterPool *pool);
char* allocate_register(RegisterPool *pool);
void free_register(RegisterPool *pool, const char *reg);
void free_all_registers(RegisterPool *pool);

// Assembly output helpers
void emit(CodeGenContext *ctx, const char *format, ...);
void emit_comment(CodeGenContext *ctx, const char *comment);
void emit_label(CodeGenContext *ctx, const char *label);

#endif // CODEGEN_H