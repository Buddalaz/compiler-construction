#ifndef AST_H
#define AST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node types for AST
typedef enum {
    // Program structure
    NODE_PROG,
    NODE_CLASS_DECL,
    NODE_IMPL_DEF,
    NODE_FUNC_DEF,
    NODE_FUNC_DECL,
    
    // Declarations
    NODE_VAR_DECL,
    NODE_ATTRIBUTE_DECL,
    NODE_LOCAL_VAR_DECL,
    NODE_PARAM_DECL,
    
    // Statements
    NODE_ASSIGN_STAT,
    NODE_IF_STAT,
    NODE_WHILE_STAT,
    NODE_READ_STAT,
    NODE_WRITE_STAT,
    NODE_RETURN_STAT,
    NODE_FUNC_CALL_STAT,
    NODE_STAT_BLOCK,
    
    // Expressions
    NODE_ARITH_EXPR,
    NODE_REL_EXPR,
    NODE_BINARY_OP,
    NODE_UNARY_OP,
    NODE_VARIABLE,
    NODE_FUNC_CALL,
    NODE_INT_LIT,
    NODE_FLOAT_LIT,
    
    // Types
    NODE_TYPE,
    NODE_ARRAY_SIZE,
    
    // Lists
    NODE_LIST,
    NODE_EMPTY
} NodeType;

// Data types in the language
typedef enum {
    TYPE_INTEGER,
    TYPE_FLOAT,
    TYPE_VOID,
    TYPE_CLASS,
    TYPE_ARRAY,
    TYPE_ERROR,
    TYPE_UNKNOWN
} DataType;

// Operator types
typedef enum {
    OP_ADD, OP_SUB, OP_MULT, OP_DIV,
    OP_AND, OP_OR, OP_NOT,
    OP_EQ, OP_NE, OP_LT, OP_GT, OP_LE, OP_GE,
    OP_ASSIGN,
    OP_PLUS_SIGN, OP_MINUS_SIGN
} OperatorType;

// Visibility types
typedef enum {
    VIS_PUBLIC,
    VIS_PRIVATE
} Visibility;

// AST Node structure
typedef struct ASTNode {
    NodeType type;
    int line_num;
    int col_num;
    
    // Node-specific data
    union {
        struct {
            char *name;
            DataType data_type;
            struct ASTNode *class_name;  // For user-defined types
            int array_dims;
            struct ASTNode *array_sizes;
            struct ASTNode *init_value;
        } var_decl;
        
        struct {
            char *name;
            struct ASTNode *params;
            struct ASTNode *return_type;
            struct ASTNode *body;
            int is_constructor;
        } func_def;
        
        struct {
            char *name;
            struct ASTNode *parent_classes;
            struct ASTNode *members;
        } class_decl;
        
        struct {
            struct ASTNode *target;
            struct ASTNode *value;
        } assign_stat;
        
        struct {
            struct ASTNode *condition;
            struct ASTNode *then_block;
            struct ASTNode *else_block;
        } if_stat;
        
        struct {
            struct ASTNode *condition;
            struct ASTNode *body;
        } while_stat;
        
        struct {
            struct ASTNode *variable;
        } read_stat;
        
        struct {
            struct ASTNode *expr;
        } write_stat;
        
        struct {
            struct ASTNode *expr;
        } return_stat;
        
        struct {
            OperatorType op;
            struct ASTNode *left;
            struct ASTNode *right;
        } binary_op;
        
        struct {
            OperatorType op;
            struct ASTNode *operand;
        } unary_op;
        
        struct {
            char *name;
            struct ASTNode *indices;
            struct ASTNode *member_access;  // For nested member access
        } variable;
        
        struct {
            char *name;
            struct ASTNode *args;
            struct ASTNode *object;  // For method calls
        } func_call;
        
        struct {
            int value;
        } int_lit;
        
        struct {
            float value;
        } float_lit;
        
        struct {
            DataType base_type;
            char *class_name;
            int array_dims;
        } type_info;
        
        struct {
            Visibility vis;
        } visibility;
    } data;
    
    // List of child nodes
    struct ASTNode **children;
    int num_children;
    int capacity;
    
    // Semantic information (filled during semantic analysis)
    DataType eval_type;
    void *symbol_entry;  // Pointer to symbol table entry
    
} ASTNode;

// Function prototypes
ASTNode* create_node(NodeType type, int line, int col);
void add_child(ASTNode *parent, ASTNode *child);
void free_ast(ASTNode *node);
void print_ast(ASTNode *node, int indent, FILE *output);
const char* node_type_to_string(NodeType type);
const char* data_type_to_string(DataType type);
const char* operator_to_string(OperatorType op);

// Specific node creation functions
ASTNode* create_var_decl_node(char *name, DataType type, int line, int col);
ASTNode* create_func_def_node(char *name, int is_constructor, int line, int col);
ASTNode* create_class_decl_node(char *name, int line, int col);
ASTNode* create_binary_op_node(OperatorType op, ASTNode *left, ASTNode *right, int line, int col);
ASTNode* create_unary_op_node(OperatorType op, ASTNode *operand, int line, int col);
ASTNode* create_int_lit_node(int value, int line, int col);
ASTNode* create_float_lit_node(float value, int line, int col);
ASTNode* create_variable_node(char *name, int line, int col);
ASTNode* create_func_call_node(char *name, int line, int col);
ASTNode* create_type_node(DataType type, char *class_name, int line, int col);

#endif // AST_H