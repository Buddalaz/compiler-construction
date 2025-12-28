#include "codegen.h"
#include "symbol_table.h"
#include "ast.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

// Global context
static CodeGenContext *global_ctx = NULL;
static FILE *code_file = NULL;

// Register names (simplified - using virtual registers)
static const char *register_names[] = {
    "$t0", "$t1", "$t2", "$t3", "$t4", "$t5", "$t6", "$t7"};

// Initialize code generator
void init_codegen(const char *output_file)
{
    code_file = fopen(output_file, "w");
    if (!code_file)
    {
        fprintf(stderr, "Error: Cannot create output file %s\n", output_file);
        exit(1);
    }

    global_ctx = malloc(sizeof(CodeGenContext));
    global_ctx->output = code_file;
    global_ctx->stack_offset = 0;
    global_ctx->temp_count = 0;
    global_ctx->current_function = NULL;

    // Initialize register pool
    global_ctx->reg_pool = malloc(sizeof(RegisterPool));
    init_register_pool(global_ctx->reg_pool);

    // Initialize label generator
    global_ctx->labels = malloc(sizeof(LabelGenerator));
    global_ctx->labels->if_label_count = 0;
    global_ctx->labels->while_label_count = 0;
    global_ctx->labels->temp_label_count = 0;

    // Emit header
    emit(global_ctx, "# Generated Code");
    emit(global_ctx, "# Three-Address Code (TAC) Format");
    emit(global_ctx, "");
    emit(global_ctx, ".data");
    emit(global_ctx, "");
    emit(global_ctx, ".text");
    emit(global_ctx, ".globl main");
    emit(global_ctx, "");
}

void cleanup_codegen()
{
    if (code_file)
    {
        fclose(code_file);
        code_file = NULL;
    }

    if (global_ctx)
    {
        if (global_ctx->reg_pool)
            free(global_ctx->reg_pool);
        if (global_ctx->labels)
            free(global_ctx->labels);
        free(global_ctx);
        global_ctx = NULL;
    }
}

// Main code generation entry point
void generate_code(ASTNode *root)
{
    if (!root || !global_ctx)
    {
        fprintf(stderr, "Error: Invalid code generation context\n");
        return;
    }

    emit_comment(global_ctx, "Program starts here");
    gen_program(root, global_ctx);
    emit_comment(global_ctx, "Program ends");
}

// Generate code for program node
void gen_program(ASTNode *node, CodeGenContext *ctx)
{
    if (!node || node->type != NODE_PROG)
        return;

    // Process all children (classes, functions, etc.)
    for (int i = 0; i < node->num_children; i++)
    {
        ASTNode *child = node->children[i];
        if (!child)
            continue;

        if (child->type == NODE_LIST)
        {
            // Process list of declarations
            for (int j = 0; j < child->num_children; j++)
            {
                ASTNode *item = child->children[j];
                if (item->type == NODE_FUNC_DEF)
                {
                    gen_function(item, ctx);
                }
                else if (item->type == NODE_CLASS_DECL)
                {
                    emit_comment(ctx, "Class declaration (not generating code for class structure)");
                }
            }
        }
        else if (child->type == NODE_FUNC_DEF)
        {
            gen_function(child, ctx);
        }
    }
}

// Generate code for function definition
void gen_function(ASTNode *node, CodeGenContext *ctx)
{
    if (!node || node->type != NODE_FUNC_DEF)
        return;

    const char *func_name = node->data.func_def.name;
    int is_constructor = node->data.func_def.is_constructor;

    emit(ctx, "");
    emit_comment(ctx, is_constructor ? "Constructor definition" : "Function definition");
    emit_label(ctx, func_name);

    // Calculate frame size (simplified - just count local variables)
    int frame_size = 0;
    if (node->data.func_def.body)
    {
        frame_size = 16; // Base frame size
    }

    gen_prologue(ctx, func_name, frame_size);

    // Generate code for function body
    if (node->data.func_def.body)
    {
        ASTNode *body = node->data.func_def.body;
        if (body->type == NODE_STAT_BLOCK)
        {
            // Process statements in function body
            for (int i = 0; i < body->num_children; i++)
            {
                ASTNode *child = body->children[i];
                if (child && child->type == NODE_LIST)
                {
                    // List of statements/declarations
                    for (int j = 0; j < child->num_children; j++)
                    {
                        gen_statement(child->children[j], ctx);
                    }
                }
                else
                {
                    gen_statement(child, ctx);
                }
            }
        }
    }

    gen_epilogue(ctx);
    emit(ctx, "");
}

