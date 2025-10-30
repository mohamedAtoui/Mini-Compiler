# mini3adr Language Specification

## Overview
mini3adr is a simple imperative language designed for learning compiler construction. It compiles to three-address code (TAC).

**Current Status:** In Development - You'll define this as you learn!

---

## Design Philosophy
- **Simple**: Focus on core compilation concepts
- **Explicit**: All operations are clear and unambiguous
- **Educational**: Easy to understand and implement

---

## Language Features (To Be Defined)

### Data Types
> You'll define these in Phase 0, Week 2

Supported types:
- (To be filled in by you)


---

### Variables and Declarations
> Define syntax for declaring variables

Example:
```
// Add your syntax here
```

---

### Operators
> You'll specify which operators mini3adr supports

**Arithmetic operators:**
- (List them)

**Comparison operators:**
- (List them)

**Logical operators:**
- (List them)

**Operator precedence (highest to lowest):**
1.
2.
3.

---

### Control Flow Structures

#### If Statements
> Define the syntax

Example:
```
// Your syntax here
```

#### While Loops
> Define the syntax

Example:
```
// Your syntax here
```

---

### Expressions
> How do expressions work in mini3adr?

Examples:
```
// Add examples of valid expressions
```

---

### Statements
> What kinds of statements exist?

1. **Assignment statements**
   - Syntax:
   - Example:

2. **Declaration statements**
   - Syntax:
   - Example:

3. **Control flow statements**
   - if, while (see above)

---

### Comments
> How do you write comments?

Syntax:
```
// Your design
```

---

## Complete Example Programs

### Example 1: Simple Arithmetic
```
// You'll write example programs here
```

### Example 2: Conditional
```
// Another example
```

### Example 3: Loop
```
// Another example
```

---

## Three-Address Code Output

### TAC Format
> How should your compiler output TAC?

Example:
```
// Show TAC format
```

### TAC Instructions Needed
> What TAC instructions will your compiler generate?

- Binary operations: `t1 = x + y`
- Assignments: `x = t1`
- (Add more)

---

## Lexical Conventions

### Keywords (Reserved Words)
> Complete this list in Phase 1

- `if`
- `while`
- (More to add)

### Identifiers
> Rules for valid identifiers

Pattern:
- Start with:
- Can contain:
- Cannot be:

Examples of valid identifiers:
-
-

### Literals

**Integer literals:**
- Pattern:
- Examples:

**Boolean literals** (if supported):
-

---

## Grammar (Formal Specification)

**Context-Free Grammar for mini3adr** (based on Weeks 5-6 learning)

### Complete BNF Grammar

```bnf
<program> ::= <stmt_list>

<stmt_list> ::= <stmt> <stmt_list>
              | ε

<stmt> ::= <var_decl>
         | <assignment>
         | <print_stmt>
         | <if_stmt>
         | <while_stmt>

<var_decl> ::= 'int' <id_list> ';'

<id_list> ::= ID
            | <id_list> ',' ID

<assignment> ::= ID '=' <expr> ';'

<print_stmt> ::= 'print' '(' <expr_list> ')' ';'

<expr_list> ::= <expr>
              | <expr_list> ',' <expr>

<if_stmt> ::= 'if' '(' <condition> ')' <block>
            | 'if' '(' <condition> ')' <block> 'else' <block>

<while_stmt> ::= 'while' '(' <condition> ')' <block>

<block> ::= '{' <stmt_list> '}'
          | <stmt>

<condition> ::= <expr> <relop> <expr>

<relop> ::= '<' | '<=' | '>' | '>=' | '==' | '!='

<expr> ::= <expr> '+' <term>
         | <expr> '-' <term>
         | <term>

<term> ::= <term> '*' <factor>
         | <term> '/' <factor>
         | <factor>

<factor> ::= ID
           | NUM
           | '(' <expr> ')'
           | '+' <factor>
           | '-' <factor>
```

### EBNF Grammar (More Concise)

Using EBNF notation from Week 5:

```ebnf
program ::= {stmt}.

stmt ::= var_decl | assignment | print_stmt | if_stmt | while_stmt.

var_decl ::= 'int' (ID)@',' ';'.

assignment ::= ID '=' expr ';'.

print_stmt ::= 'print' '(' (expr)@',' ')' ';'.

if_stmt ::= 'if' '(' condition ')' block ['else' block].

while_stmt ::= 'while' '(' condition ')' block.

block ::= '{' {stmt} '}'
        | stmt.

condition ::= expr relop expr.

relop ::= '<' | '<=' | '>' | '>=' | '==' | '!='.

expr ::= term {('+' | '-') term}.

term ::= factor {('*' | '/') factor}.

factor ::= ID
         | NUM
         | '(' expr ')'
         | ('+' | '-') factor.
```

### Grammar Properties

**After left-recursion removal (for top-down parsing):**

```bnf
<expr> ::= <term> <expr_rest>
<expr_rest> ::= '+' <term> <expr_rest>
              | '-' <term> <expr_rest>
              | ε

<term> ::= <factor> <term_rest>
<term_rest> ::= '*' <factor> <term_rest>
              | '/' <factor> <term_rest>
              | ε
```

**For bottom-up parsing (YACC):** Use the original left-recursive grammar with precedence declarations:

```yacc
%left '+' '-'
%left '*' '/'
```

### FIRST and FOLLOW Sets

**FIRST Sets:**
```
FIRST(program) = {int, ID, print, if, while, ε}
FIRST(stmt) = {int, ID, print, if, while}
FIRST(expr) = {ID, NUM, (, +, -}
FIRST(term) = {ID, NUM, (, +, -}
FIRST(factor) = {ID, NUM, (, +, -}
```

**FOLLOW Sets:**
```
FOLLOW(program) = {$}
FOLLOW(stmt) = {int, ID, print, if, while, }, $}
FOLLOW(expr) = {;, ), ,,  <, <=, >, >=, ==, !=}
FOLLOW(term) = {+, -, ;, ), ,, <, <=, >, >=, ==, !=}
FOLLOW(factor) = {*, /, +, -, ;, ), ,, <, <=, >, >=, ==, !=}
```

### Grammar Analysis

**LL(1) Property:** After left-recursion removal, YES
**LR(1) Property:** YES (original grammar)
**Ambiguity:** Resolved by operator precedence

**Operator Precedence (high to low):**
1. Unary +, -
2. *, /
3. +, -
4. Relational operators (<, >, etc.)

**Associativity:**
- All binary operators: left-associative
- Unary operators: right-associative

---

## Semantic Rules

### Type System
> What are the type rules?

- Integer operations produce integers
- (Define more rules)

### Scoping Rules
> How do variables work?

- (Define scope rules - global only? blocks?)

---

## Error Handling

### Compile-Time Errors

**Lexical errors:**
-

**Syntax errors:**
-

**Semantic errors:**
-

---

## Future Extensions (Optional)
Ideas for expanding mini3adr after completing the basic compiler:
- Functions?
- Arrays?
- More data types?
-

---

## Notes and Design Decisions

Use this space to document why you made certain choices:

-
-
-
