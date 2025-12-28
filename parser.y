%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "symbol_table.h"
#include "semantic.h"
#include "codegen.h" 

extern int yylex();
extern int line_num, col_num;
extern FILE *yyin;

FILE *derivation_file;
FILE *ast_file;
int derivation_step = 1;

ASTNode *root = NULL;

void yyerror(const char *s);
void print_derivation(const char *rule);
void syntax_error_recovery();
%}

%union {
    int intVal;
    float floatVal;
    char *strVal;
    struct ASTNode *node;
}

%token <intVal> INTEGER_LIT
%token <floatVal> FLOAT_LIT
%token <strVal> ID
%token CLASS IMPLEMENT FUNC CONSTRUCTOR IF THEN ELSE WHILE READ WRITE RETURN
%token PUBLIC PRIVATE LOCAL ATTRIBUTE ISA SELF INTEGER_TYPE FLOAT_TYPE VOID
%token AND OR NOT
%token ASSIGN EQ NE LE GE LT GT ARROW
%token PLUS MINUS MULT DIV
%token LPAREN RPAREN LBRACE RBRACE LBRACKET RBRACKET
%token SEMICOLON COMMA COLON DOT

/* Operator precedence and associativity */
%left OR
%left AND
%left EQ NE LT GT LE GE
%left PLUS MINUS
%left MULT DIV
%right NOT

%type <node> prog classOrImplOrFuncList classOrImplOrFunc classDecl implDef funcDef
%type <node> funcDecl funcHead funcBody varDeclOrStmtList varDeclOrStmt
%type <node> visibility attributeDecl localVarDecl varDecl arraySizeList
%type <node> statement assignStat statBlock statementList expr relExpr
%type <node> arithExpr arithExprPrime term termPrime factor sign variable
%type <node> functionCall idNestList indiceList idnest idOrSelf indice
%type <node> arraySize type returnType fParams fParamsTailList fParamsTail
%type <node> aParams aParamsTailList aParamsTail assignOp relOp addOp multOp
%type <node> isaClause idList idListTail memberDeclList memberDecl funcDefList

%start prog

%%

prog:
    classOrImplOrFuncList {
        print_derivation("prog → classOrImplOrFuncList");
        printf("Parsing completed successfully!\n");
        root = create_node(NODE_PROG, line_num, col_num);
        add_child(root, $1);
        $$ = root;
    }
;

classOrImplOrFuncList:
    classOrImplOrFunc classOrImplOrFuncList {
        print_derivation("classOrImplOrFuncList → classOrImplOrFunc classOrImplOrFuncList");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        add_child(list, $1);
        if ($2 && $2->type == NODE_LIST) {
            for (int i = 0; i < $2->num_children; i++) {
                add_child(list, $2->children[i]);
            }
        }
        $$ = list;
    }
    | /* empty */ {
        print_derivation("classOrImplOrFuncList → ε");
        $$ = create_node(NODE_EMPTY, line_num, col_num);
    }
;

classOrImplOrFunc:
    classDecl { 
        print_derivation("classOrImplOrFunc → classDecl"); 
        $$ = $1;
    }
    | implDef { 
        print_derivation("classOrImplOrFunc → implDef"); 
        $$ = $1;
    }
    | funcDef { 
        print_derivation("classOrImplOrFunc → funcDef"); 
        $$ = $1;
    }
;

classDecl:
    CLASS ID isaClause LBRACE memberDeclList RBRACE SEMICOLON {
        print_derivation("classDecl → class id isaClause { memberDeclList } ;");
        ASTNode *node = create_class_decl_node($2, line_num, col_num);
        node->data.class_decl.parent_classes = $3;
        node->data.class_decl.members = $5;
        $$ = node;
    }
;

isaClause:
    ISA idList { 
        print_derivation("isaClause → isa idList");
        $$ = $2;
    }
    | /* empty */ { 
        print_derivation("isaClause → ε");
        $$ = NULL;
    }
;

idList:
    ID idListTail { 
        print_derivation("idList → id idListTail");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        ASTNode *id_node = create_variable_node($1, line_num, col_num);
        add_child(list, id_node);
        if ($2 && $2->type == NODE_LIST) {
            for (int i = 0; i < $2->num_children; i++) {
                add_child(list, $2->children[i]);
            }
        }
        $$ = list;
    }