// Generate code for statement
void gen_statement(ASTNode *node, CodeGenContext *ctx)
{
    if (!node)
        return;

    switch (node->type)
    {
    case NODE_ASSIGN_STAT:
        gen_assignment(node, ctx);
        break;

    case NODE_IF_STAT:
        gen_if_statement(node, ctx);
        break;

    case NODE_WHILE_STAT:
        gen_while_statement(node, ctx);
        break;

    case NODE_RETURN_STAT:
        gen_return_statement(node, ctx);
        break;

    case NODE_WRITE_STAT:
    {
        emit_comment(ctx, "Write statement");
        char *temp = new_temp(ctx);
        if (node->data.write_stat.expr)
        {
            gen_expression(node->data.write_stat.expr, ctx, temp);
        }
        emit(ctx, "    write %s", temp);
        break;
    }

    case NODE_READ_STAT:
        emit_comment(ctx, "Read statement");
        if (node->data.read_stat.variable)
        {
            ASTNode *var = node->data.read_stat.variable;
            if (var->type == NODE_VARIABLE)
            {
                emit(ctx, "    read %s", var->data.variable.name);
            }
        }
        break;

    case NODE_FUNC_CALL_STAT:
    {
        emit_comment(ctx, "Function call statement");
        char *temp = new_temp(ctx);
        gen_function_call(node, ctx, temp);
        break;
    }

    case NODE_LOCAL_VAR_DECL:
        emit_comment(ctx, "Local variable declaration");
        if (node->data.var_decl.name)
        {
            const char *type_str = "unknown";
            switch (node->data.var_decl.data_type)
            {
            case TYPE_INTEGER:
                type_str = "integer";
                break;
            case TYPE_FLOAT:
                type_str = "float";
                break;
            case TYPE_VOID:
                type_str = "void";
                break;
            case TYPE_CLASS:
                type_str = "class";
                break;
            default:
                type_str = "unknown";
                break;
            }
            emit(ctx, "    # local %s : %s",
                 node->data.var_decl.name,
                 type_str);
        }
        break;

    case NODE_STAT_BLOCK:
    {
        // Process statements in block
        for (int i = 0; i < node->num_children; i++)
        {
            gen_statement(node->children[i], ctx);
        }
        break;
    }

    default:
        break;
    }
}

// Generate code for assignment
void gen_assignment(ASTNode *node, CodeGenContext *ctx)
{
    if (!node || node->type != NODE_ASSIGN_STAT)
        return;

    emit_comment(ctx, "Assignment statement");

    ASTNode *target = node->data.assign_stat.target;
    ASTNode *value = node->data.assign_stat.value;

    if (!target || !value)
        return;

    // Generate code for the right-hand side expression
    char *temp = new_temp(ctx);
    gen_expression(value, ctx, temp);

    // Generate code for the assignment
    if (target->type == NODE_VARIABLE)
    {
        const char *var_name = target->data.variable.name;

        // Check if it's an array access
        if (target->data.variable.indices &&
            target->data.variable.indices->type == NODE_LIST &&
            target->data.variable.indices->num_children > 0)
        {
            // Array assignment
            emit_comment(ctx, "Array element assignment");
            char *index_temp = new_temp(ctx);
            gen_expression(target->data.variable.indices->children[0], ctx, index_temp);
            emit(ctx, "    %s[%s] = %s", var_name, index_temp, temp);
        }
        else
        {
            // Simple variable assignment
            emit(ctx, "    %s = %s", var_name, temp);
        }
    }
}

