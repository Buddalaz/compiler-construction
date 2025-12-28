#include "semantic.h"
#include <stdarg.h>
#include <string.h>

SemanticReport *semantic_report = NULL;
FILE *semantic_error_file = NULL;

// Initialize semantic analyzer
void init_semantic_analyzer() {
    semantic_report = (SemanticReport*)malloc(sizeof(SemanticReport));
    semantic_report->messages = NULL;
    semantic_report->count = 0;
    semantic_report->capacity = 0;
    semantic_report->error_count = 0;
    semantic_report->warning_count = 0;
    
    init_symbol_table();
    
    semantic_error_file = fopen("semantic_errors.txt", "w");
    if (!semantic_error_file) {
        fprintf(stderr, "Failed to create semantic error file\n");
    } else {
        fprintf(semantic_error_file, "SEMANTIC ANALYSIS REPORT\n");
        fprintf(semantic_error_file, "========================\n\n");
    }
}

// Report error
void report_error(const char *format, int line, int col, ...) {
    if (!semantic_report) return;
    
    // Expand capacity if needed
    if (semantic_report->count >= semantic_report->capacity) {
        semantic_report->capacity = (semantic_report->capacity == 0) ? 10 : semantic_report->capacity * 2;
        semantic_report->messages = (SemanticMessage*)realloc(semantic_report->messages,
                                     semantic_report->capacity * sizeof(SemanticMessage));
    }
    
    SemanticMessage *msg = &semantic_report->messages[semantic_report->count];
    msg->line_num = line;
    msg->col_num = col;
    msg->is_warning = 0;
    
    char buffer[1024];
    va_list args;
    va_start(args, col);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    
    msg->message = strdup(buffer);
    semantic_report->count++;
    semantic_report->error_count++;
    
    // Also print to file
    if (semantic_error_file) {
        fprintf(semantic_error_file, "ERROR [Line %d, Col %d]: %s\n", line, col, buffer);
        fflush(semantic_error_file);
    }
}

// Report warning
void report_warning(const char *format, int line, int col, ...) {
    if (!semantic_report) return;
    
    if (semantic_report->count >= semantic_report->capacity) {
        semantic_report->capacity = (semantic_report->capacity == 0) ? 10 : semantic_report->capacity * 2;
        semantic_report->messages = (SemanticMessage*)realloc(semantic_report->messages,
                                     semantic_report->capacity * sizeof(SemanticMessage));
    }
    
    SemanticMessage *msg = &semantic_report->messages[semantic_report->count];
    msg->line_num = line;
    msg->col_num = col;
    msg->is_warning = 1;
    
    char buffer[1024];
    va_list args;
    va_start(args, col);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    
    msg->message = strdup(buffer);
    semantic_report->count++;
    semantic_report->warning_count++;
    
    if (semantic_error_file) {
        fprintf(semantic_error_file, "WARNING [Line %d, Col %d]: %s\n", line, col, buffer);
        fflush(semantic_error_file);
    }
}

// Print semantic report
void print_semantic_report(FILE *output) {
    if (!semantic_report) return;
    
    fprintf(output, "\n========== SEMANTIC ANALYSIS SUMMARY ==========\n");
    fprintf(output, "Total Errors: %d\n", semantic_report->error_count);
    fprintf(output, "Total Warnings: %d\n", semantic_report->warning_count);
    fprintf(output, "===============================================\n");
    
    if (semantic_error_file) {
        fprintf(semantic_error_file, "\n========== SUMMARY ==========\n");
        fprintf(semantic_error_file, "Total Errors: %d\n", semantic_report->error_count);
        fprintf(semantic_error_file, "Total Warnings: %d\n", semantic_report->warning_count);
        fprintf(semantic_error_file, "=============================\n");
    }
}