;

idListTail:
    COMMA ID idListTail { 
        print_derivation("idListTail → , id idListTail");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        ASTNode *id_node = create_variable_node($2, line_num, col_num);
        add_child(list, id_node);
        if ($3 && $3->type == NODE_LIST) {
            for (int i = 0; i < $3->num_children; i++) {
                add_child(list, $3->children[i]);
            }
        }
        $$ = list;
    }
    | /* empty */ { 
        print_derivation("idListTail → ε");
        $$ = NULL;
    }
;

memberDeclList:
    visibility memberDecl memberDeclList {
        print_derivation("memberDeclList → visibility memberDecl memberDeclList");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        // Set visibility for the member
        if ($2) {
            add_child(list, $2);
        }
        if ($3 && $3->type == NODE_LIST) {
            for (int i = 0; i < $3->num_children; i++) {
                add_child(list, $3->children[i]);
            }
        }
        $$ = list;
    }
    | /* empty */ { 
        print_derivation("memberDeclList → ε");
        $$ = NULL;
    }
;

memberDecl:
    funcDecl { 
        print_derivation("memberDecl → funcDecl");
        $$ = $1;
    }
    | attributeDecl { 
        print_derivation("memberDecl → attributeDecl");
        $$ = $1;
    }
;

implDef:
    IMPLEMENT ID LBRACE funcDefList RBRACE {
        print_derivation("implDef → implement id { funcDefList }");
        ASTNode *node = create_node(NODE_IMPL_DEF, line_num, col_num);
        ASTNode *class_id = create_variable_node($2, line_num, col_num);
        add_child(node, class_id);
        if ($4) add_child(node, $4);
        $$ = node;
    }
;

funcDefList:
    funcDef funcDefList { 
        print_derivation("funcDefList → funcDef funcDefList");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        add_child(list, $1);
        if ($2 && $2->type == NODE_LIST) {
            for (int i = 0; i < $2->num_children; i++) {
                add_child(list, $2->children[i]);
            }
        }
        $$ = list;
    }
    | /* empty */ { 
        print_derivation("funcDefList → ε");
        $$ = NULL;
    }
;

funcDef:
    funcHead funcBody { 
        print_derivation("funcDef → funcHead funcBody");
        $1->data.func_def.body = $2;
        $$ = $1;
    }
;

funcDecl:
    funcHead SEMICOLON { 
        print_derivation("funcDecl → funcHead ;");
        $1->type = NODE_FUNC_DECL;
        $$ = $1;
    }
;

funcHead:
    FUNC ID LPAREN fParams RPAREN ARROW returnType {
        print_derivation("funcHead → func id ( fParams ) => returnType");
        ASTNode *node = create_func_def_node($2, 0, line_num, col_num);
        node->data.func_def.params = $4;
        node->data.func_def.return_type = $7;
        $$ = node;
    }
    | CONSTRUCTOR LPAREN fParams RPAREN {
        print_derivation("funcHead → constructor ( fParams )");
        ASTNode *node = create_func_def_node("constructor", 1, line_num, col_num);
        node->data.func_def.params = $3;
        $$ = node;
    }
;

funcBody:
    LBRACE varDeclOrStmtList RBRACE {
        print_derivation("funcBody → { varDeclOrStmtList }");
        ASTNode *body = create_node(NODE_STAT_BLOCK, line_num, col_num);
        if ($2) add_child(body, $2);
        $$ = body;
    }
;

varDeclOrStmtList:
    varDeclOrStmt varDeclOrStmtList {
        print_derivation("varDeclOrStmtList → varDeclOrStmt varDeclOrStmtList");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        if ($1) add_child(list, $1);
        if ($2 && $2->type == NODE_LIST) {
            for (int i = 0; i < $2->num_children; i++) {
                add_child(list, $2->children[i]);
            }
        }
        $$ = list;
    }
    | /* empty */ { 
        print_derivation("varDeclOrStmtList → ε");
        $$ = NULL;
    }
;