// Generate code for expression
void gen_expression(ASTNode *node, CodeGenContext *ctx, char *result_reg)
{
    if (!node || !result_reg)
        return;

    switch (node->type)
    {
    case NODE_INT_LIT:
        emit(ctx, "    %s = %d", result_reg, node->data.int_lit.value);
        break;

    case NODE_FLOAT_LIT:
        emit(ctx, "    %s = %.2f", result_reg, node->data.float_lit.value);
        break;

    case NODE_VARIABLE:
    {
        const char *var_name = node->data.variable.name;

        // Check for array access
        if (node->data.variable.indices &&
            node->data.variable.indices->type == NODE_LIST &&
            node->data.variable.indices->num_children > 0)
        {
            char *index_temp = new_temp(ctx);
            gen_expression(node->data.variable.indices->children[0], ctx, index_temp);
            emit(ctx, "    %s = %s[%s]", result_reg, var_name, index_temp);
        }
        else
        {
            // Simple variable reference
            emit(ctx, "    %s = %s", result_reg, var_name);
        }
        break;
    }

    case NODE_BINARY_OP:
    {
        char *left_temp = new_temp(ctx);
        char *right_temp = new_temp(ctx);

        // Generate code for left operand
        if (node->data.binary_op.left)
        {
            gen_expression(node->data.binary_op.left, ctx, left_temp);
        }

        // Generate code for right operand
        if (node->data.binary_op.right)
        {
            gen_expression(node->data.binary_op.right, ctx, right_temp);
        }

        // Generate operation
        const char *op_str = "";
        switch (node->data.binary_op.op)
        {
        case OP_ADD:
            op_str = "+";
            break;
        case OP_SUB:
            op_str = "-";
            break;
        case OP_MULT:
            op_str = "*";
            break;
        case OP_DIV:
            op_str = "/";
            break;
        case OP_EQ:
            op_str = "==";
            break;
        case OP_NE:
            op_str = "!=";
            break;
        case OP_LT:
            op_str = "<";
            break;
        case OP_GT:
            op_str = ">";
            break;
        case OP_LE:
            op_str = "<=";
            break;
        case OP_GE:
            op_str = ">=";
            break;
        case OP_AND:
            op_str = "&&";
            break;
        case OP_OR:
            op_str = "||";
            break;
        default:
            op_str = "?";
            break;
        }

        emit(ctx, "    %s = %s %s %s", result_reg, left_temp, op_str, right_temp);
        break;
    }

    case NODE_UNARY_OP:
    {
        char *operand_temp = new_temp(ctx);
        if (node->data.unary_op.operand)
        {
            gen_expression(node->data.unary_op.operand, ctx, operand_temp);
        }

        const char *op_str = "";
        switch (node->data.unary_op.op)
        {
        case OP_NOT:
            op_str = "!";
            break;
        case OP_MINUS_SIGN:
            op_str = "-";
            break;
        case OP_PLUS_SIGN:
            op_str = "+";
            break;
        default:
            op_str = "";
            break;
        }

        emit(ctx, "    %s = %s%s", result_reg, op_str, operand_temp);
        break;
    }

    case NODE_FUNC_CALL:
        gen_function_call(node, ctx, result_reg);
        break;

    case NODE_REL_EXPR:
    {
        // Relational expression - treat as binary operation
        char *left_temp = new_temp(ctx);
        char *right_temp = new_temp(ctx);

        if (node->num_children >= 2)
        {
            gen_expression(node->children[0], ctx, left_temp);
            gen_expression(node->children[1], ctx, right_temp);
            emit(ctx, "    %s = %s < %s  # relational", result_reg, left_temp, right_temp);
        }
        break;
    }

    default:
        emit(ctx, "    %s = 0  # unknown expression type", result_reg);
        break;
    }
}

// Generate code for if statement
void gen_if_statement(ASTNode *node, CodeGenContext *ctx)
{
    if (!node || node->type != NODE_IF_STAT)
        return;

    emit_comment(ctx, "If statement");

    char *else_label = new_label(ctx, "else");
    char *end_label = new_label(ctx, "endif");
    char *cond_temp = new_temp(ctx);

    // Generate condition
    if (node->data.if_stat.condition)
    {
        gen_expression(node->data.if_stat.condition, ctx, cond_temp);
    }

    // Branch if false
    emit(ctx, "    if_false %s goto %s", cond_temp, else_label);

    // Then block
    if (node->data.if_stat.then_block)
    {
        gen_statement(node->data.if_stat.then_block, ctx);
    }

    emit(ctx, "    goto %s", end_label);

    // Else block
    emit_label(ctx, else_label);
    if (node->data.if_stat.else_block)
    {
        gen_statement(node->data.if_stat.else_block, ctx);
    }

    emit_label(ctx, end_label);
}

// Generate code for while statement
void gen_while_statement(ASTNode *node, CodeGenContext *ctx)
{
    if (!node || node->type != NODE_WHILE_STAT)
        return;

    emit_comment(ctx, "While loop");

    char *start_label = new_label(ctx, "while_start");
    char *end_label = new_label(ctx, "while_end");
    char *cond_temp = new_temp(ctx);

    emit_label(ctx, start_label);

    // Generate condition
    if (node->data.while_stat.condition)
    {
        gen_expression(node->data.while_stat.condition, ctx, cond_temp);
    }

    // Branch if false
    emit(ctx, "    if_false %s goto %s", cond_temp, end_label);

    // Loop body
    if (node->data.while_stat.body)
    {
        gen_statement(node->data.while_stat.body, ctx);
    }

    emit(ctx, "    goto %s", start_label);
    emit_label(ctx, end_label);
}

