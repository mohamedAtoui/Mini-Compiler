# Practice Examples Blueprint - Weeks 5-7

This document provides complete specifications for all 9 practice examples for parsing (Weeks 5-7). Use this as a reference for implementing each example.

---

## Overview

**Location:** `src/examples/parser/`

**Structure Pattern:**
```
XX_example_name/
├── README.md          # What it does, how to build, how to use
├── Makefile           # Build instructions
├── source files       # Implementation
├── test files         # Example inputs
└── expected outputs   # What should happen
```

---

# Week 5 Examples: Top-Down Parsing

## Example 05: FIRST/FOLLOW Calculator

**Directory:** `src/examples/parser/05_first_follow/`

### Purpose
Calculate FIRST and FOLLOW sets for context-free grammars by hand (with verification).

### Files to Create

#### `README.md`
```markdown
# FIRST/FOLLOW Set Calculator

## Purpose
Tool to calculate FIRST and FOLLOW sets for context-free grammars.
Helps verify hand calculations from Week 5 exercises.

## What You'll Learn
- How FIRST sets determine which production to use
- How FOLLOW sets handle ε-productions
- Why these sets are essential for LL(1) parsing

## Building
```bash
make
```

## Usage
```bash
./first_follow grammars/simple.txt
./first_follow grammars/expr.txt
```

## Example Output
```
Grammar:
  S ::= a B | B c
  B ::= b B | ε

FIRST sets:
  FIRST(S) = {a, b, c}
  FIRST(B) = {b, ε}

FOLLOW sets:
  FOLLOW(S) = {$}
  FOLLOW(B) = {c, $}

LL(1) Analysis:
  S is LL(1): YES
  - FIRST(a B) ∩ FIRST(B c) = {a} ∩ {b, c} = ∅
```
```

#### `first_follow.c` (or `.py`)
**Implementation Requirements:**
- Read grammar from file
- Parse production rules
- Calculate FIRST sets using algorithm from textbook (Ch 5, p.58-59)
- Calculate FOLLOW sets using algorithm (Ch 5, p.62-63)
- Check LL(1) property
- Pretty-print results

**Key Functions:**
```c
Set* compute_first(Symbol *sym, Grammar *g);
Set* compute_follow(Nonterminal *nt, Grammar *g);
bool is_ll1(Grammar *g);
```

#### `grammars/simple.txt`
```
S -> a B
S -> B c
B -> b B
B -> ε
```

#### `grammars/expr.txt`
```
E -> E + T
E -> T
T -> T * F
T -> F
F -> ( E )
F -> id
```

#### `grammars/mini3adr.txt`
```
program -> stmt_list
stmt_list -> stmt stmt_list
stmt_list -> ε
stmt -> ID = expr ;
expr -> term + expr
expr -> term
term -> ID
term -> NUM
```

#### `Makefile`
```makefile
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g

all: first_follow

first_follow: first_follow.c
	$(CC) $(CFLAGS) -o first_follow first_follow.c

clean:
	rm -f first_follow *.o

test: first_follow
	./first_follow grammars/simple.txt
	./first_follow grammars/expr.txt
	./first_follow grammars/mini3adr.txt
```

---

## Example 06: Recursive Descent Parser

**Directory:** `src/examples/parser/06_recursive_descent/`

### Purpose
Hand-written recursive descent parser for simple expression language.

### Files to Create

#### `README.md`
```markdown
# Recursive Descent Parser

## Purpose
Hand-written top-down parser for arithmetic expressions.
Demonstrates the direct translation from grammar to code.

## Grammar (LL(1) after left-recursion removal)
```
E  -> T E'
E' -> + T E' | - T E' | ε
T  -> F T'
T' -> * F T' | / F T' | ε
F  -> ( E ) | id | num
```

## What You'll Learn
- How recursive descent directly implements grammar
- Why LL(1) property makes this easy
- Connection between FIRST sets and if statements

## Building
```bash
make
```

## Usage
```bash
./parser "3 + 4 * 5"
./parser "(1 + 2) * 3"
```

## Example Output
```
Input: 3 + 4 * 5
Parse tree:
  E
  ├── T
  │   └── F: 3
  └── E'
      ├── +
      ├── T
      │   ├── F: 4
      │   └── T'
      │       ├── *
      │       └── F: 5
      └── E': ε

