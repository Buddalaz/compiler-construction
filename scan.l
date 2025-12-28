%{

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.tab.h"
#include "ast.h" 

int line_num = 1;
int col_num = 1;
extern FILE *derivation_file;

void print_token(char* token_type, char* lexeme);
%}

%option noyywrap
%option noinput nounput

DIGIT       [0-9]
NONZERO     [1-9]
LETTER      [a-zA-Z]
ALPHANUM    [a-zA-Z0-9]
INTEGER     ({NONZERO}{DIGIT}*|0)
FLOAT       {INTEGER}\.{DIGIT}+
ID          {LETTER}{ALPHANUM}*
WHITESPACE  [ \t\r]
NEWLINE     \n

%%

"class"         { print_token("CLASS", yytext); col_num += yyleng; return CLASS; }
"implement"     { print_token("IMPLEMENT", yytext); col_num += yyleng; return IMPLEMENT; }
"func"          { print_token("FUNC", yytext); col_num += yyleng; return FUNC; }
"constructor"   { print_token("CONSTRUCTOR", yytext); col_num += yyleng; return CONSTRUCTOR; }
"if"            { print_token("IF", yytext); col_num += yyleng; return IF; }
"then"          { print_token("THEN", yytext); col_num += yyleng; return THEN; }
"else"          { print_token("ELSE", yytext); col_num += yyleng; return ELSE; }
"while"         { print_token("WHILE", yytext); col_num += yyleng; return WHILE; }
"read"          { print_token("READ", yytext); col_num += yyleng; return READ; }
"write"         { print_token("WRITE", yytext); col_num += yyleng; return WRITE; }
"return"        { print_token("RETURN", yytext); col_num += yyleng; return RETURN; }
"public"        { print_token("PUBLIC", yytext); col_num += yyleng; return PUBLIC; }
"private"       { print_token("PRIVATE", yytext); col_num += yyleng; return PRIVATE; }
"local"         { print_token("LOCAL", yytext); col_num += yyleng; return LOCAL; }
"attribute"     { print_token("ATTRIBUTE", yytext); col_num += yyleng; return ATTRIBUTE; }
"isa"           { print_token("ISA", yytext); col_num += yyleng; return ISA; }
"self"          { print_token("SELF", yytext); col_num += yyleng; return SELF; }
"integer"       { print_token("INTEGER_TYPE", yytext); col_num += yyleng; return INTEGER_TYPE; }
"float"         { print_token("FLOAT_TYPE", yytext); col_num += yyleng; return FLOAT_TYPE; }
"void"          { print_token("VOID", yytext); col_num += yyleng; return VOID; }
"and"           { print_token("AND", yytext); col_num += yyleng; return AND; }
"or"            { print_token("OR", yytext); col_num += yyleng; return OR; }
"not"           { print_token("NOT", yytext); col_num += yyleng; return NOT; }

{INTEGER}       { print_token("INTEGER_LIT", yytext); col_num += yyleng; 
                  yylval.intVal = atoi(yytext); return INTEGER_LIT; }
{FLOAT}         { print_token("FLOAT_LIT", yytext); col_num += yyleng; 
                  yylval.floatVal = atof(yytext); return FLOAT_LIT; }
{ID}            { print_token("ID", yytext); col_num += yyleng; 
                  yylval.strVal = strdup(yytext); return ID; }

":="            { print_token("ASSIGN", yytext); col_num += yyleng; return ASSIGN; }
"=="            { print_token("EQ", yytext); col_num += yyleng; return EQ; }
"<>"            { print_token("NE", yytext); col_num += yyleng; return NE; }
"<="            { print_token("LE", yytext); col_num += yyleng; return LE; }
">="            { print_token("GE", yytext); col_num += yyleng; return GE; }
"=>"            { print_token("ARROW", yytext); col_num += yyleng; return ARROW; }
"<"             { print_token("LT", yytext); col_num += yyleng; return LT; }
">"             { print_token("GT", yytext); col_num += yyleng; return GT; }
"+"             { print_token("PLUS", yytext); col_num += yyleng; return PLUS; }
"-"             { print_token("MINUS", yytext); col_num += yyleng; return MINUS; }
"*"             { print_token("MULT", yytext); col_num += yyleng; return MULT; }
"/"             { print_token("DIV", yytext); col_num += yyleng; return DIV; }

"("             { print_token("LPAREN", yytext); col_num += yyleng; return LPAREN; }
")"             { print_token("RPAREN", yytext); col_num += yyleng; return RPAREN; }
"{"             { print_token("LBRACE", yytext); col_num += yyleng; return LBRACE; }
"}"             { print_token("RBRACE", yytext); col_num += yyleng; return RBRACE; }
"["             { print_token("LBRACKET", yytext); col_num += yyleng; return LBRACKET; }
"]"             { print_token("RBRACKET", yytext); col_num += yyleng; return RBRACKET; }
";"             { print_token("SEMICOLON", yytext); col_num += yyleng; return SEMICOLON; }
","             { print_token("COMMA", yytext); col_num += yyleng; return COMMA; }
":"             { print_token("COLON", yytext); col_num += yyleng; return COLON; }
"."             { print_token("DOT", yytext); col_num += yyleng; return DOT; }

"//".*          { /* Skip inline comments */ col_num += yyleng; }
"/*"([^*]|\*+[^*/])*\*+"/" { /* Skip block comments */ 
                  for(int i = 0; i < yyleng; i++) {
                      if(yytext[i] == '\n') {
                          line_num++;
                          col_num = 1;
                      } else {
                          col_num++;
                      }
                  }
                }

{WHITESPACE}+   { col_num += yyleng; }
{NEWLINE}       { line_num++; col_num = 1; }

.               { 
                  fprintf(stderr, "ERROR: Invalid character '%c' at line %d, column %d\n", 
                          yytext[0], line_num, col_num);
                  col_num++; 
                }

%%

void print_token(char* token_type, char* lexeme) {
    printf("Token: %-15s Lexeme: %-20s Line: %d, Column: %d\n", 
           token_type, lexeme, line_num, col_num);
}