// Main semantic analysis
int analyze_program(ASTNode *root) {
    if (!root) return 0;
    
    printf("Starting semantic analysis...\n");
    
    // Phase 1: Build symbol table
    printf("Phase 1: Building symbol table...\n");
    build_symbol_table(root);
    
    // Check for main function (optional for this language)
    // check_main_function();
    
    // Phase 2: Type checking
    printf("Phase 2: Type checking...\n");
    current_scope = global_scope;  // Reset to global scope
    type_check(root);
    
    // Print results
    print_semantic_report(stdout);
    
    if (semantic_error_file) {
        fprintf(semantic_error_file, "\n");
        print_symbol_table(semantic_error_file);
    }
    
    return semantic_report->error_count == 0;
}

// Build symbol table - recursive traversal
void build_symbol_table(ASTNode *node) {
    if (!node) return;
    
    switch(node->type) {
        case NODE_PROG:
            // Process all top-level declarations
            for (int i = 0; i < node->num_children; i++) {
                build_symbol_table(node->children[i]);
            }
            break;
            
        case NODE_CLASS_DECL:
            process_class_decl(node);
            break;
            
        case NODE_IMPL_DEF:
            process_impl_def(node);
            break;
            
        case NODE_FUNC_DEF:
            process_func_def(node);
            break;
            
        case NODE_LOCAL_VAR_DECL:
            process_var_decl(node, SYM_VARIABLE);
            break;
            
        case NODE_ATTRIBUTE_DECL:
            process_var_decl(node, SYM_ATTRIBUTE);
            break;
            
        default:
            // Recursively process children
            for (int i = 0; i < node->num_children; i++) {
                build_symbol_table(node->children[i]);
            }
            break;
    }
}

// Process class declaration
void process_class_decl(ASTNode *node) {
    if (!node || node->type != NODE_CLASS_DECL) return;
    
    char *class_name = node->data.class_decl.name;
    
    // Check for duplicate class declaration
    SymbolEntry *existing = lookup_symbol_current_scope_only(class_name);
    if (existing) {
        report_error("Class '%s' already declared at line %d", 
                     node->line_num, node->col_num, class_name, existing->line_num);
        return;
    }
    
    // Insert class into symbol table
    SymbolEntry *class_entry = insert_class(class_name, node->line_num, node->col_num);
    node->symbol_entry = class_entry;
    
    // Process parent classes (inheritance)
    if (node->data.class_decl.parent_classes) {
        ASTNode *parent_list = node->data.class_decl.parent_classes;
        for (int i = 0; i < parent_list->num_children; i++) {
            ASTNode *parent_node = parent_list->children[i];
            if (parent_node->type == NODE_VARIABLE) {
                add_parent_class(class_entry, parent_node->data.variable.name);
            }
        }
    }
    
    // Enter class scope to process members
    enter_scope(class_entry->class_scope);
    
    // Process member declarations
    if (node->data.class_decl.members) {
        build_symbol_table(node->data.class_decl.members);
    }
    
    exit_scope();
}

// Process implementation definition
void process_impl_def(ASTNode *node) {
    if (!node || node->type != NODE_IMPL_DEF) return;
    
    // Implementation defines methods for a class
    // Find the class and enter its scope
    ASTNode *class_id_node = node->children[0];  // Assuming first child is class identifier
    
    if (class_id_node && class_id_node->type == NODE_VARIABLE) {
        char *class_name = class_id_node->data.variable.name;
        SymbolEntry *class_entry = lookup_symbol(class_name, current_scope);
        
        if (!class_entry || class_entry->kind != SYM_CLASS) {
            report_error("Implementation for undefined class '%s'", 
                         node->line_num, node->col_num, class_name);
            return;
        }
        
        // Enter class scope
        enter_scope(class_entry->class_scope);
        
        // Process function definitions
        for (int i = 0; i < node->num_children; i++) {
            if (node->children[i]->type == NODE_FUNC_DEF) {
                build_symbol_table(node->children[i]);
            }
        }
        
        exit_scope();
    }
}