Parse: SUCCESS
```
```

#### `parser.c`
**Implementation Requirements:**
```c
typedef enum { ID, NUM, PLUS, MINUS, MUL, DIV, LPAREN, RPAREN, EOI } TokenType;

typedef struct {
    TokenType type;
    char *text;
} Token;

Token current_token;
int pos;

void parseE();
void parseEprime();
void parseT();
void parseTprime();
void parseF();
void match(TokenType expected);
Token next_token();

int main(int argc, char **argv) {
    // Tokenize input
    // Start parsing
    parseE();
    // Check for EOI
}
```

**Key Points:**
- One function per non-terminal
- Use FIRST sets in if conditions
- Match terminals or error
- Print parse tree as you go

#### `lexer.h` / `lexer.c`
Simple lexer to tokenize input:
```c
Token* tokenize(const char *input);
```

#### `test_cases.txt`
```
# Test cases: input | expected
3 + 4                  | SUCCESS
3 + 4 * 5              | SUCCESS
(1 + 2) * 3            | SUCCESS
3 + (4 * 5)            | SUCCESS
3 * 4 + 5 * 6          | SUCCESS
(3 + 4) * (5 - 2)      | SUCCESS
3 +                    | ERROR: Expected term after +
3 + * 4                | ERROR: Unexpected *
(3 + 4                 | ERROR: Expected )
```

#### `Makefile`
```makefile
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g

all: parser

parser: parser.c lexer.c
	$(CC) $(CFLAGS) -o parser parser.c lexer.c

clean:
	rm -f parser *.o

test: parser
	@echo "Testing recursive descent parser..."
	@./parser "3 + 4"
	@./parser "3 + 4 * 5"
	@./parser "(1 + 2) * 3"
```

---

## Example 07: rdp Tool Usage

**Directory:** `src/examples/parser/07_rdp_tool/`

### Purpose
Use rdp parser generator to automatically create parser from EBNF grammar.

### Files to Create

#### `README.md`
```markdown
# rdp Parser Generator Example

## Purpose
Demonstrate automatic parser generation using rdp tool.
Based on "mini" language from textbook (Ch 5, p.69-71).

## Grammar (EBNF)
From textbook Chapter 5:
```ebnf
program ::= {[var_dec | statement] ';'}.
var_dec ::= 'int' (ID ['=' e1])@','.
statement ::= ID '=' e1 | 'print' '(' (e1 | String)@',' ')'.
e1 ::= e2 {'+' e2 | '-' e2}.
e2 ::= e3 {'*' e3 | '/' e3}.
e3 ::= '+' e4 | '-' e4 | e4.
e4 ::= ID | INTEGER | '(' e1 ')'.
comment ::= COMMENT_NEST('(*' '*)').
String ::= STRING_ESC('"' '\\').
```

## Requirements
- rdp tool installed (if not available, document where to get it)

## Building
```bash
make
```

## Usage
```bash
./mini test_programs/test1.mini
./mini test_programs/test2.mini
```

## Example Program (test1.mini)
```
int a=3+4, b=1;
print("a is ", a, "\n");
b=a*2;
print("b is ", b, ", -b is ", -b, "\n");
```

## How It Works
1. `rdp` reads mini.bnf (EBNF grammar)
2. Generates mini.c (recursive descent parser in C)
3. Compile mini.c → working parser!
```