// Generate code for function call
void gen_function_call(ASTNode *node, CodeGenContext *ctx, char *result_reg)
{
    if (!node)
        return;

    const char *func_name = NULL;
    ASTNode *args = NULL;

    if (node->type == NODE_FUNC_CALL)
    {
        func_name = node->data.func_call.name;
        args = node->data.func_call.args;
    }
    else if (node->type == NODE_FUNC_CALL_STAT)
    {
        func_name = node->data.func_call.name;
        args = node->data.func_call.args;
    }

    if (!func_name)
        return;

    emit_comment(ctx, "Function call");

    // Push arguments
    if (args && args->type == NODE_LIST)
    {
        for (int i = 0; i < args->num_children; i++)
        {
            char *arg_temp = new_temp(ctx);
            gen_expression(args->children[i], ctx, arg_temp);
            emit(ctx, "    param %s", arg_temp);
        }
    }

    // Call function
    emit(ctx, "    %s = call %s", result_reg, func_name);
}

// Generate code for return statement
void gen_return_statement(ASTNode *node, CodeGenContext *ctx)
{
    if (!node || node->type != NODE_RETURN_STAT)
        return;

    emit_comment(ctx, "Return statement");

    if (node->data.return_stat.expr)
    {
        char *temp = new_temp(ctx);
        gen_expression(node->data.return_stat.expr, ctx, temp);
        emit(ctx, "    return %s", temp);
    }
    else
    {
        emit(ctx, "    return");
    }
}

// Generate function prologue
void gen_prologue(CodeGenContext *ctx, const char *func_name, int frame_size)
{
    emit_comment(ctx, "Function prologue");
    emit(ctx, "    push $fp");
    emit(ctx, "    $fp = $sp");
    emit(ctx, "    $sp = $sp - %d", frame_size);
}

// Generate function epilogue
void gen_epilogue(CodeGenContext *ctx)
{
    emit_comment(ctx, "Function epilogue");
    emit(ctx, "    $sp = $fp");
    emit(ctx, "    pop $fp");
    emit(ctx, "    return");
}

// Label generation
char *new_label(CodeGenContext *ctx, const char *prefix)
{
    static char label[64];
    snprintf(label, sizeof(label), "%s_%d", prefix, ctx->labels->temp_label_count++);
    return strdup(label);
}

char *new_temp(CodeGenContext *ctx)
{
    static char temp[32];
    snprintf(temp, sizeof(temp), "t%d", ctx->temp_count++);
    return strdup(temp);
}

// Register management
void init_register_pool(RegisterPool *pool)
{
    pool->use_counter = 0;
    for (int i = 0; i < MAX_REGISTERS; i++)
    {
        pool->regs[i].name = strdup(register_names[i]);
        pool->regs[i].in_use = 0;
        pool->regs[i].last_used = 0;
    }
}

char *allocate_register(RegisterPool *pool)
{
    // Find free register
    for (int i = 0; i < MAX_REGISTERS; i++)
    {
        if (!pool->regs[i].in_use)
        {
            pool->regs[i].in_use = 1;
            pool->regs[i].last_used = pool->use_counter++;
            return pool->regs[i].name;
        }
    }

    // No free register - would need spilling in real implementation
    return strdup("$t0"); // Fallback
}

void free_register(RegisterPool *pool, const char *reg)
{
    for (int i = 0; i < MAX_REGISTERS; i++)
    {
        if (strcmp(pool->regs[i].name, reg) == 0)
        {
            pool->regs[i].in_use = 0;
            return;
        }
    }
}

void free_all_registers(RegisterPool *pool)
{
    for (int i = 0; i < MAX_REGISTERS; i++)
    {
        pool->regs[i].in_use = 0;
    }
}

// Assembly output helpers
void emit(CodeGenContext *ctx, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    vfprintf(ctx->output, format, args);
    va_end(args);
    fprintf(ctx->output, "\n");
    fflush(ctx->output);
}

void emit_comment(CodeGenContext *ctx, const char *comment)
{
    fprintf(ctx->output, "    # %s\n", comment);
    fflush(ctx->output);
}

void emit_label(CodeGenContext *ctx, const char *label)
{
    fprintf(ctx->output, "%s:\n", label);
    fflush(ctx->output);
}

// Helper functions (stubs - would need full implementation)
void compute_offsets(Scope *scope)
{
    // Would compute stack offsets for variables
    // Not fully implemented in this version
}

int get_variable_offset(const char *var_name)
{
    // Would look up variable offset in symbol table
    // Not fully implemented in this version
    return 0;
}