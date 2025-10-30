CC = gcc
CFLAGS = -Wall -g
LEX = lex

TARGET = symtab_lexer

all: $(TARGET)

lex.yy.c: lexer.l
	$(LEX) lexer.l

$(TARGET): lex.yy.c symbol_table.c
	$(CC) $(CFLAGS) lex.yy.c symbol_table.c -o $(TARGET) -ll

test: $(TARGET)
	./$(TARGET) test.txt

clean:
	rm -f lex.yy.c $(TARGET) *.o

.PHONY: all test clean