// Process function definition
void process_func_def(ASTNode *node) {
    if (!node || node->type != NODE_FUNC_DEF) return;
    
    char *func_name = node->data.func_def.name;
    int is_constructor = node->data.func_def.is_constructor;
    
    // Get return type
    DataType return_type = TYPE_VOID;
    char *return_class_type = NULL;
    
    if (!is_constructor && node->data.func_def.return_type) {
        return_type = get_type_from_node(node->data.func_def.return_type);
        return_class_type = get_class_name_from_type_node(node->data.func_def.return_type);
    }
    
    // Check for duplicate function in current scope
    SymbolEntry *existing = lookup_symbol_current_scope_only(func_name);
    if (existing && existing->kind == SYM_FUNCTION) {
        if (existing->defined) {
            report_error("Function '%s' already defined at line %d", 
                         node->line_num, node->col_num, func_name, existing->line_num);
            return;
        } else {
            // This is the definition of a previously declared function
            existing->defined = 1;
            node->symbol_entry = existing;
        }
    } else {
        // Insert new function
        SymbolEntry *func_entry = insert_function(func_name, return_type, 
                                                   return_class_type, node->line_num, node->col_num);
        func_entry->defined = 1;
        node->symbol_entry = func_entry;
    }
    
    // Create function scope
    Scope *func_scope = create_scope(SCOPE_FUNCTION, func_name, current_scope);
    func_scope->owner = (SymbolEntry*)node->symbol_entry;
    enter_scope(func_scope);
    
    // Process parameters
    if (node->data.func_def.params) {
        ASTNode *params = node->data.func_def.params;
        for (int i = 0; i < params->num_children; i++) {
            ASTNode *param = params->children[i];
            if (param->type == NODE_PARAM_DECL) {
                process_var_decl(param, SYM_PARAMETER);
                
                // Also add to function's parameter list
                SymbolEntry *func = (SymbolEntry*)node->symbol_entry;
                if (func && param->symbol_entry) {
                    SymbolEntry *param_sym = (SymbolEntry*)param->symbol_entry;
                    add_parameter(func, param_sym->name, param_sym->type,
                                  param_sym->class_type, param_sym->array_dims,
                                  param->line_num, param->col_num);
                }
            }
        }
    }
    
    // Process function body
    if (node->data.func_def.body) {
        build_symbol_table(node->data.func_def.body);
    }
    
    exit_scope();
}

// Process variable declaration
void process_var_decl(ASTNode *node, SymbolKind kind) {
    if (!node) return;
    
    char *var_name = node->data.var_decl.name;
    DataType var_type = node->data.var_decl.data_type;
    char *class_type = NULL;
    int array_dims = node->data.var_decl.array_dims;
    
    // Get class type if it's a user-defined type
    if (var_type == TYPE_CLASS && node->data.var_decl.class_name) {
        class_type = node->data.var_decl.class_name->data.variable.name;
        
        // Verify class exists
        SymbolEntry *class_entry = lookup_symbol(class_type, current_scope);
        if (!class_entry || class_entry->kind != SYM_CLASS) {
            report_error("Undefined type '%s'", node->line_num, node->col_num, class_type);
        }
    }
    
    // Check for duplicate declaration in current scope
    SymbolEntry *existing = lookup_symbol_current_scope_only(var_name);
    if (existing) {
        report_error("Variable '%s' already declared at line %d", 
                     node->line_num, node->col_num, var_name, existing->line_num);
        return;
    }
    
    // Insert variable
    SymbolEntry *var_entry = insert_variable(var_name, var_type, class_type, 
                                              array_dims, node->line_num, node->col_num);
    var_entry->kind = kind;
    node->symbol_entry = var_entry;
}