#### `mini.bnf`
```
TITLE "Mini Language Parser"
SUFFIX "mini"

program ::= {[var_dec | statement] ';'}.

var_dec ::= 'int' (ID ['=' e1])@','.

statement ::= ID '=' e1
            | 'print' '(' (e1 | String)@',' ')'.

e1 ::= e2 {'+' e2 | '-' e2}.
e2 ::= e3 {'*' e3 | '/' e3}.
e3 ::= '+' e4 | '-' e4 | e4.
e4 ::= ID | INTEGER | '(' e1 ')'.

comment ::= COMMENT_NEST('(*' '*)').
String ::= STRING_ESC('"' '\\').
```

#### `test_programs/test1.mini`
```
int a=3+4, b=1;
print("a is ", a, "\n");
b=a*2;
print("b is ", b, ", -b is ", -b, "\n");
int z = a;
print(z, "\n");
```

#### `test_programs/test2.mini`
```
int x, y, z;
x = 10;
y = 20;
z = x + y * 2;
print("Result: ", z, "\n");
```

#### `test_programs/test3.mini` (should fail)
```
int x
x = 5;  (* Missing semicolon above *)
```

#### `Makefile`
```makefile
all: mini

mini.c: mini.bnf
	rdp -omini mini.bnf

mini: mini.c
	gcc -o mini mini.c

clean:
	rm -f mini mini.c *.o

test: mini
	@echo "Test 1:"
	@./mini test_programs/test1.mini
	@echo ""
	@echo "Test 2:"
	@./mini test_programs/test2.mini
	@echo ""
	@echo "Test 3 (should fail):"
	@./mini test_programs/test3.mini || true
```

---

# Week 6 Examples: Bottom-Up Parsing

## Example 08: LR(0) DFA Construction

**Directory:** `src/examples/parser/08_lr0_dfa/`

### Purpose
Build LR(0) DFA and parse table from grammar.

### Files to Create

#### `README.md`
```markdown
# LR(0) DFA Construction

## Purpose
Tool to construct LR(0) DFA and parse tables from context-free grammars.
Helps visualize the state machine for LR parsing.

## What You'll Learn
- How closure operation finds all reachable items
- How move operation advances the dot
- Why LR(0) DFA recognizes viable prefixes
- When shift/reduce conflicts occur

## Building
```bash
make
```

## Usage
```bash
./lr0 grammars/simple.txt
./lr0 grammars/expr.txt --verbose
```

## Example Output
```
Grammar:
  S' -> S
  S -> a S b
  S -> c

LR(0) States:

State 0:
  S' -> . S
  S -> . a S b
  S -> . c

  On 'a': goto State 1
  On 'c': goto State 2
  On 'S': goto State 3

State 1:
  S -> a . S b
  S -> . a S b
  S -> . c

  On 'a': goto State 1
  On 'c': goto State 2
  On 'S': goto State 4

State 2:
  S -> c .

  REDUCE: S -> c

...

Parse Table:
       a     b     c     $  |  S
  0:   s1         s2       |  g3
  1:   s1         s2       |  g4
  2:   r2   r2   r2   r2  |
  3:              acc     |
  4:         s5           |
  5:   r1   r1   r1   r1  |

Grammar is LR(0): YES
```
```

#### `lr0.c` (or `.py`)
**Implementation Requirements:**
```c
typedef struct Item {
    int production;  // Which production
    int dot_pos;     // Where dot is
} Item;

typedef struct State {
    Set *items;      // Set of LR(0) items
    Map *transitions; // Symbol -> next state
} State;

Set* closure(Set *items, Grammar *g);
Set* move(Set *items, Symbol sym, Grammar *g);
State** build_dfa(Grammar *g, int *num_states);
Table* build_parse_table(State **states, int num_states, Grammar *g);
bool is_lr0(Table *table);
```

#### `grammars/simple.txt`
```
S -> a S b
S -> c
```

#### `grammars/expr.txt`
```
S -> E ;
E -> E + T
E -> T
T -> id
T -> num
```

#### `grammars/conflict.txt` (non-LR(0))
```
S -> L = R
S -> R
L -> * R
L -> id
R -> L
```

