/*
 * Mini3ADR Lexer - YOUR COMPILER!
 *
 * TODO: Complete this lexer for your mini3adr language
 * Reference: examples/lexer/ for working examples
 * Textbook: Chapter 4
 */

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int line_num = 1;
int token_count = 0;

/* TODO: Add symbol table if needed */
/* #include "symbol_table.h" */
/* SymbolTable *symtab; */

void print_token(const char *type, const char *lexeme) {
    printf("Line %3d: %-15s %s\n", line_num, type, lexeme);
    token_count++;
}
%}

/* TODO: Define your patterns here */
digit      [0-9]
letter     [a-zA-Z]
id         {letter}({letter}|{digit})*
number     {digit}+
whitespace [ \t]+

%%

    /* TODO: Add rules for all mini3adr tokens */

    /* Keywords - add all keywords your language needs */
"int"      { print_token("INT", yytext); }
"if"       { print_token("IF", yytext); }
"while"    { print_token("WHILE", yytext); }
    /* TODO: Add more keywords (else, return, etc.) */

    /* Identifiers */
{id}       {
    print_token("ID", yytext);
    /* TODO: Insert into symbol table */
}

    /* Numbers */
{number}   { print_token("NUM", yytext); }

    /* Operators - TODO: Add all operators */
"="        { print_token("ASSIGN", yytext); }
"+"        { print_token("PLUS", yytext); }
"-"        { print_token("MINUS", yytext); }
    /* TODO: Add *, /, %, etc. */

    /* Relational operators - TODO: Complete */
"<="       { print_token("LE", yytext); }
">="       { print_token("GE", yytext); }
"=="       { print_token("EQ", yytext); }
"!="       { print_token("NE", yytext); }
"<"        { print_token("LT", yytext); }
">"        { print_token("GT", yytext); }

    /* Punctuation - TODO: Add all you need */
";"        { print_token("SEMICOLON", yytext); }
"("        { print_token("LPAREN", yytext); }
")"        { print_token("RPAREN", yytext); }
"{"        { print_token("LBRACE", yytext); }
"}"        { print_token("RBRACE", yytext); }

    /* Whitespace */
{whitespace}  { /* ignore */ }

    /* Newline - track line numbers */
\n         { line_num++; }

    /* Error - unrecognized character */
.          {
    fprintf(stderr, "Line %d: ERROR - Unexpected character '%c'\n",
            line_num, yytext[0]);
}

%%

int yywrap() {
    return 1;
}

int main(int argc, char **argv) {
    printf("Mini3ADR Lexer\n");
    printf("==============\n\n");

    /* TODO: Initialize symbol table */
    /* symtab = symtab_create(); */

    if (argc > 1) {
        FILE *file = fopen(argv[1], "r");
        if (!file) {
            perror("Error opening file");
            return 1;
        }
        yyin = file;
    } else {
        printf("Reading from stdin (Ctrl+D to end)...\n\n");
    }

    yylex();

    printf("\n==============\n");
    printf("Total: %d tokens, %d lines\n", token_count, line_num - 1);

    /* TODO: Print symbol table */
    /* symtab_print(symtab); */
    /* symtab_free(symtab); */

    return 0;
}
