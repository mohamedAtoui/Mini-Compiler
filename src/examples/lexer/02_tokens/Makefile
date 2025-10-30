# Makefile for Example 2: Multi-Token Lexer

CC = gcc
CFLAGS = -Wall -g
LEX = lex

TARGET = token_lexer

all: $(TARGET)

lex.yy.c: tokens.l
	$(LEX) tokens.l

$(TARGET): lex.yy.c tokens.c
	$(CC) $(CFLAGS) lex.yy.c tokens.c -o $(TARGET) -ll

test: $(TARGET)
	./$(TARGET) test.txt

clean:
	rm -f lex.yy.c $(TARGET) *.o

.PHONY: all test clean