#### `Makefile`
```makefile
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g

all: lr0

lr0: lr0.c
	$(CC) $(CFLAGS) -o lr0 lr0.c

clean:
	rm -f lr0 *.o

test: lr0
	./lr0 grammars/simple.txt
	./lr0 grammars/expr.txt
	./lr0 grammars/conflict.txt
```

---

## Example 09: YACC Calculator

**Directory:** `src/examples/parser/09_yacc_calculator/`

### Purpose
Working calculator using YACC and Lex (from textbook Ch 6, p.102-105).

### Files to Create

#### `README.md`
```markdown
# YACC Calculator

## Purpose
Complete working calculator demonstrating YACC parser generator.
Based on example from textbook Chapter 6.

## Features
- Arithmetic: +, -, *, /
- Parentheses for grouping
- Operator precedence (*, / before +, -)
- Left-associativity
- Interactive mode
- Error recovery

## Building
```bash
make
```

## Usage
```bash
./calculator
> 1 + 1
2
> 3 * 4 + 5
17
> (3 + 4) * 5
35
> 10 / 2
5
> 5 - 3 - 1
1
```

## Grammar
```yacc
expr: expr '+' expr
    | expr '-' expr
    | expr '*' expr
    | expr '/' expr
    | '(' expr ')'
    | NUMBER
```

## Precedence
```yacc
%left '+' '-'
%left '*' '/'
```
```

#### `calc.y`
```yacc
%{
#include <stdio.h>
#include <stdlib.h>
int yylex(void);
void yyerror(char *s);
%}

%token NUMBER

%left '+' '-'
%left '*' '/'

%%

input: /* empty */
     | input line
     ;

line: '\n'
    | expr '\n' { printf("%d\n", $1); }
    | error '\n' { yyerrok; printf("Try again\n"); }
    ;

expr: '(' expr ')' { $$ = $2; }
    | expr '+' expr { $$ = $1 + $3; }
    | expr '-' expr { $$ = $1 - $3; }
    | expr '*' expr { $$ = $1 * $3; }
    | expr '/' expr {
        if ($3 == 0) {
            yyerror("Division by zero");
            $$ = 0;
        } else {
            $$ = $1 / $3;
        }
    }
    | NUMBER { $$ = $1; }
    ;

%%

#include "lex.yy.c"

void yyerror(char *s) {
    fprintf(stderr, "Error: %s\n", s);
}

int main(void) {
    printf("Calculator (Ctrl+D to exit)\n");
    printf("> ");
    return yyparse();
}
```

#### `calc.l`
```lex
%{
#include "y.tab.h"
%}

%%

[\t ]       ; /* ignore whitespace */
[0-9]+      { yylval = atoi(yytext); return NUMBER; }
\n|.        { return yytext[0]; }

%%

int yywrap(void) {
    return 1;
}
```

#### `test_cases.txt`
```
# Input | Expected Output
1 + 1      | 2
3 * 4      | 12
2 + 3 * 4  | 14
(2 + 3) * 4 | 20
10 / 2     | 5
10 - 5 - 2 | 3
```

#### `Makefile`
```makefile
all: calculator

y.tab.c y.tab.h: calc.y
	yacc -d calc.y

lex.yy.c: calc.l y.tab.h
	lex calc.l

calculator: y.tab.c lex.yy.c
	gcc -o calculator y.tab.c -lfl

clean:
	rm -f calculator y.tab.c y.tab.h lex.yy.c *.o

test: calculator
	@echo "Testing calculator..."
	@echo "1 + 1" | ./calculator
	@echo "3 * 4" | ./calculator
	@echo "2 + 3 * 4" | ./calculator
	@echo "(2 + 3) * 4" | ./calculator
```

---

## Example 10: YACC mini3adr Parser

**Directory:** `src/examples/parser/10_yacc_mini3adr/`

### Purpose
Parser for mini3adr language using YACC.

### Files to Create