varDeclOrStmt:
    localVarDecl { 
        print_derivation("varDeclOrStmt → localVarDecl");
        $$ = $1;
    }
    | statement { 
        print_derivation("varDeclOrStmt → statement");
        $$ = $1;
    }
;

visibility:
    PUBLIC { 
        print_derivation("visibility → public");
        ASTNode *node = create_node(NODE_LIST, line_num, col_num);
        node->data.visibility.vis = VIS_PUBLIC;
        $$ = node;
    }
    | PRIVATE { 
        print_derivation("visibility → private");
        ASTNode *node = create_node(NODE_LIST, line_num, col_num);
        node->data.visibility.vis = VIS_PRIVATE;
        $$ = node;
    }
;

attributeDecl:
    ATTRIBUTE varDecl { 
        print_derivation("attributeDecl → attribute varDecl");
        $2->type = NODE_ATTRIBUTE_DECL;
        $$ = $2;
    }
;

localVarDecl:
    LOCAL varDecl { 
        print_derivation("localVarDecl → local varDecl");
        $2->type = NODE_LOCAL_VAR_DECL;
        $$ = $2;
    }
;

varDecl:
    ID COLON type arraySizeList SEMICOLON {
        print_derivation("varDecl → id : type arraySizeList ;");
        DataType var_type = get_type_from_node($3);
        ASTNode *node = create_var_decl_node($1, var_type, line_num, col_num);
        
        if (var_type == TYPE_CLASS) {
            node->data.var_decl.class_name = $3;
        }
        
        // Count array dimensions
        if ($4 && $4->type == NODE_LIST) {
            node->data.var_decl.array_dims = $4->num_children;
            node->data.var_decl.array_sizes = $4;
        }
        
        $$ = node;
    }
;

arraySizeList:
    arraySize arraySizeList { 
        print_derivation("arraySizeList → arraySize arraySizeList");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        add_child(list, $1);
        if ($2 && $2->type == NODE_LIST) {
            for (int i = 0; i < $2->num_children; i++) {
                add_child(list, $2->children[i]);
            }
        }
        $$ = list;
    }
    | /* empty */ { 
        print_derivation("arraySizeList → ε");
        $$ = NULL;
    }
;

statement:
    assignStat SEMICOLON { 
        print_derivation("statement → assignStat ;");
        $$ = $1;
    }
    | IF LPAREN relExpr RPAREN THEN statBlock ELSE statBlock SEMICOLON {
        print_derivation("statement → if ( relExpr ) then statBlock else statBlock ;");
        ASTNode *node = create_node(NODE_IF_STAT, line_num, col_num);
        node->data.if_stat.condition = $3;
        node->data.if_stat.then_block = $6;
        node->data.if_stat.else_block = $8;
        $$ = node;
    }
    | WHILE LPAREN relExpr RPAREN statBlock SEMICOLON {
        print_derivation("statement → while ( relExpr ) statBlock ;");
        ASTNode *node = create_node(NODE_WHILE_STAT, line_num, col_num);
        node->data.while_stat.condition = $3;
        node->data.while_stat.body = $5;
        $$ = node;
    }
    | READ LPAREN variable RPAREN SEMICOLON {
        print_derivation("statement → read ( variable ) ;");
        ASTNode *node = create_node(NODE_READ_STAT, line_num, col_num);
        node->data.read_stat.variable = $3;
        $$ = node;
    }
    | WRITE LPAREN expr RPAREN SEMICOLON {
        print_derivation("statement → write ( expr ) ;");
        ASTNode *node = create_node(NODE_WRITE_STAT, line_num, col_num);
        node->data.write_stat.expr = $3;
        $$ = node;
    }
    | RETURN LPAREN expr RPAREN SEMICOLON {
        print_derivation("statement → return ( expr ) ;");
        ASTNode *node = create_node(NODE_RETURN_STAT, line_num, col_num);
        node->data.return_stat.expr = $3;
        $$ = node;
    }
    | functionCall SEMICOLON {
        print_derivation("statement → functionCall ;");
        $1->type = NODE_FUNC_CALL_STAT;
        $$ = $1;
    }
;

