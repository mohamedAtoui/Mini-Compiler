/*
 * Example 2: Lexer with Multiple Token Types
 *
 * This lexer recognizes:
 * - Keywords (if, while, int)
 * - Identifiers (variable names)
 * - Numbers
 * - Operators
 * - Punctuation
 *
 * Textbook reference: Section 4.10 (pages 43-46)
 */

%{
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "tokens.h"

/* Global variable for line counting */
int line_num = 1;

/* Function to print a token (for demonstration) */
void print_token(TokenType type, const char *lexeme) {
    printf("Line %d: %-12s \"%s\"\n", line_num, token_name(type), lexeme);
}
%}

/* Named patterns - from textbook Section 4.3 (page 33-34) */
digit      [0-9]
letter     [a-zA-Z]
id         {letter}({letter}|{digit})*
number     {digit}+
whitespace [ \t]+

%%

    /* Keywords - must come BEFORE identifier rule!
       (Lex rule: first match wins, textbook p. 46) */
"if"       { print_token(TOKEN_IF, yytext); }
"while"    { print_token(TOKEN_WHILE, yytext); }
"int"      { print_token(TOKEN_INT, yytext); }

    /* Identifiers - comes after keywords */
{id}       { print_token(TOKEN_ID, yytext); }

    /* Numbers */
{number}   {
    print_token(TOKEN_NUM, yytext);
    /* If you need the actual value: int val = atoi(yytext); */
}

    /* Operators */
"="        { print_token(TOKEN_ASSIGN, yytext); }
"+"        { print_token(TOKEN_PLUS, yytext); }
"-"        { print_token(TOKEN_MINUS, yytext); }
"*"        { print_token(TOKEN_MULT, yytext); }
"/"        { print_token(TOKEN_DIV, yytext); }

    /* Relational operators - longer ones first! */
"<="       { print_token(TOKEN_LE, yytext); }
">="       { print_token(TOKEN_GE, yytext); }
"=="       { print_token(TOKEN_EQ, yytext); }
"!="       { print_token(TOKEN_NE, yytext); }
"<"        { print_token(TOKEN_LT, yytext); }
">"        { print_token(TOKEN_GT, yytext); }

    /* Punctuation */
";"        { print_token(TOKEN_SEMICOLON, yytext); }
"("        { print_token(TOKEN_LPAREN, yytext); }
")"        { print_token(TOKEN_RPAREN, yytext); }
"{"        { print_token(TOKEN_LBRACE, yytext); }
"}"        { print_token(TOKEN_RBRACE, yytext); }

    /* Whitespace - ignore it */
{whitespace}  { /* Do nothing - just skip */ }

    /* Newlines - track line numbers */
\n         { line_num++; }

    /* Anything else is an error */
.          {
    printf("Line %d: ERROR - Unexpected character '%c' (ASCII %d)\n",
           line_num, yytext[0], yytext[0]);
}

%%

/* Required: called at end of input */
int yywrap() {
    return 1;
}

/* Main function - reads from stdin or file */
int main(int argc, char **argv) {
    printf("Multi-Token Lexer\n");
    printf("==================\n\n");

    if (argc > 1) {
        /* Open file if provided */
        FILE *file = fopen(argv[1], "r");
        if (!file) {
            perror("Error opening file");
            return 1;
        }
        yyin = file;  /* yyin is Lex's input file pointer */
    }

    /* Run the lexer */
    yylex();

    printf("\nDone! Processed %d lines.\n", line_num - 1);
    return 0;
}