#### `README.md`
```markdown
# mini3adr YACC Parser

## Purpose
Complete parser for mini3adr language demonstrating:
- Variable declarations
- Assignment statements
- Expression parsing with precedence
- Print statements
- Integration with lexer from Week 4

## Grammar
```
program: stmt_list
stmt_list: stmt_list stmt | ε
stmt: var_decl | assignment | print_stmt
var_decl: INT id_list SEMICOLON
assignment: ID ASSIGN expr SEMICOLON
print_stmt: PRINT LPAREN expr_list RPAREN SEMICOLON
expr: expr PLUS term | expr MINUS term | term
term: term MUL factor | term DIV factor | factor
factor: ID | NUM | LPAREN expr RPAREN
```

## Building
```bash
make
```

## Usage
```bash
./mini3adr test_programs/test1.m3a
./mini3adr test_programs/test2.m3a
```

## Example Program
```
int x, y, z;
x = 10;
y = 20;
z = x + y * 2;
print(x, y, z);
```
```

#### `mini3adr.y`
```yacc
%{
#include <stdio.h>
#include <stdlib.h>
#include "ast.h"

extern int yylex();
void yyerror(const char *s);
%}

%union {
    int ival;
    char *sval;
    struct ASTNode *node;
}

%token <sval> ID
%token <ival> NUM
%token INT PRINT
%token ASSIGN SEMICOLON COMMA LPAREN RPAREN
%token PLUS MINUS MUL DIV

%left PLUS MINUS
%left MUL DIV

%type <node> program stmt_list stmt var_decl assignment print_stmt
%type <node> expr term factor id_list expr_list

%%

program: stmt_list {
    root = $1;
    printf("Parse successful!\n");
}
;

stmt_list: /* empty */ { $$ = NULL; }
         | stmt_list stmt { $$ = make_stmt_list($1, $2); }
         ;

stmt: var_decl { $$ = $1; }
    | assignment { $$ = $1; }
    | print_stmt { $$ = $1; }
    ;

var_decl: INT id_list SEMICOLON {
    $$ = make_var_decl($2);
}
;

id_list: ID { $$ = make_id_node($1); }
       | id_list COMMA ID { $$ = append_id($1, $3); }
       ;

assignment: ID ASSIGN expr SEMICOLON {
    $$ = make_assignment($1, $3);
}
;

print_stmt: PRINT LPAREN expr_list RPAREN SEMICOLON {
    $$ = make_print($3);
}
;

expr_list: expr { $$ = $1; }
         | expr_list COMMA expr { $$ = append_expr($1, $3); }
         ;

expr: expr PLUS term { $$ = make_binop('+', $1, $3); }
    | expr MINUS term { $$ = make_binop('-', $1, $3); }
    | term { $$ = $1; }
    ;

term: term MUL factor { $$ = make_binop('*', $1, $3); }
    | term DIV factor { $$ = make_binop('/', $1, $3); }
    | factor { $$ = $1; }
    ;

factor: ID { $$ = make_id_node($1); }
      | NUM { $$ = make_num_node($1); }
      | LPAREN expr RPAREN { $$ = $2; }
      ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Parse error: %s\n", s);
}
```

#### `mini3adr.l`
```lex
%{
#include "y.tab.h"
#include <string.h>
%}

%%

"int"       { return INT; }
"print"     { return PRINT; }
[a-zA-Z_][a-zA-Z0-9_]* { yylval.sval = strdup(yytext); return ID; }
[0-9]+      { yylval.ival = atoi(yytext); return NUM; }
"="         { return ASSIGN; }
";"         { return SEMICOLON; }
","         { return COMMA; }
"("         { return LPAREN; }
")"         { return RPAREN; }
"+"         { return PLUS; }
"-"         { return MINUS; }
"*"         { return MUL; }
"/"         { return DIV; }
[ \t\n]     ; /* ignore whitespace */
"//".*      ; /* ignore comments */

%%

int yywrap(void) {
    return 1;
}
```