assignStat:
    variable assignOp expr { 
        print_derivation("assignStat → variable assignOp expr");
        ASTNode *node = create_node(NODE_ASSIGN_STAT, line_num, col_num);
        node->data.assign_stat.target = $1;
        node->data.assign_stat.value = $3;
        $$ = node;
    }
;

statBlock:
    LBRACE statementList RBRACE { 
        print_derivation("statBlock → { statementList }");
        ASTNode *block = create_node(NODE_STAT_BLOCK, line_num, col_num);
        if ($2) add_child(block, $2);
        $$ = block;
    }
    | statement { 
        print_derivation("statBlock → statement");
        $$ = $1;
    }
    | LBRACE RBRACE { 
        print_derivation("statBlock → { }");
        ASTNode *block = create_node(NODE_STAT_BLOCK, line_num, col_num);
        $$ = block;
    }
;

statementList:
    statement statementList { 
        print_derivation("statementList → statement statementList");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        add_child(list, $1);
        if ($2 && $2->type == NODE_LIST) {
            for (int i = 0; i < $2->num_children; i++) {
                add_child(list, $2->children[i]);
            }
        }
        $$ = list;
    }
    | /* empty */ { 
        print_derivation("statementList → ε");
        $$ = NULL;
    }
;

expr:
    arithExpr { 
        print_derivation("expr → arithExpr");
        $$ = $1;
    }
    | relExpr { 
        print_derivation("expr → relExpr");
        $$ = $1;
    }
;

relExpr:
    arithExpr relOp arithExpr { 
        print_derivation("relExpr → arithExpr relOp arithExpr");
        ASTNode *node = create_node(NODE_REL_EXPR, line_num, col_num);
        add_child(node, $1);
        add_child(node, $3);
        $$ = node;
    }
;

arithExpr:
    term arithExprPrime { 
        print_derivation("arithExpr → term arithExprPrime");
        if ($2 && $2->type == NODE_BINARY_OP) {
            $2->data.binary_op.left = $1;
            add_child($2, $1);
            $$ = $2;
        } else {
            $$ = $1;
        }
    }
;

arithExprPrime:
    addOp term arithExprPrime { 
        print_derivation("arithExprPrime → addOp term arithExprPrime");
        // Create binary operation node
        OperatorType op = OP_ADD;  // Default
        if ($1->type == NODE_BINARY_OP) {
            op = $1->data.binary_op.op;
        }
        
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = op;
        node->data.binary_op.right = $2;
        add_child(node, $2);
        
        if ($3 && $3->type == NODE_BINARY_OP) {
            $3->data.binary_op.left = node;
            add_child($3, node);
            $$ = $3;
        } else {
            $$ = node;
        }
    }
    | /* empty */ { 
        print_derivation("arithExprPrime → ε");
        $$ = NULL;
    }
;

term:
    factor termPrime { 
        print_derivation("term → factor termPrime");
        if ($2 && $2->type == NODE_BINARY_OP) {
            $2->data.binary_op.left = $1;
            add_child($2, $1);
            $$ = $2;
        } else {
            $$ = $1;
        }
    }
;

termPrime:
    multOp factor termPrime { 
        print_derivation("termPrime → multOp factor termPrime");
        // Create binary operation node
        OperatorType op = OP_MULT;  // Default
        if ($1->type == NODE_BINARY_OP) {
            op = $1->data.binary_op.op;
        }
        
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = op;
        node->data.binary_op.right = $2;
        add_child(node, $2);
        
        if ($3 && $3->type == NODE_BINARY_OP) {
            $3->data.binary_op.left = node;
            add_child($3, node);
            $$ = $3;
        } else {
            $$ = node;
        }
    }
    | /* empty */ { 
        print_derivation("termPrime → ε");
        $$ = NULL;
    }
;

