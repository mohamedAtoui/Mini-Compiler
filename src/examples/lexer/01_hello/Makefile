# Makefile for Example 1: Simple Lexer

# Compiler and flags
CC = gcc
CFLAGS = -Wall
LEX = lex

# Target executable
TARGET = simple_lexer

# Build the lexer
all: $(TARGET)

# Step 1: Generate C code from Lex file
lex.yy.c: simple.l
	$(LEX) simple.l

# Step 2: Compile the generated C code
$(TARGET): lex.yy.c
	$(CC) $(CFLAGS) lex.yy.c -o $(TARGET) -ll

# Test the lexer with test.txt
test: $(TARGET)
	./$(TARGET) < test.txt

# Clean generated files
clean:
	rm -f lex.yy.c $(TARGET)

.PHONY: all test clean