#### `ast.h`
```c
#ifndef AST_H
#define AST_H

typedef enum {
    NODE_VAR_DECL,
    NODE_ASSIGNMENT,
    NODE_PRINT,
    NODE_BINOP,
    NODE_ID,
    NODE_NUM,
    NODE_LIST
} NodeType;

typedef struct ASTNode {
    NodeType type;
    union {
        int ival;
        char *sval;
        struct {
            char op;
            struct ASTNode *left;
            struct ASTNode *right;
        } binop;
        struct {
            struct ASTNode *head;
            struct ASTNode *tail;
        } list;
    } data;
} ASTNode;

extern ASTNode *root;

ASTNode* make_var_decl(ASTNode *ids);
ASTNode* make_assignment(char *id, ASTNode *expr);
ASTNode* make_print(ASTNode *exprs);
ASTNode* make_binop(char op, ASTNode *left, ASTNode *right);
ASTNode* make_id_node(char *id);
ASTNode* make_num_node(int val);
ASTNode* make_stmt_list(ASTNode *list, ASTNode *stmt);
ASTNode* append_id(ASTNode *list, char *id);
ASTNode* append_expr(ASTNode *list, ASTNode *expr);
void print_ast(ASTNode *node, int indent);

#endif
```

#### `ast.c`
Implementation of AST node creation and printing functions.

#### `test_programs/test1.m3a`
```
int x, y, z;
x = 10;
y = 20;
z = x + y * 2;
print(x, y, z);
```

#### `test_programs/test2.m3a`
```
int a, b, c;
a = 5;
b = 3;
c = a * b + 2;
print(c);
```

#### `test_programs/test3_error.m3a` (should fail)
```
int x;
x = ;  /* Syntax error: missing expression */
```

#### `Makefile`
```makefile
CC = gcc
CFLAGS = -Wall -Wextra -g

all: mini3adr

y.tab.c y.tab.h: mini3adr.y
	yacc -d mini3adr.y

lex.yy.c: mini3adr.l y.tab.h
	lex mini3adr.l

mini3adr: y.tab.c lex.yy.c ast.c
	$(CC) $(CFLAGS) -o mini3adr y.tab.c ast.c -lfl

clean:
	rm -f mini3adr y.tab.c y.tab.h lex.yy.c *.o

test: mini3adr
	@echo "Test 1:"
	@./mini3adr test_programs/test1.m3a
	@echo ""
	@echo "Test 2:"
	@./mini3adr test_programs/test2.m3a
	@echo ""
	@echo "Test 3 (should fail):"
	@./mini3adr test_programs/test3_error.m3a || true
```

---

# Week 7 Examples: GLL Parsing (Optional/Advanced)

## Example 11: Basic GLL Parser

**Directory:** `src/examples/parser/11_gll_basic/`

### Purpose
Implement explicit stack version of recursive descent (from Ch 7, Section 7.2).

### Files to Create

#### `README.md`
```markdown
# Basic GLL Parser - Explicit Stacks

## Purpose
Transform recursive descent parser to use explicit stacks.
First step toward full GLL parsing.

## Grammar (LL(1))
```
S -> A S d | B S | ε
A -> a | c
B -> b
```

## What You'll Learn
- How to replace function calls with explicit stack
- Why explicit stacks are needed for GLL
- How goto labels replace function returns

## Building
```bash
make
```

## Usage
```bash
./gll_basic "acd"
./gll_basic "bcd"
./gll_basic "aadd"
```

## Algorithm
From textbook page 90-93, using explicit stack management instead of recursion.
```

#### `gll_basic.c`
**Implementation:** Explicit stack parser from textbook Section 7.2

#### Test inputs from textbook p.93:
- acd
- b
- aadd
- ε (empty)
- da (should fail)
- add
- ccd

#### `Makefile`
Standard build with test target.

---

## Example 12: Elementary GLL with Descriptors

**Directory:** `src/examples/parser/12_gll_descriptors/`

### Purpose
Handle non-LL(1) grammar using process descriptors (Ch 7, Section 7.3).

### Files to Create