// Type checking - recursive traversal
void type_check(ASTNode *node) {
    if (!node) return;
    
    switch(node->type) {
        case NODE_ASSIGN_STAT:
            check_assignment(node);
            break;
            
        case NODE_IF_STAT:
            check_if_statement(node);
            break;
            
        case NODE_WHILE_STAT:
            check_while_statement(node);
            break;
            
        case NODE_RETURN_STAT:
            check_return_statement(node);
            break;
            
        case NODE_WRITE_STAT:
        case NODE_READ_STAT:
            check_statement(node);
            break;
            
        case NODE_FUNC_CALL_STAT:
            check_function_call(node);
            break;
            
        case NODE_FUNC_DEF:
            // Enter function scope for type checking body
            if (node->symbol_entry) {
                SymbolEntry *func = (SymbolEntry*)node->symbol_entry;
                // Find function scope
                Scope *child = current_scope->first_child;
                while (child) {
                    if (child->owner == func) {
                        enter_scope(child);
                        type_check(node->data.func_def.body);
                        exit_scope();
                        break;
                    }
                    child = child->next_sibling;
                }
            }
            break;
            
        case NODE_CLASS_DECL:
            // Enter class scope
            if (node->symbol_entry) {
                SymbolEntry *class_entry = (SymbolEntry*)node->symbol_entry;
                enter_scope(class_entry->class_scope);
                type_check(node->data.class_decl.members);
                exit_scope();
            }
            break;
            
        default:
            // Recursively check children
            for (int i = 0; i < node->num_children; i++) {
                type_check(node->children[i]);
            }
            break;
    }
}

// Check expression and return type
DataType check_expression(ASTNode *node) {
    if (!node) return TYPE_ERROR;
    
    switch(node->type) {
        case NODE_INT_LIT:
            node->eval_type = TYPE_INTEGER;
            return TYPE_INTEGER;
            
        case NODE_FLOAT_LIT:
            node->eval_type = TYPE_FLOAT;
            return TYPE_FLOAT;
            
        case NODE_VARIABLE:
            return check_variable(node);
            
        case NODE_FUNC_CALL:
            return check_function_call(node);
            
        case NODE_BINARY_OP: {
            DataType left_type = check_expression(node->data.binary_op.left);
            DataType right_type = check_expression(node->data.binary_op.right);
            
            DataType result_type = get_result_type(node->data.binary_op.op, 
                                                    left_type, right_type);
            
            if (result_type == TYPE_ERROR) {
                report_error("Type mismatch in binary operation: %s %s %s", 
                             node->line_num, node->col_num,
                             data_type_to_string(left_type),
                             operator_to_string(node->data.binary_op.op),
                             data_type_to_string(right_type));
            }
            
            node->eval_type = result_type;
            return result_type;
        }
            
        case NODE_UNARY_OP: {
            DataType operand_type = check_expression(node->data.unary_op.operand);
            
            if (node->data.unary_op.op == OP_NOT) {
                if (!is_numeric_type(operand_type)) {
                    report_error("'not' operator requires numeric type", 
                                 node->line_num, node->col_num);
                    node->eval_type = TYPE_ERROR;
                    return TYPE_ERROR;
                }
                node->eval_type = TYPE_INTEGER;
                return TYPE_INTEGER;
            } else {
                // Sign operators
                if (!is_numeric_type(operand_type)) {
                    report_error("Sign operator requires numeric type", 
                                 node->line_num, node->col_num);
                    node->eval_type = TYPE_ERROR;
                    return TYPE_ERROR;
                }
                node->eval_type = operand_type;
                return operand_type;
            }
        }
            
        case NODE_REL_EXPR: {
            // Relational expression has two children
            if (node->num_children >= 2) {
                DataType left_type = check_expression(node->children[0]);
                DataType right_type = check_expression(node->children[1]);
                
                if (!is_numeric_type(left_type) || !is_numeric_type(right_type)) {
                    report_error("Relational operators require numeric types", 
                                 node->line_num, node->col_num);
                }
                
                node->eval_type = TYPE_INTEGER;  // Boolean result
                return TYPE_INTEGER;
            }
            break;
        }
            
        default:
            break;
    }
    
    node->eval_type = TYPE_ERROR;
    return TYPE_ERROR;
}

