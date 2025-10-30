/*
 * Example 1: Simplest Possible Lexer
 *
 * This is the absolute simplest Lex program.
 * It recognizes just one word: "hello"
 *
 * Textbook reference: Section 4.10 (page 43)
 */

%{
#include <stdio.h>
%}

%%

"hello"    { printf("Found HELLO token!\n"); }
.          { printf("Found character: %c\n", yytext[0]); }
\n         { printf("Found newline\n"); }

%%

int yywrap() {
    return 1;  /* Return 1 to indicate end of input */
}

int main() {
    printf("Simple Lexer - Type 'hello' and press Enter (Ctrl+D to quit):\n");
    yylex();   /* Start the lexer */
    return 0;
}
