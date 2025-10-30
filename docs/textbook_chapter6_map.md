# CS3470 Chapter 6: Syntax Analysis II – Bottom-Up Parsers - Complete Map

**Source:** CS3470_6.pdf
**Pages:** 89-107 (19 pages)
**Topic:** Bottom-Up Parsing (LR Parsing, YACC)

---

## Chapter Overview

This chapter introduces **bottom-up parsing techniques**, focusing on **LR parsing** methods. Bottom-up parsers handle a larger class of grammars than LL parsers, including left-recursive grammars.

**Main Pipeline:**
```
Grammar → LR(0) Items → DFA → Parse Table → Stack-Based Parser → YACC Tool
```

---

## Section Breakdown

### 📖 Introduction (Page 89)

**Key Points:**
- **Large class** of grammars cannot be parsed with LL techniques
- Some grammars impossible to rewrite as LL(1)
- Bottom-up techniques handle more grammars
- **Hierarchy:** LR(0) ⊂ SLR(1) ⊂ LALR ⊂ LR(1)
- LALR used by YACC (most common parser generator)

**Goal:** Find strings Y₁Y₂...Yₘ such that:
```
S *⇒ Y₁Y₂...Yₘ ⇒ X₁X₂...Xₙ (input)
```

**Reduction:** Replace RHS of production with its LHS

---

### 📖 Section 6.1: State Machines for Finding Derivations (Pages 89-93)

**Key Concept:** Construct NFA that reads input and either:
- Reports error, or
- Stops at reduction state identifying production to use

**Example Grammar:**
```
S' ::= S        (augmented start)
S ::= E;
E ::= E + T | T
T ::= 0 | 1
```

**NFA Construction Process:**
1. Start with augmented start symbol S'
2. Create node ·S (looking for S)
3. For S ::= E;, create node ·E;
4. For each alternate of E, create nodes ·E+T and ·T
5. Continue recursively for all non-terminals
6. Terminals consume input; non-terminals use ε-transitions
7. **Reduction states:** node containing complete production (X ::= α·)

**NFA Features:**
- **Square nodes:** Production selection points
- **Round nodes:** Matching states
- **ε-arrows:** Non-consuming transitions
- **Labeled arrows:** Consume input symbol
- **Reduction states:** Completed production found

**Parse Example:** Input "E+1;"

```
State Sequence:
0 → (read E) → 2 → (read +) → 7 → (read 1) → 5
→ (reduce T::=1) → back with T → 8
→ (reduce E::=E+T) → back with E → read ;
→ reduce S::=E; → accept
```

---

### 📖 Section 6.2: Using the State Machine to Parse (Pages 92-93)

**Parsing Algorithm:**
1. Begin in start state
2. At each stage:
   - Move along ε-arrow, or
   - Read next input symbol and move along labeled arrow
3. If no moves possible: parse fails
4. If reduction state reached: replace substring with non-terminal

**Handle:** The string replaced during reduction

**Example Trace:** Parsing "0+1;" shows step-by-step state transitions with input position tracking

---

### 📖 Section 6.3: DFAs and LR(0) Parse Tables (Pages 93-96)

**Problem:** NFA is non-deterministic → backtracking needed
**Solution:** Use subset construction to create DFA

#### 6.3.1: DFAs from Grammars via Subset Construction (Pages 93-94)

**Definitions:**
- **LR(0)-item:** Production with dot: A ::= γ·α
- **Closure cl(P):** Smallest set containing P and all B ::= ·β where A ::= γ·Bα ∈ P
- **Move function:** move(P,X) = cl(Pₓ) where Pₓ = {A ::= γX·α | A ::= γ·Xα ∈ P}

**Closure Operation:**
```
closure(I) = I
repeat until no changes:
    for each item A ::= α·Bβ in I:
        for each production B ::= γ:
            add B ::= ·γ to I
```

#### 6.3.2: Algorithm to Directly Construct LR(0) DFA (Pages 94-95)

