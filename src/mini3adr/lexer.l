%option noyywrap yylineno noinput nounput
%{
#include "ast.h"
#include "parser.tab.h"
#include <stdlib.h>
#include <string.h>
%}
%%
[ \t\r\n]+             ;
"//"[^\n]*             ;
"int"                  return INT;
"if"                   return IF_KW;
"else"                 return ELSE;
"while"                return WHILE_KW;
"print"                return PRINT_KW;
[a-zA-Z_][a-zA-Z0-9_]*  { yylval.text = strdup(yytext); return ID; }
[0-9]+                 { yylval.text = strdup(yytext); return NUM; }
"<="|">="|"=="|"!="|"<"|">" { yylval.text = strdup(yytext); return RELOP; }
[=+*/;,(){}-]           return yytext[0];
.                      return INVALID;
%%