factor:
    variable { 
        print_derivation("factor → variable");
        $$ = $1;
    }
    | functionCall { 
        print_derivation("factor → functionCall");
        $$ = $1;
    }
    | variable DOT ID indiceList {
        print_derivation("factor → variable.id indiceList");
        ASTNode *node = create_variable_node($3, line_num, col_num);
        node->data.variable.indices = $4;
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        add_child(list, $1);
        node->data.variable.member_access = list;
        $$ = node;
    }
    | variable DOT ID LPAREN aParams RPAREN {
        print_derivation("factor → variable.id ( aParams )");
        ASTNode *node = create_func_call_node($3, line_num, col_num);
        node->data.func_call.args = $5;
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        add_child(list, $1);
        node->data.func_call.object = list;
        $$ = node;
    }
    | INTEGER_LIT { 
        print_derivation("factor → intLit");
        $$ = create_int_lit_node($1, line_num, col_num);
    }
    | FLOAT_LIT { 
        print_derivation("factor → floatLit");
        $$ = create_float_lit_node($1, line_num, col_num);
    }
    | LPAREN arithExpr RPAREN { 
        print_derivation("factor → ( arithExpr )");
        $$ = $2;
    }
    | NOT factor { 
        print_derivation("factor → not factor");
        $$ = create_unary_op_node(OP_NOT, $2, line_num, col_num);
    }
    | sign factor { 
        print_derivation("factor → sign factor");
        OperatorType op = ($1->data.unary_op.op == OP_PLUS_SIGN) ? OP_PLUS_SIGN : OP_MINUS_SIGN;
        $$ = create_unary_op_node(op, $2, line_num, col_num);
    }
;

sign:
    PLUS { 
        print_derivation("sign → +");
        $$ = create_unary_op_node(OP_PLUS_SIGN, NULL, line_num, col_num);
    }
    | MINUS { 
        print_derivation("sign → -");
        $$ = create_unary_op_node(OP_MINUS_SIGN, NULL, line_num, col_num);
    }
;

variable:
    ID indiceList { 
        print_derivation("variable → id indiceList");
        ASTNode *node = create_variable_node($1, line_num, col_num);
        node->data.variable.indices = $2;
        node->data.variable.member_access = NULL;
        $$ = node;
    }
;

functionCall:
    ID LPAREN aParams RPAREN {
        print_derivation("functionCall → id ( aParams )");
        ASTNode *node = create_func_call_node($1, line_num, col_num);
        node->data.func_call.args = $3;
        node->data.func_call.object = NULL;
        $$ = node;
    }
;

/* idNestList:
    idnest { 
        print_derivation("idNestList → idnest");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        add_child(list, $1);
        $$ = list;
    }
    | idnest idNestList { 
        print_derivation("idNestList → idnest idNestList");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        add_child(list, $1);
        if ($2 && $2->type == NODE_LIST) {
            for (int i = 0; i < $2->num_children; i++) {
                add_child(list, $2->children[i]);
            }
        }
        $$ = list;
    }
;*/

indiceList:
    indice indiceList { 
        print_derivation("indiceList → indice indiceList");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        add_child(list, $1);
        if ($2 && $2->type == NODE_LIST) {
            for (int i = 0; i < $2->num_children; i++) {
                add_child(list, $2->children[i]);
            }
        }
        $$ = list;
    }
    | /* empty */ { 
        print_derivation("indiceList → ε");
        $$ = NULL;
    }
;

/*idnest:
    idOrSelf indiceList DOT { 
        print_derivation("idnest → idOrSelf indiceList .");
        ASTNode *node = create_node(NODE_LIST, line_num, col_num);
        add_child(node, $1);
        if ($2) add_child(node, $2);
        $$ = node;
    }
    | idOrSelf LPAREN aParams RPAREN DOT { 
        print_derivation("idnest → idOrSelf ( aParams ) .");
        ASTNode *call = create_func_call_node($1->data.variable.name, line_num, col_num);
        call->data.func_call.args = $3;
        $$ = call;
    }
;*/

idOrSelf:
    ID { 
        print_derivation("idOrSelf → id");
        $$ = create_variable_node($1, line_num, col_num);
    }
    | SELF { 
        print_derivation("idOrSelf → self");
        $$ = create_variable_node("self", line_num, col_num);
    }
;

indice:
    LBRACKET arithExpr RBRACKET { 
        print_derivation("indice → [ arithExpr ]");
        $$ = $2;
    }
;

