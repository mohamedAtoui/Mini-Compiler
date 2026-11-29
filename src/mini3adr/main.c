#include "ast.h"
#include "parser.tab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern FILE *yyin;
extern char *yytext;
extern int yylineno, yylex(void), yyparse(void), yylex_destroy(void);
extern Node *root;

static int tokens(void) {
    int token;
    while ((token = yylex())) {
        const char *kind = "SYMBOL";
        if (token == ID) kind = "ID";
        else if (token == NUM) kind = "NUM";
        else if (token == RELOP) kind = "RELOP";
        else if (token == INT || token == IF_KW || token == ELSE || token == WHILE_KW || token == PRINT_KW) kind = "KEYWORD";
        else if (token == INVALID) { fprintf(stderr, "line %d: invalid character '%s'\n", yylineno, yytext); return 1; }
        printf("%s\t%s\n", kind, yytext);
        if (token == ID || token == NUM || token == RELOP) free(yylval.text);
    }
    return 0;
}

int main(int argc, char **argv) {
    int token_mode = argc > 1 && !strcmp(argv[1], "--tokens");
    const char *path = argc > 1 + token_mode ? argv[1 + token_mode] : NULL;
    if (argc > 2 + token_mode) { fprintf(stderr, "usage: mini3adr [--tokens] [file]\n"); return 2; }
    yyin = path ? fopen(path, "r") : stdin;
    if (!yyin) { perror(path); return 2; }
    int status;
    if (token_mode) status = tokens();
    else {
        status = yyparse();
        if (!status && !validate(root)) status = 1;
        if (!status) emit(root);
        free_tree(root);
    }
    if (path) fclose(yyin);
    yylex_destroy();
    return status;
}