#### `README.md`
```markdown
# GLL with Elementary Descriptors

## Purpose
Parse non-LL(1) grammar using parallel process descriptors.

## Grammar (Non-LL(1))
```
S -> A S d | B S | ε
A -> a | c
B -> a d | b
```

Note: FIRST(A) ∩ FIRST(B) = {a} ≠ ∅

## What You'll Learn
- How descriptors enable parallel processing
- Why set U prevents infinite loops
- How to handle non-determinism

## Example
Input "ad" has two possible parses:
1. A(a) S(ad parsed as A(a)Sd) d
2. B(ad) S(ε)

Both explored in parallel!
```

#### `gll_descriptors.c`
**Implementation:** Elementary descriptor-based GLL from Section 7.3

#### Test from textbook p.97:
- ad (shows parallel exploration)

#### `Makefile`
Standard build.

---

## Example 13: Full GLL with GSS

**Directory:** `src/examples/parser/13_gll_gss/`

### Purpose
Complete GLL parser with Graph-Structured Stack (Ch 7, Sections 7.4-7.5).

### Files to Create

#### `README.md`
```markdown
# Full GLL Parser with GSS

## Purpose
Complete GLL implementation using Graph-Structured Stacks.
Can handle ANY context-free grammar including left-recursion!

## Grammar
```
S -> a B c | A B d
A -> a | c
B -> b B | ε
```

## What You'll Learn
- How GSS shares stack structures
- Why contingent pops are needed
- How create() and pop() work together
- Why GLL is O(n³) worst case

## Example
Input "abbc" creates GSS with shared paths showing efficiency of structure sharing.
```

#### `gll_gss.c`
**Implementation:** Full GLL with GSS from Section 7.5

**Key Components:**
```c
typedef struct GSSNode {
    char *label;
    int input_pos;
    struct GSSNode **children;
    int num_children;
} GSSNode;

typedef struct Descriptor {
    char *label;
    GSSNode *stack;
    int input_pos;
} Descriptor;

GSSNode* create(char *label, GSSNode *parent, int pos);
void pop(GSSNode *node, int pos, Set *R);
void add_descriptor(Descriptor d, Set *R, Set *U);
```

#### Test from textbook p.99-101:
- abbc (shows GSS construction)

#### `Makefile`
Standard build.

#### `visualize_gss.py` (optional)
Python script to visualize GSS as graph using graphviz.

---

## Summary

### Total Files to Create

**Week 5 (3 examples):**
- 05_first_follow: 8 files
- 06_recursive_descent: 7 files
- 07_rdp_tool: 6 files

**Week 6 (3 examples):**
- 08_lr0_dfa: 7 files
- 09_yacc_calculator: 6 files
- 10_yacc_mini3adr: 10 files

**Week 7 (3 examples):**
- 11_gll_basic: 5 files
- 12_gll_descriptors: 5 files
- 13_gll_gss: 6 files

**Total:** ~60 files across 9 directories

### Implementation Priority

**Essential (Weeks 5-6):**
1. Example 05 - FIRST/FOLLOW calculator (foundational)
2. Example 06 - Recursive descent (demonstrates technique)
3. Example 09 - YACC calculator (practical tool)
4. Example 10 - mini3adr parser (your language!)

**Helpful:**
5. Example 07 - rdp tool (if available)
6. Example 08 - LR(0) DFA (understanding LR)

**Advanced/Optional (Week 7):**
7-9. Examples 11-13 - GLL parsers (research-level)

### Building Strategy

1. **Start simple:** Example 06 (recursive descent) is easiest to understand
2. **Tool mastery:** Example 09 (YACC calculator) teaches practical skill
3. **Your language:** Example 10 (mini3adr) directly useful
4. **Theory depth:** Examples 05 and 08 for hand calculations
5. **Optional:** GLL examples for advanced understanding

---

## Notes for Implementation

- All examples follow consistent structure (README, Makefile, source, tests)
- Test files include both success and failure cases
- Makefiles have `test` target for automated testing
- Code should be well-commented with references to textbook pages
- README files explain both what and why

This blueprint provides complete specifications for future implementation!
