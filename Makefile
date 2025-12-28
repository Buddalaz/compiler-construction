CC = gcc
CFLAGS = -Wall -g
LEX = flex
YACC = bison

# Targets
all: compiler

compiler: lex.yy.o parser.tab.o ast.o symbol_table.o semantic.o codegen.o
	$(CC) $(CFLAGS) -o compiler lex.yy.o parser.tab.o ast.o symbol_table.o semantic.o codegen.o -lfl

lex.yy.c: scan.l parser.tab.h
	$(LEX) scan.l

parser.tab.c parser.tab.h: parser.y
	$(YACC) -d -v parser.y

lex.yy.o: lex.yy.c
	$(CC) $(CFLAGS) -Wno-unused-function -c lex.yy.c

parser.tab.o: parser.tab.c
	$(CC) $(CFLAGS) -c parser.tab.c

ast.o: ast.c ast.h
	$(CC) $(CFLAGS) -c ast.c

symbol_table.o: symbol_table.c symbol_table.h
	$(CC) $(CFLAGS) -c symbol_table.c

semantic.o: semantic.c semantic.h
	$(CC) $(CFLAGS) -c semantic.c

codegen.o: codegen.c codegen.h
	$(CC) $(CFLAGS) -c codegen.c

clean:
	rm -f *.o lex.yy.c parser.tab.c parser.tab.h parser.output compiler
	rm -f derivation.txt ast_output.txt semantic_errors.txt

.PHONY: all clean