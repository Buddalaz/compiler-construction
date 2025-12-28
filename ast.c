#include "ast.h"

// Create a new AST node
ASTNode* create_node(NodeType type, int line, int col) {
    ASTNode *node = (ASTNode*)malloc(sizeof(ASTNode));
    if (!node) {
        fprintf(stderr, "Memory allocation failed for AST node\n");
        exit(1);
    }
    
    node->type = type;
    node->line_num = line;
    node->col_num = col;
    node->children = NULL;
    node->num_children = 0;
    node->capacity = 0;
    node->eval_type = TYPE_UNKNOWN;
    node->symbol_entry = NULL;
    
    return node;
}

// Add a child to an AST node
void add_child(ASTNode *parent, ASTNode *child) {
    if (!parent || !child) return;
    
    if (parent->num_children >= parent->capacity) {
        parent->capacity = (parent->capacity == 0) ? 4 : parent->capacity * 2;
        parent->children = (ASTNode**)realloc(parent->children, 
                                               parent->capacity * sizeof(ASTNode*));
        if (!parent->children) {
            fprintf(stderr, "Memory allocation failed for AST children\n");
            exit(1);
        }
    }
    
    parent->children[parent->num_children++] = child;
}

// Free AST memory
void free_ast(ASTNode *node) {
    if (!node) return;
    
    for (int i = 0; i < node->num_children; i++) {
        free_ast(node->children[i]);
    }
    
    free(node->children);
    free(node);
}

// Convert node type to string
const char* node_type_to_string(NodeType type) {
    switch(type) {
        case NODE_PROG: return "PROGRAM";
        case NODE_CLASS_DECL: return "CLASS_DECL";
        case NODE_IMPL_DEF: return "IMPL_DEF";
        case NODE_FUNC_DEF: return "FUNC_DEF";
        case NODE_FUNC_DECL: return "FUNC_DECL";
        case NODE_VAR_DECL: return "VAR_DECL";
        case NODE_ATTRIBUTE_DECL: return "ATTRIBUTE_DECL";
        case NODE_LOCAL_VAR_DECL: return "LOCAL_VAR_DECL";
        case NODE_PARAM_DECL: return "PARAM_DECL";
        case NODE_ASSIGN_STAT: return "ASSIGN";
        case NODE_IF_STAT: return "IF";
        case NODE_WHILE_STAT: return "WHILE";
        case NODE_READ_STAT: return "READ";
        case NODE_WRITE_STAT: return "WRITE";
        case NODE_RETURN_STAT: return "RETURN";
        case NODE_FUNC_CALL_STAT: return "FUNC_CALL_STAT";
        case NODE_STAT_BLOCK: return "STAT_BLOCK";
        case NODE_ARITH_EXPR: return "ARITH_EXPR";
        case NODE_REL_EXPR: return "REL_EXPR";
        case NODE_BINARY_OP: return "BINARY_OP";
        case NODE_UNARY_OP: return "UNARY_OP";
        case NODE_VARIABLE: return "VARIABLE";
        case NODE_FUNC_CALL: return "FUNC_CALL";
        case NODE_INT_LIT: return "INT_LIT";
        case NODE_FLOAT_LIT: return "FLOAT_LIT";
        case NODE_TYPE: return "TYPE";
        case NODE_ARRAY_SIZE: return "ARRAY_SIZE";
        case NODE_LIST: return "LIST";
        case NODE_EMPTY: return "EMPTY";
        default: return "UNKNOWN";
    }
}

// Convert data type to string
const char* data_type_to_string(DataType type) {
    switch(type) {
        case TYPE_INTEGER: return "integer";
        case TYPE_FLOAT: return "float";
        case TYPE_VOID: return "void";
        case TYPE_CLASS: return "class";
        case TYPE_ARRAY: return "array";
        case TYPE_ERROR: return "error";
        case TYPE_UNKNOWN: return "unknown";
        default: return "unknown";
    }
}

// Convert operator to string
const char* operator_to_string(OperatorType op) {
    switch(op) {
        case OP_ADD: return "+";
        case OP_SUB: return "-";
        case OP_MULT: return "*";
        case OP_DIV: return "/";
        case OP_AND: return "and";
        case OP_OR: return "or";
        case OP_NOT: return "not";
        case OP_EQ: return "==";
        case OP_NE: return "<>";
        case OP_LT: return "<";
        case OP_GT: return ">";
        case OP_LE: return "<=";
        case OP_GE: return ">=";
        case OP_ASSIGN: return ":=";
        case OP_PLUS_SIGN: return "+";
        case OP_MINUS_SIGN: return "-";
        default: return "unknown";
    }
}