**Steps:**
1. Create start state: 0 = cl({S' ::= ·S})
2. For each symbol X: form cl(0ₓ)
   - If non-empty and new: add as new state
   - Draw arrow labeled X
3. Repeat for all new states
4. Mark cl(0_S) as accepting state
5. **Reduction states:** contain items A ::= α·

**Example:** Complete DFA construction for arithmetic expression grammar

#### 6.3.3: Parsing with a DFA (Page 95)

**Algorithm:**
- Read input symbol and transition to next state
- If reduction state: replace RHS with LHS, restart
- If no transition: parse fails
- If accepting state with $: success

#### 6.3.4: LR(0) Grammars (Pages 95-96)

**Definition:** Grammar is LR(0) if parse table has:
- No multiple entries
- No rows with both reduction and terminal entry

**Parse Table Structure:**
- **Rows:** states
- **Columns:** input symbols
- **Entries:** next states or reduction actions

**Example Table:** 8 states × 7 columns showing state transitions and reductions

**Parse Example:** Complete trace of "0+1;" with stack states

**Relationship:** LR(0) ⊂ SLR(1), but LL(1) ⊄ LR(0) and LR(0) ⊄ LL(1)

---

### 📖 Section 6.4: Stack Based Implementation (Pages 96-97)

**Key Idea:** Use explicit stack instead of repeated DFA runs

**Stack Contents:** Alternating states and grammar symbols
**Initial Stack:** $, state 0

**Algorithm:**
1. Look at top state
2. If non-reducing: read input, push symbol and next state
3. If reducing: pop RHS length × 2 elements, push LHS and goto state
4. If accepting and input = $: success

**Example:** Detailed trace of "0+1;" showing stack evolution:

```
Step  Stack                Action
0     $ 0                  read 0
1     $ 0 0 4              reduce T::=0 (pop 2, push T)
2     $ 0 T 3              reduce E::=T (pop 2, push E)
3     $ 0 E 2              read +
4     $ 0 E 2 + 7          read 1
5     $ 0 E 2 + 7 1 5      reduce T::=1 (pop 2, push T)
6     $ 0 E 2 + 7 T 8      reduce E::=E+T (pop 6, push E)
7     $ 0 E 2              read ;
8     $ 0 E 2 ; 6          reduce S::=E; (pop 4, push S)
9     $ 0 S 1              accept
```

---

### 📖 Section 6.5: SLR(1) Parse Tables (Pages 97-101)

#### 6.5.1: A Non-LR(0) Grammar (Pages 97-99)

**Problem Grammar:**
```
S' ::= S
S ::= L=R | R
L ::= *R | a
R ::= L
```

**Issue:** State 2 contains {S ::= L·=R, R ::= L·}
- Don't know whether to reduce or shift '='
- Multiple entry in parse table

**Solution:** Use 1 symbol lookahead before deciding

#### 6.5.2: Algorithm to Construct SLR(1) Parse Table (Pages 99-100)

**Steps:**
1. Augment grammar with S' ::= S
2. Number all productions
3. Construct LR(0) states as before
4. Build table with shift (sn) and reduce (rk) entries:
   - **Shift:** If m = cl(nₓ) and X is terminal: put sm in (n,X)
   - **Goto:** If m = cl(nₓ) and X is non-terminal: put gm in (n,X)
   - **Reduce:** If n contains A ::= α· and x ∈ FOLLOW(A): put rk in (n,x)
   - **Accept:** If n contains S' ::= S·: put acc in (n,$)

**Key Difference from LR(0):**
Only place reductions in columns where lookahead ∈ FOLLOW(LHS)

#### 6.5.3: SLR(1) Grammars (Page 100)

**Definition:** Grammar is SLR(1) if resulting table has at most one entry per position

**Example:** Productions numbered 0-6, complete SLR(1) table showing shift/reduce/goto actions

**Parse Table Format:**
```
State | a    | +    | ;    | $    | E    | T
------|------|------|------|------|------|------
  0   | s4   |      |      |      | g2   | g3
  1   |      |      |      | acc  |      |
  2   |      | s7   | s6   |      |      |
  ...
```

Where:
- **sn** = shift and push state n
- **rk** = reduce using production k
- **gn** = goto state n
- **acc** = accept

#### 6.5.4: Stack Based SLR Parsing (Pages 100-101)

**Algorithm:**
1. Start with $ and state 0 on stack
2. Look at state n on top and current input x
3. Read (n,x) entry:
   - **acc:** Report success
   - **blank:** Report error
   - **sm:** Push x and m, advance input
   - **rk:** Pop RHS elements, find production A ::= X₁...Xⱼ, push A and goto state
4. Continue until success/failure

**Example:** Complete trace of "0+1;" with 11 steps

**Relationships:** LR(0) ⊂ SLR(1), but LL(1) ⊄ SLR(1) and SLR(1) ⊄ LL(1)

---

### 📖 Section 6.6: LR(1) and LALR Parse Tables (Pages 101-102)

**Problem:** Some grammars still not SLR(1)

**Example:**
```
S' ::= S
S ::= L=R | R
L ::= *R | a
R ::= L
```

**Issue:** State 2 has conflict between shift '=' and reduce R ::= L
- FOLLOW(L) and FOLLOW(R) both contain '='
- SLR(1) not powerful enough

**LR(1) Solution:**
- Use **local lookahead** instead of FOLLOW sets
- LR(1) items: [A ::= α·β, a] where 'a' is lookahead terminal
- Significantly increases states (state explosion!)
- Handles most practical grammars

**LALR (Look-Ahead LR):**
- Merge LR(1) states differing only in lookahead
- Same number of states as SLR(1)
- Used by **YACC** parser generator
- Practical compromise between power and size

**Grammar Class Hierarchy:**
```
LR(0) ⊂ SLR(1) ⊂ LALR ⊂ LR(1)
```

**Inclusion with LL(1):**
- LL(1) ⊂ LR(1)
- LL(1) ⊄ SLR(1) and SLR(1) ⊄ LL(1)

---

### 📖 Section 6.7: YACC (Yet Another Compiler-Compiler) (Pages 102-105)

**Overview:**
- UNIX standard parser generator
- Based on LALR parsing
- Input structure similar to Lex

**Input File Structure:**
```
declarations
%%
rules
%%
programs
```

#### Grammar File Example (test.y):

```c
%{
#include<stdio.h>
%}

%token NUMBER
%left '+' '-'
%left '*' '/'

%%

comm: comm '\n'
    | /* empty */
    | comm expr '\n' {printf("%d\n", $2);}
    | comm error '\n' {yyerrok; printf("Try again\n");}
    ;

expr: '(' expr ')' { $$ = $2; }
    | expr '+' expr { $$ = $1 + $3; }
    | expr '-' expr { $$ = $1 - $3; }
    | expr '*' expr { $$ = $1 * $3; }
    | expr '/' expr { $$ = $1 / $3; }
    | NUMBER
    ;

%%

#include "lex.yy.c"

yyerror(s) char *s; {
    printf("%s\n", s);
}

main() {
    return yyparse();
}
```

#### Corresponding Lex File (test.l):

```lex
%%
[\t ]      ; /* ignore whitespace */
[0-9]+     {yylval = atoi(yytext); return NUMBER;}
\n|.       {return yytext[0];}
```

#### Build Process:

```bash
lex test.l              # creates lex.yy.c
yacc test.y             # creates y.tab.c
cc y.tab.c -lfl -o calculator
./calculator            # run it
```

#### Semantic Actions:

- **$1, $2, ...$n:** refer to values of symbols in production
- **$$:** represents value of LHS
- **yylval:** passes token values from lexer to parser
- **yyparse():** main parser function
- **yyerror():** error reporting function
- **yyerrok:** macro to recover from errors

**Example Action:**
```c
expr '+' expr { $$ = $1 + $3; }
```
Adds values of left expr ($1) and right expr ($3), assigns to result ($$)

#### Testing:

```
Input:  1+1        → Output: 2
Input:  3-4-5      → Output: -6
Input:  3-(4-5)    → Output: 4
Input:  ((5)       → Output: syntax error
```

#### Precedence and Associativity:

**Declarations:**
```c
%left '+' '-'       // left-associative, lower precedence
%left '*' '/'       // left-associative, higher precedence
%right '='          // right-associative
%nonassoc '<' '>'   // non-associative
```

**Precedence Rules:**
- Later declarations have higher precedence
- Resolves shift/reduce conflicts automatically
- Left-associative: reduce on conflict
- Right-associative: shift on conflict

---

### 📖 Section 6.8: Ambiguity in LR Parsers (Page 105)

**Issue:** Grammar ambiguity causes shift/reduce conflicts

**Longest Match Strategy:**
- **Shift** rather than reduce in shift/reduce conflict
- Implements longest match (continue matching γaβ instead of reducing γ)
- Correctly resolves if-then-else ambiguity

**Implementation:** Remove reductions from shift/reduce conflicts

**Warning:** Only works correctly for ambiguities. For other conflicts, may incorrectly reject valid strings.

**Classic Example:**
```
S ::= 'if' B 'then' S E
E ::= 'else' S | ε
```

**Conflict:** After "if B then if B then S", seeing 'else':
- Shift: associate with inner if (correct)
- Reduce E ::= ε: associate with outer if (wrong)

Choosing shift gives correct behavior: else binds to nearest if.

---

### 📖 Section 6.9: Why Have a Scanner? (Pages 106-107)

**Question:** Why not define grammar over ASCII characters?

#### Three Main Reasons:

**1. Efficiency:**
- Character-level file I/O is very slow
- Backtracking with single-character seeks may be impossible
- Common operations (identifiers, keywords) benefit from specialized code
- Keyword lookup in symbol table more efficient than cascaded if statements
- Fewer tokens → more efficient parsing techniques (fewer states!)

**Performance Example:**
- 1000 characters → 200 tokens
- Parser with 200-token grammar: manageable
- Parser with 1000-character grammar: impractical

**2. Error Reporting:**
- Character-level grammar "too close" to see meaningful errors
- **Token-level:** "scanned 'else' whilst expecting 'then'" (clear!)
- **Character-level:** hard to generate meaningful messages

**Example Analysis:** "if a=b else c=13 then d=14;"
- Token-level: clearly see 'else' before 'then'
- Character-level: just see characters, harder to diagnose

**3. Removing Formatting:**
- **Fixed format** (FORTRAN, assemblers): statements at specific columns
- **Free format** (modern languages): arbitrary whitespace between tokens
- Single-level CFG for free format would be immense
- Scanner acts as **normalizing filter:**
  - Removes whitespace
  - Removes comments
  - Presents clean token stream

**Historical Evolution:**
- Early: FORTRAN fixed format (column 7 start, line numbers in cols 1-5)
- Modern: Free format with arbitrary whitespace/comments
- Lexer handles low-level formatting issues
- Parser sees simplified token stream

**Conclusion:** Two-phase approach (scanner + parser) is practical necessity!

---

## Important Algorithms Summary

| Algorithm | Input | Output | Purpose | Page |
|-----------|-------|--------|---------|------|
| Closure | Item set | Item set | Find all items reachable via ε | 94 |
| Move | Item set, symbol | Item set | Advance dot over symbol | 94 |
| LR(0) DFA Construction | Grammar | DFA | Build state machine | 94-95 |
| LR(0) Parse Table | DFA | Table | Create parsing table | 95-96 |
| SLR(1) Parse Table | DFA, FOLLOW | Table | Add lookahead | 99-100 |
| Stack-Based Parsing | Table, input | Success/fail | Execute parser | 96-97, 100-101 |

---

## Key Algorithms in Detail

### **Closure Operation (Page 94)**

```
closure(I):
    J = I
    repeat until no changes:
        for each item A ::= α·Bβ in J:
            for each production B ::= γ:
                if B ::= ·γ not in J:
                    add B ::= ·γ to J
    return J
```

### **Move Operation (Page 94)**

```
move(I, X):
    J = ∅
    for each item A ::= α·Xβ in I:
        add A ::= αX·β to J
    return closure(J)
```

### **LR(0) DFA Construction (Page 94-95)**

```
states = {closure({S' ::= ·S})}
queue = states
while queue not empty:
    I = remove from queue
    for each symbol X:
        J = move(I, X)
        if J ≠ ∅:
            if J not in states:
                add J to states and queue
            add transition I →(X)→ J
```

### **SLR(1) Parse Table Construction (Page 99-100)**

```
For each state I and symbol X:
    1. If A ::= α·Xβ in I and J = move(I,X):
       - If X is terminal: ACTION[I,X] = shift J
       - If X is non-terminal: GOTO[I,X] = J

    2. If A ::= α· in I:
       - For each terminal x in FOLLOW(A):
           ACTION[I,x] = reduce A ::= α

    3. If S' ::= S· in I:
       - ACTION[I,$] = accept
```

### **Stack-Based LR Parser (Page 96-97)**

```
stack = [0]  // state 0
input = token stream + $

while true:
    state = top(stack)
    token = current input
    action = TABLE[state, token]

    if action == shift n:
        push token
        push n
        advance input

    else if action == reduce A ::= β:
        pop 2 * |β| elements
        state = top(stack)
        push A
        push GOTO[state, A]

    else if action == accept:
        return success

    else:
        return error
```

---

## Parse Table Structure

### **ACTION Table:**
- Rows: states
- Columns: terminals (+ $)
- Entries:
  - **sn:** shift and push state n
  - **rk:** reduce using production k
  - **acc:** accept
  - **blank:** error

### **GOTO Table:**
- Rows: states
- Columns: non-terminals
- Entries: state numbers

### **Combined Table Example:**

```
       ACTION                    GOTO
State | a  | b  | c  | $  |  S | A | B
------|----|----|----|----|----|----|----
  0   | s3 |    |    |    | g1 | g2 |
  1   |    |    |    |acc |    |    |
  2   |    | s4 |    |    |    |    | g5
  3   | r2 | r2 | r2 | r2 |    |    |
  4   |    |    | s6 |    |    |    |
  5   | r1 | r1 | r1 | r1 |    |    |
  6   | r3 | r3 | r3 | r3 |    |    |
```

---

## Grammar Class Comparisons

| Property | LL(1) | LR(0) | SLR(1) | LALR | LR(1) |
|----------|-------|-------|--------|------|-------|
| **Left recursion** | ✗ No | ✓ Yes | ✓ Yes | ✓ Yes | ✓ Yes |
| **Ambiguity handling** | Limited | No | Limited | Good | Best |
| **Table size** | Small | Small | Small | Small | Large |
| **Power** | Weakest | Weak | Medium | Strong | Strongest |
| **Practical use** | rdp | Rare | Academic | YACC | Rare |
| **Speed** | Fast | Fast | Fast | Fast | Fast |

**Inclusion Relationships:**
```
LL(1) ⊂ LR(1)
LR(0) ⊂ SLR(1) ⊂ LALR ⊂ LR(1)

But: LL(1) ⊄ SLR(1) and SLR(1) ⊄ LL(1)
```

---

## YACC Quick Reference

### **File Structure:**

```c
%{
// C declarations
#include <stdio.h>
%}

// Yacc declarations
%token TOKEN1 TOKEN2
%left '+' '-'
%left '*' '/'

%%

// Grammar rules with actions
rule: alternate1 { action1 }
    | alternate2 { action2 }
    ;

%%

// C code
#include "lex.yy.c"
int main() { return yyparse(); }
void yyerror(char *s) { fprintf(stderr, "%s\n", s); }
```

### **Common Declarations:**

```c
%token NAME          // declare token
%left OP             // left-associative
%right OP            // right-associative
%nonassoc OP         // non-associative
%start symbol        // start symbol (default: first)
%type <type> symbol  // union type for symbol
```

### **Semantic Values:**

```c
%union {
    int ival;
    float fval;
    char *sval;
}

%token <ival> NUMBER
%token <sval> STRING
%type <fval> expr
```

### **Actions and Variables:**

```c
expr: expr '+' term { $$ = $1 + $3; }
```
- **$$:** value of LHS (result)
- **$1:** value of first RHS symbol
- **$2:** value of second RHS symbol
- **$3:** value of third RHS symbol

### **Special Functions:**

```c
int yyparse(void);     // main parser function
void yyerror(char *s); // error handler (must define)
int yylex(void);       // lexer function (from Lex)
extern int yylval;     // semantic value from lexer
extern char *yytext;   // token text from lexer
yyerrok;               // recover from error
yyclearin;             // discard lookahead token
```

### **Command-Line Usage:**

```bash
yacc file.y           # creates y.tab.c
yacc -d file.y        # creates y.tab.c and y.tab.h
yacc -v file.y        # creates y.output (debugging)
cc y.tab.c -ly -o parser
```

---

## Common Patterns

### **Expression Grammar with Precedence:**

```c
%left '+' '-'
%left '*' '/'
%right UMINUS

%%

expr: expr '+' expr { $$ = $1 + $3; }
    | expr '-' expr { $$ = $1 - $3; }
    | expr '*' expr { $$ = $1 * $3; }
    | expr '/' expr { $$ = $1 / $3; }
    | '-' expr %prec UMINUS { $$ = -$2; }
    | '(' expr ')' { $$ = $2; }
    | NUMBER
    ;
```

### **Statement List:**

```c
stmt_list: /* empty */
         | stmt_list stmt
         ;

stmt: expr ';'
    | IF '(' expr ')' stmt
    | WHILE '(' expr ')' stmt
    | '{' stmt_list '}'
    ;
```

### **Error Recovery:**

```c
stmt: expr ';'
    | error ';' { yyerrok; printf("Error recovered\n"); }
    ;
```

---

## Page Reference Quick Guide

| Topic | Pages |
|-------|-------|
| Introduction | 89 |
| State machines for derivations | 89-93 |
| Using state machine to parse | 92-93 |
| DFA construction | 93-94 |
| LR(0) algorithm | 94-95 |
| LR(0) parsing | 95-96 |
| Stack-based implementation | 96-97 |
| Non-LR(0) grammar example | 97-99 |
| SLR(1) algorithm | 99-100 |
| SLR(1) parsing | 100-101 |
| LR(1) and LALR | 101-102 |
| YACC tool | 102-105 |
| Ambiguity handling | 105 |
| Why scanner? | 106-107 |

---

## Important Notes

1. **Bottom-up = right-most derivation in reverse**
2. **LR(0) items track parsing progress** with dot notation
3. **Closure adds all productions** for non-terminals after dot
4. **Move advances dot** over a symbol
5. **SLR(1) uses FOLLOW sets** for lookahead
6. **LALR is practical compromise** - used by YACC
7. **Shift/reduce conflicts** often resolved by shifting (longest match)
8. **Reduce/reduce conflicts** indicate grammar problems
9. **Scanner essential** for efficiency and error reporting
10. **YACC actions use $$, $1, $2, ...** for semantic values

---

This map covers **ALL** of Chapter 6. Use it to:
- Navigate the textbook quickly
- Find algorithms and formulas
- Reference page numbers
- Build LR parsers by hand
- Use YACC effectively
- Understand bottom-up parsing theory

**Next:** Chapter 7 (GLL Parsing) for the most general technique!
