/*
 * Example 3: Lexer with Symbol Table
 * Stores all identifiers in a hash table
 */

%{
#include <stdio.h>
#include "symbol_table.h"

int line_num = 1;
SymbolTable *symtab;  /* Global symbol table */
%}

digit      [0-9]
letter     [a-zA-Z]
id         {letter}({letter}|{digit})*
number     {digit}+
whitespace [ \t]+

%%

"if"|"while"|"int"  { printf("Line %d: KEYWORD %s\n", line_num, yytext); }

{id}       {
    printf("Line %d: ID %s\n", line_num, yytext);
    /* Insert into symbol table */
    symtab_insert(symtab, yytext, line_num);
}

{number}   { printf("Line %d: NUM %s\n", line_num, yytext); }

[=+\-*/;()<>{}]  { printf("Line %d: OP %s\n", line_num, yytext); }

{whitespace}  { /* ignore */ }
\n         { line_num++; }
.          { printf("Line %d: ERROR '%c'\n", line_num, yytext[0]); }

%%

int yywrap() { return 1; }

int main(int argc, char **argv) {
    symtab = symtab_create();

    if (argc > 1) {
        FILE *f = fopen(argv[1], "r");
        if (!f) { perror("Error"); return 1; }
        yyin = f;
    }

    yylex();

    /* Print symbol table */
    symtab_print(symtab);

    symtab_free(symtab);
    return 0;
}