// Print AST (for debugging)
void print_ast(ASTNode *node, int indent, FILE *output) {
    if (!node) return;
    
    for (int i = 0; i < indent; i++) fprintf(output, "  ");
    
    fprintf(output, "%s", node_type_to_string(node->type));
    
    switch(node->type) {
        case NODE_VAR_DECL:
        case NODE_LOCAL_VAR_DECL:
        case NODE_ATTRIBUTE_DECL:
            fprintf(output, " [%s: %s]", node->data.var_decl.name, 
                    data_type_to_string(node->data.var_decl.data_type));
            break;
        case NODE_FUNC_DEF:
        case NODE_FUNC_DECL:
            fprintf(output, " [%s]", node->data.func_def.name);
            break;
        case NODE_CLASS_DECL:
            fprintf(output, " [%s]", node->data.class_decl.name);
            break;
        case NODE_VARIABLE:
            fprintf(output, " [%s]", node->data.variable.name);
            break;
        case NODE_FUNC_CALL:
            fprintf(output, " [%s]", node->data.func_call.name);
            break;
        case NODE_INT_LIT:
            fprintf(output, " [%d]", node->data.int_lit.value);
            break;
        case NODE_FLOAT_LIT:
            fprintf(output, " [%f]", node->data.float_lit.value);
            break;
        case NODE_BINARY_OP:
            fprintf(output, " [%s]", operator_to_string(node->data.binary_op.op));
            break;
        case NODE_UNARY_OP:
            fprintf(output, " [%s]", operator_to_string(node->data.unary_op.op));
            break;
        default:
            break;
    }
    
    fprintf(output, " (line %d)\n", node->line_num);
    
    for (int i = 0; i < node->num_children; i++) {
        print_ast(node->children[i], indent + 1, output);
    }
}

// Specific node creation functions
ASTNode* create_var_decl_node(char *name, DataType type, int line, int col) {
    ASTNode *node = create_node(NODE_VAR_DECL, line, col);
    node->data.var_decl.name = strdup(name);
    node->data.var_decl.data_type = type;
    node->data.var_decl.array_dims = 0;
    node->data.var_decl.array_sizes = NULL;
    node->data.var_decl.init_value = NULL;
    node->data.var_decl.class_name = NULL;
    return node;
}

ASTNode* create_func_def_node(char *name, int is_constructor, int line, int col) {
    ASTNode *node = create_node(NODE_FUNC_DEF, line, col);
    node->data.func_def.name = strdup(name);
    node->data.func_def.is_constructor = is_constructor;
    node->data.func_def.params = NULL;
    node->data.func_def.return_type = NULL;
    node->data.func_def.body = NULL;
    return node;
}

ASTNode* create_class_decl_node(char *name, int line, int col) {
    ASTNode *node = create_node(NODE_CLASS_DECL, line, col);
    node->data.class_decl.name = strdup(name);
    node->data.class_decl.parent_classes = NULL;
    node->data.class_decl.members = NULL;
    return node;
}

ASTNode* create_binary_op_node(OperatorType op, ASTNode *left, ASTNode *right, int line, int col) {
    ASTNode *node = create_node(NODE_BINARY_OP, line, col);
    node->data.binary_op.op = op;
    node->data.binary_op.left = left;
    node->data.binary_op.right = right;
    add_child(node, left);
    add_child(node, right);
    return node;
}

ASTNode* create_unary_op_node(OperatorType op, ASTNode *operand, int line, int col) {
    ASTNode *node = create_node(NODE_UNARY_OP, line, col);
    node->data.unary_op.op = op;
    node->data.unary_op.operand = operand;
    add_child(node, operand);
    return node;
}

ASTNode* create_int_lit_node(int value, int line, int col) {
    ASTNode *node = create_node(NODE_INT_LIT, line, col);
    node->data.int_lit.value = value;
    node->eval_type = TYPE_INTEGER;
    return node;
}

ASTNode* create_float_lit_node(float value, int line, int col) {
    ASTNode *node = create_node(NODE_FLOAT_LIT, line, col);
    node->data.float_lit.value = value;
    node->eval_type = TYPE_FLOAT;
    return node;
}

ASTNode* create_variable_node(char *name, int line, int col) {
    ASTNode *node = create_node(NODE_VARIABLE, line, col);
    node->data.variable.name = strdup(name);
    node->data.variable.indices = NULL;
    node->data.variable.member_access = NULL;
    return node;
}

ASTNode* create_func_call_node(char *name, int line, int col) {
    ASTNode *node = create_node(NODE_FUNC_CALL, line, col);
    node->data.func_call.name = strdup(name);
    node->data.func_call.args = NULL;
    node->data.func_call.object = NULL;
    return node;
}

ASTNode* create_type_node(DataType type, char *class_name, int line, int col) {
    ASTNode *node = create_node(NODE_TYPE, line, col);
    node->data.type_info.base_type = type;
    node->data.type_info.class_name = class_name ? strdup(class_name) : NULL;
    node->data.type_info.array_dims = 0;
    return node;
}