arraySize:
    LBRACKET INTEGER_LIT RBRACKET { 
        print_derivation("arraySize → [ intLit ]");
        $$ = create_int_lit_node($2, line_num, col_num);
    }
    | LBRACKET RBRACKET { 
        print_derivation("arraySize → [ ]");
        $$ = create_int_lit_node(-1, line_num, col_num);  // -1 indicates empty
    }
;

type:
    INTEGER_TYPE { 
        print_derivation("type → integer");
        $$ = create_type_node(TYPE_INTEGER, NULL, line_num, col_num);
    }
    | FLOAT_TYPE { 
        print_derivation("type → float");
        $$ = create_type_node(TYPE_FLOAT, NULL, line_num, col_num);
    }
    | ID { 
        print_derivation("type → id");
        $$ = create_type_node(TYPE_CLASS, $1, line_num, col_num);
    }
;

returnType:
    type { 
        print_derivation("returnType → type");
        $$ = $1;
    }
    | VOID { 
        print_derivation("returnType → void");
        $$ = create_type_node(TYPE_VOID, NULL, line_num, col_num);
    }
;

fParams:
    ID COLON type arraySizeList fParamsTailList {
        print_derivation("fParams → id : type arraySizeList fParamsTailList");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        
        DataType param_type = get_type_from_node($3);
        ASTNode *param = create_var_decl_node($1, param_type, line_num, col_num);
        param->type = NODE_PARAM_DECL;
        
        if (param_type == TYPE_CLASS) {
            param->data.var_decl.class_name = $3;
        }
        
        if ($4 && $4->type == NODE_LIST) {
            param->data.var_decl.array_dims = $4->num_children;
            param->data.var_decl.array_sizes = $4;
        }
        
        add_child(list, param);
        
        if ($5 && $5->type == NODE_LIST) {
            for (int i = 0; i < $5->num_children; i++) {
                add_child(list, $5->children[i]);
            }
        }
        
        $$ = list;
    }
    | /* empty */ { 
        print_derivation("fParams → ε");
        $$ = NULL;
    }
;

fParamsTailList:
    fParamsTail fParamsTailList {
        print_derivation("fParamsTailList → fParamsTail fParamsTailList");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        add_child(list, $1);
        if ($2 && $2->type == NODE_LIST) {
            for (int i = 0; i < $2->num_children; i++) {
                add_child(list, $2->children[i]);
            }
        }
        $$ = list;
    }
    | /* empty */ { 
        print_derivation("fParamsTailList → ε");
        $$ = NULL;
    }
;

fParamsTail:
    COMMA ID COLON type arraySizeList {
        print_derivation("fParamsTail → , id : type arraySizeList");
        DataType param_type = get_type_from_node($4);
        ASTNode *param = create_var_decl_node($2, param_type, line_num, col_num);
        param->type = NODE_PARAM_DECL;
        
        if (param_type == TYPE_CLASS) {
            param->data.var_decl.class_name = $4;
        }
        
        if ($5 && $5->type == NODE_LIST) {
            param->data.var_decl.array_dims = $5->num_children;
            param->data.var_decl.array_sizes = $5;
        }
        
        $$ = param;
    }
;

aParams:
    expr aParamsTailList { 
        print_derivation("aParams → expr aParamsTailList");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        add_child(list, $1);
        if ($2 && $2->type == NODE_LIST) {
            for (int i = 0; i < $2->num_children; i++) {
                add_child(list, $2->children[i]);
            }
        }
        $$ = list;
    }
    | /* empty */ { 
        print_derivation("aParams → ε");
        $$ = NULL;
    }
;

aParamsTailList:
    aParamsTail aParamsTailList {
        print_derivation("aParamsTailList → aParamsTail aParamsTailList");
        ASTNode *list = create_node(NODE_LIST, line_num, col_num);
        add_child(list, $1);
        if ($2 && $2->type == NODE_LIST) {
            for (int i = 0; i < $2->num_children; i++) {
                add_child(list, $2->children[i]);
            }
        }
        $$ = list;
    }
    | /* empty */ { 
        print_derivation("aParamsTailList → ε");
        $$ = NULL;
    }
;

aParamsTail:
    COMMA expr { 
        print_derivation("aParamsTail → , expr");
        $$ = $2;
    }
;

assignOp:
    ASSIGN { 
        print_derivation("assignOp → :=");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_ASSIGN;
        $$ = node;
    }
