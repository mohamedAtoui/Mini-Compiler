CC ?= cc
CFLAGS ?= -std=c11 -D_POSIX_C_SOURCE=200809L -Wall -Wextra -Werror -O2
FLEX = flex
BISON = bison

all: mini3adr

parser.tab.c parser.tab.h: parser.y ast.h
	$(BISON) -d parser.y

lex.yy.c: lexer.l parser.tab.h
	$(FLEX) lexer.l

main.o ast.o parser.tab.o: ast.h parser.tab.h

lex.yy.o: lex.yy.c
	$(CC) $(CFLAGS) -Wno-sign-compare -c $< -o $@

mini3adr: main.o ast.o parser.tab.o lex.yy.o
	$(CC) $(CFLAGS) $^ -o $@

test: mini3adr
	python3 -m unittest discover -s tests -v

clean:
	rm -f mini3adr lexer lex.yy.c parser.tab.c parser.tab.h *.o

.PHONY: all test clean