// Check variable access
DataType check_variable(ASTNode *node) {
    if (!node || node->type != NODE_VARIABLE) return TYPE_ERROR;
    
    char *var_name = node->data.variable.name;
    
    // Look up variable in symbol table
    SymbolEntry *symbol = lookup_symbol(var_name, current_scope);
    
    if (!symbol) {
        report_error("Undefined variable '%s'", node->line_num, node->col_num, var_name);
        node->eval_type = TYPE_ERROR;
        return TYPE_ERROR;
    }
    
    if (symbol->kind != SYM_VARIABLE && symbol->kind != SYM_PARAMETER && 
        symbol->kind != SYM_ATTRIBUTE) {
        report_error("'%s' is not a variable", node->line_num, node->col_num, var_name);
        node->eval_type = TYPE_ERROR;
        return TYPE_ERROR;
    }
    
    node->symbol_entry = symbol;
    
    // Check array access if present
    if (node->data.variable.indices) {
        if (symbol->array_dims == 0) {
            report_error("Variable '%s' is not an array", node->line_num, node->col_num, var_name);
            node->eval_type = TYPE_ERROR;
            return TYPE_ERROR;
        }
        
        // Check each array index
        ASTNode *indices = node->data.variable.indices;
        for (int i = 0; i < indices->num_children; i++) {
            DataType index_type = check_expression(indices->children[i]);
            if (!is_valid_array_index_type(index_type)) {
                report_error("Array index must be integer type", 
                             indices->children[i]->line_num, 
                             indices->children[i]->col_num);
            }
        }
    }
    
    node->eval_type = symbol->type;
    return symbol->type;
}

// Check function call
DataType check_function_call(ASTNode *node) {
    if (!node || node->type != NODE_FUNC_CALL) return TYPE_ERROR;
    
    char *func_name = node->data.func_call.name;
    
    // Look up function
    SymbolEntry *func = lookup_symbol(func_name, current_scope);
    
    if (!func) {
        report_error("Undefined function '%s'", node->line_num, node->col_num, func_name);
        node->eval_type = TYPE_ERROR;
        return TYPE_ERROR;
    }
    
    if (func->kind != SYM_FUNCTION) {
        report_error("'%s' is not a function", node->line_num, node->col_num, func_name);
        node->eval_type = TYPE_ERROR;
        return TYPE_ERROR;
    }
    
    node->symbol_entry = func;
    
    // Check arguments
    int arg_count = 0;
    if (node->data.func_call.args) {
        arg_count = node->data.func_call.args->num_children;
    }
    
    if (arg_count != func->param_count) {
        report_error("Function '%s' expects %d arguments, but %d provided", 
                     node->line_num, node->col_num, func_name, 
                     func->param_count, arg_count);
    } else {
        // Type check each argument
        SymbolEntry *param = func->params;
        for (int i = 0; i < arg_count && param; i++) {
            DataType arg_type = check_expression(node->data.func_call.args->children[i]);
            
            if (!types_compatible(param->type, param->class_type, arg_type, NULL)) {
                report_error("Argument %d type mismatch in call to '%s': expected %s, got %s", 
                             node->data.func_call.args->children[i]->line_num,
                             node->data.func_call.args->children[i]->col_num,
                             i + 1, func_name,
                             data_type_to_string(param->type),
                             data_type_to_string(arg_type));
            }
            
            param = param->next_param;
        }
    }
    
    node->eval_type = func->return_type;
    return func->return_type;
}

// Check statement
void check_statement(ASTNode *node) {
    if (!node) return;
    
    switch(node->type) {
        case NODE_READ_STAT:
            if (node->data.read_stat.variable) {
                check_variable(node->data.read_stat.variable);
            }
            break;
            
        case NODE_WRITE_STAT:
            if (node->data.write_stat.expr) {
                check_expression(node->data.write_stat.expr);
            }
            break;
            
        default:
            break;
    }
}

// Check assignment
void check_assignment(ASTNode *node) {
    if (!node || node->type != NODE_ASSIGN_STAT) return;
    
    ASTNode *target = node->data.assign_stat.target;
    ASTNode *value = node->data.assign_stat.value;
    
    DataType target_type = check_variable(target);
    DataType value_type = check_expression(value);
    
    if (target_type == TYPE_ERROR || value_type == TYPE_ERROR) {
        return;  // Error already reported
    }
    
    if (!types_compatible(target_type, NULL, value_type, NULL)) {
        report_error("Type mismatch in assignment: cannot assign %s to %s", 
                     node->line_num, node->col_num,
                     data_type_to_string(value_type),
                     data_type_to_string(target_type));
    }
}