;

relOp:
    EQ { 
        print_derivation("relOp → ==");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_EQ;
        $$ = node;
    }
    | NE { 
        print_derivation("relOp → <>");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_NE;
        $$ = node;
    }
    | LT { 
        print_derivation("relOp → <");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_LT;
        $$ = node;
    }
    | GT { 
        print_derivation("relOp → >");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_GT;
        $$ = node;
    }
    | LE { 
        print_derivation("relOp → <=");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_LE;
        $$ = node;
    }
    | GE { 
        print_derivation("relOp → >=");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_GE;
        $$ = node;
    }
;

addOp:
    PLUS { 
        print_derivation("addOp → +");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_ADD;
        $$ = node;
    }
    | MINUS { 
        print_derivation("addOp → -");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_SUB;
        $$ = node;
    }
    | OR { 
        print_derivation("addOp → or");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_OR;
        $$ = node;
    }
;

multOp:
    MULT { 
        print_derivation("multOp → *");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_MULT;
        $$ = node;
    }
    | DIV { 
        print_derivation("multOp → /");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_DIV;
        $$ = node;
    }
    | AND { 
        print_derivation("multOp → and");
        ASTNode *node = create_node(NODE_BINARY_OP, line_num, col_num);
        node->data.binary_op.op = OP_AND;
        $$ = node;
    }
;

%%

void yyerror(const char *s) {
    fprintf(stderr, "SYNTAX ERROR at line %d, column %d: %s\n", line_num, col_num, s);
    syntax_error_recovery();
}

void print_derivation(const char *rule) {
    fprintf(derivation_file, "Step %d: %s\n", derivation_step++, rule);
    fflush(derivation_file);
}

void syntax_error_recovery() {
    int token;
    fprintf(stderr, "Attempting error recovery...\n");
    do {
        token = yylex();
    } while (token != SEMICOLON && token != RBRACE && token != 0);
    if (token != 0) {
        fprintf(stderr, "Recovery successful, continuing from token at line %d\n", line_num);
    }
}

int main(int argc, char **argv) {
    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (!yyin) {
            perror("Error opening input file");
            return 1;
        }
    }
    
    derivation_file = fopen("derivation.txt", "w");
    if (!derivation_file) {
        perror("Error creating derivation file");
        return 1;
    }
    
    ast_file = fopen("ast_output.txt", "w");
    if (!ast_file) {
        perror("Error creating AST file");
        return 1;
    }
    
    printf("Starting syntax analysis...\n");
    fprintf(derivation_file, "Derivation Steps:\n");
    fprintf(derivation_file, "================\n");
    
    // Initialize semantic analyzer
    init_semantic_analyzer();
    
    int result = yyparse();
    
    fclose(derivation_file);
    
    if (result == 0 && root) {
        printf("Program parsed successfully!\n");
        printf("Derivation written to derivation.txt\n");
        
        // Print AST
        printf("\nGenerating Abstract Syntax Tree...\n");
        fprintf(ast_file, "ABSTRACT SYNTAX TREE\n");
        fprintf(ast_file, "====================\n\n");
        print_ast(root, 0, ast_file);
        printf("AST written to ast_output.txt\n");
        
        // Perform semantic analysis
        printf("\n");
        if (analyze_program(root)) {
            printf("\nSemantic analysis completed successfully!\n");
            
            // ========== ADD CODE GENERATION HERE ==========
            printf("\nGenerating code...\n");
            init_codegen("generated_code.txt");
            generate_code(root);
            cleanup_codegen();
            printf("Code generation completed!\n");
            printf("Generated code written to generated_code.txt\n");
            // ============================================
            
        } else {
            printf("\nSemantic analysis completed with errors.\n");
            printf("Skipping code generation due to semantic errors.\n");
        }
        
        printf("Semantic errors/warnings written to semantic_errors.txt\n");
        
        // Cleanup
        free_ast(root);
    } else {
        printf("Parsing failed due to syntax errors.\n");
    }
    
    fclose(ast_file);
    if (yyin != stdin) fclose(yyin);
    
    cleanup_semantic_analyzer();
    
    return result;
}