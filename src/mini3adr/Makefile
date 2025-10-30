CC = gcc
CFLAGS = -Wall -g
LEX = lex

TARGET = lexer

all: $(TARGET)

lex.yy.c: lexer.l
	$(LEX) lexer.l

$(TARGET): lex.yy.c
	$(CC) $(CFLAGS) lex.yy.c -o $(TARGET) -ll

test: $(TARGET)
	@echo "Testing with test01.txt:"
	@./$(TARGET) tests/test01.txt
	@echo ""
	@echo "Testing with test02.txt:"
	@./$(TARGET) tests/test02.txt

clean:
	rm -f lex.yy.c $(TARGET) *.o

.PHONY: all test clean