// Check if statement
void check_if_statement(ASTNode *node) {
    if (!node || node->type != NODE_IF_STAT) return;
    
    // Check condition
    DataType cond_type = check_expression(node->data.if_stat.condition);
    if (!is_numeric_type(cond_type)) {
        report_error("If condition must be numeric type", 
                     node->data.if_stat.condition->line_num,
                     node->data.if_stat.condition->col_num);
    }
    
    // Check then and else blocks
    type_check(node->data.if_stat.then_block);
    if (node->data.if_stat.else_block) {
        type_check(node->data.if_stat.else_block);
    }
}

// Check while statement
void check_while_statement(ASTNode *node) {
    if (!node || node->type != NODE_WHILE_STAT) return;
    
    // Check condition
    DataType cond_type = check_expression(node->data.while_stat.condition);
    if (!is_numeric_type(cond_type)) {
        report_error("While condition must be numeric type", 
                     node->data.while_stat.condition->line_num,
                     node->data.while_stat.condition->col_num);
    }
    
    // Check body
    type_check(node->data.while_stat.body);
}

// Check return statement
void check_return_statement(ASTNode *node) {
    if (!node || node->type != NODE_RETURN_STAT) return;
    
    // Get current function
    SymbolEntry *func = get_current_function();
    
    if (!func) {
        report_error("Return statement outside of function", 
                     node->line_num, node->col_num);
        return;
    }
    
    DataType return_type = TYPE_VOID;
    if (node->data.return_stat.expr) {
        return_type = check_expression(node->data.return_stat.expr);
    }
    
    if (!types_compatible(func->return_type, func->return_class_type, 
                          return_type, NULL)) {
        report_error("Return type mismatch: expected %s, got %s", 
                     node->line_num, node->col_num,
                     data_type_to_string(func->return_type),
                     data_type_to_string(return_type));
    }
}

// Get type from type node
DataType get_type_from_node(ASTNode *type_node) {
    if (!type_node || type_node->type != NODE_TYPE) return TYPE_UNKNOWN;
    
    return type_node->data.type_info.base_type;
}

// Get class name from type node
char* get_class_name_from_type_node(ASTNode *type_node) {
    if (!type_node || type_node->type != NODE_TYPE) return NULL;
    
    return type_node->data.type_info.class_name;
}

// Get current function
SymbolEntry* get_current_function() {
    Scope *scope = current_scope;
    
    while (scope) {
        if (scope->type == SCOPE_FUNCTION && scope->owner) {
            return scope->owner;
        }
        scope = scope->parent;
    }
    
    return NULL;
}

// Get current class
SymbolEntry* get_current_class() {
    Scope *scope = current_scope;
    
    while (scope) {
        if (scope->type == SCOPE_CLASS && scope->owner) {
            return scope->owner;
        }
        scope = scope->parent;
    }
    
    return NULL;
}

// Check for main function
int check_main_function() {
    SymbolEntry *main_func = lookup_symbol("main", global_scope);
    
    if (!main_func) {
        report_warning("No main function found", 0, 0);
        return 0;
    }
    
    if (main_func->kind != SYM_FUNCTION) {
        report_error("'main' is not a function", main_func->line_num, main_func->col_num);
        return 0;
    }
    
    if (main_func->param_count != 0) {
        report_warning("main function should have no parameters", 
                       main_func->line_num, main_func->col_num);
    }
    
    return 1;
}

// Check circular inheritance
int check_circular_inheritance(SymbolEntry *class_entry) {
    if (!class_entry || class_entry->kind != SYM_CLASS) return 0;
    
    // Would implement cycle detection in inheritance graph
    // Using DFS or similar algorithm
    return 0;
}

// Cleanup
void cleanup_semantic_analyzer() {
    if (semantic_report) {
        for (int i = 0; i < semantic_report->count; i++) {
            free(semantic_report->messages[i].message);
        }
        free(semantic_report->messages);
        free(semantic_report);
    }
    
    if (semantic_error_file) {
        fclose(semantic_error_file);
    }
    
    cleanup_symbol_table();
}