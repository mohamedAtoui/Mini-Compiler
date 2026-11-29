%{
#include "ast.h"
#include <stdio.h>
#include <stdlib.h>
extern int yylex(void), yylineno;
void yyerror(const char *message);
Node *root;
#define N(kind, text, a, b, c) node(kind, text, a, b, c, yylineno)
%}
%union { char *text; Node *tree; }
%token <text> ID NUM RELOP
%token INT IF_KW ELSE WHILE_KW PRINT_KW INVALID
%type <tree> program statements statement block declarations expr term factor condition print_values
%nonassoc LOWER_THAN_ELSE
%nonassoc ELSE
%destructor { free($$); } ID NUM RELOP
%destructor { free_tree($$); } program statements statement block declarations expr term factor condition print_values
%%
program: statements { root = $1; $$ = NULL; };
statements: /* empty */ { $$ = NULL; } | statements statement { $$ = append($1, $2); };
statement:
    INT declarations ';' { $$ = $2; }
  | ID '=' expr ';' { $$ = N(ASSIGN, $1, $3, NULL, NULL); free($1); }
  | PRINT_KW '(' print_values ')' ';' { $$ = $3; }
  | IF_KW '(' condition ')' block %prec LOWER_THAN_ELSE { $$ = N(IF, NULL, $3, $5, NULL); }
  | IF_KW '(' condition ')' block ELSE block { $$ = N(IF, NULL, $3, $5, $7); }
  | WHILE_KW '(' condition ')' block { $$ = N(WHILE, NULL, $3, $5, NULL); };
block: '{' statements '}' { $$ = $2; } | statement { $$ = $1; };
declarations: ID { $$ = N(DECLARE, $1, NULL, NULL, NULL); free($1); }
  | declarations ',' ID { $$ = append($1, N(DECLARE, $3, NULL, NULL, NULL)); free($3); };
print_values: expr { $$ = N(PRINT, NULL, $1, NULL, NULL); }
  | print_values ',' expr { $$ = append($1, N(PRINT, NULL, $3, NULL, NULL)); };
condition: expr RELOP expr { $$ = N(BINARY, $2, $1, $3, NULL); free($2); };
expr: term { $$ = $1; }
  | expr '+' term { $$ = N(BINARY, "+", $1, $3, NULL); }
  | expr '-' term { $$ = N(BINARY, "-", $1, $3, NULL); };
term: factor { $$ = $1; }
  | term '*' factor { $$ = N(BINARY, "*", $1, $3, NULL); }
  | term '/' factor { $$ = N(BINARY, "/", $1, $3, NULL); };
factor: ID { $$ = N(VARIABLE, $1, NULL, NULL, NULL); free($1); }
  | NUM { $$ = N(NUMBER, $1, NULL, NULL, NULL); free($1); }
  | '(' expr ')' { $$ = $2; }
  | '-' factor { $$ = N(UNARY, "-", $2, NULL, NULL); }
  | '+' factor { $$ = $2; };
%%
void yyerror(const char *message) { fprintf(stderr, "line %d: %s\n", yylineno, message); }
