# CS3470 Chapter 5: Syntax Analysis I – Top Down Parsers - Complete Map

**Source:** CS3470_5.pdf
**Pages:** 51-73 (23 pages)
**Topic:** Top-Down Parsing (LL(1), Recursive Descent, rdp tool)

---

## Chapter Overview

This chapter introduces **syntax analysis (parsing)**, focusing on **top-down parsing techniques**. You'll learn how parsers check if token sequences form valid programs and build derivation trees.

**Main Pipeline:**
```
Context-Free Grammar → FIRST/FOLLOW Sets → LL(1) Check → Recursive Descent → Working Parser
```

---

## Section Breakdown

### 📖 Introduction (Page 51)

**Key Points:**
- Syntax analysis goes beyond just checking correctness
- Output: derivation trees for semantic analysis
- Need formal grammar definitions
- No single technique works for all grammars

---

### 📖 Section 5.1: Parsing Techniques and Efficiency (Pages 51-52)

**Key Concepts:**
- General CF parsing: O(n^2.37) or O(n^3) - **impractical!**
  - Example: 1000 tokens = 15 minutes; 2000 tokens = 2 hours
- Linear-time parsing requires language restrictions
- Approach: study efficient techniques and compatible grammars

**Why This Matters:**
Real compilers need O(n) performance for practical use.

---

### 📖 Section 5.2: Grammars and Languages (Pages 52-53)

**Context-Free Grammar Definition:**

A grammar G = (N, T, S, P) where:
- **N:** finite set of non-terminals
- **T:** finite set of terminals (tokens)
- **S:** start symbol (S ∈ N)
- **P:** production rules (X ::= β)

**Example Grammar:**
```
terminals: 'if', 'else', 'stop', '=', '(', ')', 'id', 'digit', 'skip'
non-terminals: stmt, exp
start: stmt

rules:
  stmt ::= 'stop'
         | 'skip'
         | 'if' '(' exp ')' stmt 'else' stmt
         | 'if' '(' exp ')' stmt
  exp ::= 'id' '=' 'digit'
        | 'id' '<' 'digit'
```

**Important Definitions:**
- **Derivation:** S ⇒ α₁ ⇒ ... ⇒ αₙ ⇒ γ
- **Sentence:** string u ∈ T* where S *⇒ u
- **Sentential form:** any string α where S *⇒ α
- **Left-most derivation:** always replace leftmost non-terminal
- **Ambiguous grammar:** multiple left-most derivations for same string

---

### 📖 Section 5.3: Exercises (Pages 53-54)

**Practice Problems from Textbook:**
1. Regular expressions and NFAs for binary strings
2. C++ float recognition with regex and NFA
3. Multiple derivations for if-then-else
4. Context-free grammar for floats

---

### 📖 Section 5.4: Derivation Trees (Pages 54-57)

**Key Concepts:**

**Instanced Derivation Trees:**
- Ordered labeled trees with derivation step numbers
- Interior nodes: non-terminals with step numbers
- Leaves: terminals
- Reading leaves left-to-right gives the sentence

**Example Grammar:**
```
start ::= [ digit_list ]
digit_list ::= digit | digit_list , digit
digit ::= 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9
```

**Important:**
- Multiple derivations can produce same sentence
- **Uninstanced trees** (no step numbers) = exactly one left-most derivation
- Grammar structure enforces operator precedence

**Precedence Example:**
```
S ::= S + E | S - E | E    (lowest precedence: +, -)
E ::= E * T | T             (higher precedence: *)
T ::= 0 | 1 | a | b | c    (highest: atoms)
```

---

### 📖 Section 5.5: Top Down Parsing (Pages 57-59)

#### 5.5.1: Left-most Top Down Parsing (Pages 57-58)

**Algorithm:**
- Constructs tree from root to leaves
- At each stage: extend left-most non-terminal leaf
- May require backtracking if parse fails
- Use FIRST sets to guide choice

**Example:** Parse "a + a + c" with:
```
E ::= P | c | P+E
P ::= a | a*P
```

#### 5.5.2: FIRST Sets (Pages 58-59)

**Definition:**
```
FIRST(γ) = {t | t is terminal and γ *⇒ tα for some α}
```
If γ ⇒* ε then ε ∈ FIRST(γ)

**Algorithm for Production A ::= α₁ | α₂ | ... | αₙ:**
1. For each alternate αⱼ:
2. For nullable leftmost non-terminals X: add FIRST(X)\{ε} to FIRST(A)
3. If next symbol is terminal a: add a to FIRST(A)
4. If next symbol is non-terminal X: add FIRST(X) to FIRST(A)
5. If no next symbol: add ε to FIRST(A)

#### 5.5.3: Calculating FIRST Sets by Hand (Page 59)

**Rules:**
- `FIRST(aγ) = {a}` for terminal a
- `FIRST(ε) = {ε}`
- `FIRST(Aγ) = (FIRST(A)\{ε}) ∪ FIRST(γ)` if A *⇒ ε
- `FIRST(Aγ) = FIRST(A)` if A ↛* ε
- `FIRST(A) = FIRST(α) ∪ FIRST(β) ∪ FIRST(γ)` for A ::= α | β | γ

**Example:**
```
S ::= aBA | BB | Bc    A ::= Ad | d    B ::= ε

FIRST(B) = {ε}
FIRST(A) = {d}
FIRST(S) = {a, ε, c}
```

**LL Parser:** Left-to-right, Left-most derivation, 1 symbol lookahead

---

### 📖 Section 5.6: Grammars Admitting Top Down LL(1) Parsers (Pages 60-63)

**Definitions:**
- **Compatible:** parser success ⇒ string in language
- **Admits:** compatible AND terminates successfully for all strings in language

#### 5.6.1: Left Recursion (Page 60)

**Problem:** `S ::= Sb | a` causes non-termination

**Definition:** Grammar is **left recursive** if ∃ non-terminal A: A +⇒ Aα

#### 5.6.2: Left Recursion Removal Algorithm (Page 61)

**For Immediate Left Recursion:**

Replace:
```
A ::= Aα₁ | Aα₂ | ... | Aαₘ | β₁ | β₂ | ... | βₙ
```

With:
```
A ::= β₁B | β₂B | ... | βₙB
B ::= α₁B | α₂B | ... | αₘB | ε
```

**General Algorithm:**
1. Order non-terminals A₁, A₂, ..., Aₙ
2. For i = 1 to n:
   - For j = 1 to i-1: replace Aᵢ ::= Aⱼγ productions
   - Eliminate immediate left recursion in Aᵢ

**Example:** Transform
```
S ::= aBA | SB | Bc
A ::= Sa | d
B ::= Ad
```
Result: Longer but equivalent non-left-recursive grammar

#### 5.6.3: Left Factored Grammars (Page 62)

**Definition:** Grammar is **left factored** if FIRST sets of alternates are disjoint

**Transformation:**

Replace: `A ::= γα | γβ`

With:
```
A ::= γB
B ::= α | β
```

#### 5.6.4: Follow Determinism (Pages 62-63)

**FOLLOW Set Definition:**
```
FOLLOW(A) = {t | t is terminal and S *⇒ βAtα for some β, α}
```
Add $ (end-of-file) if S *⇒ βA

**Calculating FOLLOW Sets:**

For each rule B ::= αAβ:
- Local follow: FW_{B::=αAβ}(A) = FIRST(β)\{ε}
- If β *⇒ ε, add FOLLOW(B)
- FOLLOW(A) = union of all local follow sets (+ $ if A = S)

**Example:**
```
S ::= aBA | SB | Bc    A ::= Aa | d    B ::= d

FOLLOW(S) = {$, d}
FOLLOW(A) = {$, d, a}
FOLLOW(B) = {d, $, c}
```

**Follow Determined:** If A *⇒ γ and A *⇒ γaδ then a ∉ FOLLOW(A)

#### 5.6.5: LL(1) Grammars (Page 63)

**Definition:** Grammar is LL(1) if for all non-terminals A and productions A ::= α | β:

1. FIRST(α) ∩ FIRST(β) = ∅
2. If A *⇒ ε then FIRST(A) ∩ FOLLOW(A) = ∅

---

### 📖 Section 5.7: Top Down LL Parsing and Recursive Descent (Pages 63-65)

**Key Concept:** View grammar as parsing schedule with sub-parsers

**Algorithm:**
- One parse function per non-terminal: `parseA()`
- Functions: `gnt()` (get next token), `error()` (terminate)
- Nested if statements test FIRST sets
- For terminals: match and advance or error
- For non-terminals: call corresponding parse function

**Example Grammar:**
```
S ::= T a | b c | a T S
T ::= c T | d T | ε
```

**Generated Parser Structure:**
```c
parseS() {
    if (x == c or x == d or x == a) {
        parseT();
        if (x == a) x = gnt(); else error();
    }
    else if (x == b) {
        if (x == b) x = gnt(); else error();
        if (x == c) x = gnt(); else error();
    }
    else if (x == a) {
        if (x == a) x = gnt(); else error();
        parseT();
        parseS();
    }
    else error();
}

parseT() {
    if (x == c) {
        if (x == c) x = gnt(); else error();
        parseT();
    }
    else if (x == d) {
        if (x == d) x = gnt(); else error();
        parseT();
    }
    // else ε (do nothing)
}
```

**General Method:**
1. Main: initialize x, call parseS(), check end-of-string
2. For each non-terminal A: create parseA() with if statements testing FIRST sets
3. For each alternate: process symbols left-to-right
4. Terminal: match or error; Non-terminal: call parse function

---

### 📖 Section 5.8: EBNF (Extended BNF) (Pages 65-67)

**Extensions:**
- `(...)` : sub-production (grouping)
- `[...]` : optional (zero or one occurrence)
- `{...}` : zero or more occurrences
- `<...>` : one or more occurrences

**Alternative Notations:**
- `(...)?` = `[...]`
- `(...)*` = `{...}` (Kleene closure)
- `(...)+` = `<...>` (positive closure)

**Delimited Lists:**
```
start ::= '[' digit {',' digit} ']'
```

**rdp Notation:**
```
start ::= '[' (digit)@',' ']'
```

**List Syntax:** `(alt) [low_count @ high_count token]`
- Default: low = 1, high = 0 (no limit)
- `{...}` ≡ `(...)0@0#`
- `<...>` ≡ `(...)1@0#`
- `[...]` ≡ `(...)0@1#`

**C-- Grammar Example (Pages 66-67):**
Complete grammar for ANSI C subset including:
- Function definitions with parameters
- Variable declarations with initializers
- Statements: while, do-while, if-else, for, return, blocks
- Expressions with all C operators and precedence
- Type names: char, float, int, unsigned, void

---

### 📖 Section 5.9: rdp (Recursive Descent Parser Generator) (Pages 68-72)

#### 5.9.1: Acceptable Languages (Pages 68-69)

**Requirements:**
- LL(1) (or close to LL(1)) grammars
- Handles most modern language grammars (Ada, Pascal)
- Cannot handle all CFGs
- Issues detailed diagnostics for non-LL(1) grammars
- rdp itself written in rdp!

**Advantages:**
- Fast (linear time) parsing
- Standardized error recovery
- Direct correspondence: grammar ↔ parser code
- Easy debugging with C debugger

#### 5.9.2: System Flow (Page 69)

**Steps to Create Language Processor:**
1. Create `myth.bnf` with EBNF grammar + semantic actions
2. Keep large semantic routines in `myth_aux.c`
3. Run `rdp myth.bnf` → produces `myth.c`
4. Compile `myth.c` and `myth_aux.c`
5. Link with rdp_supp modules
6. Run on test program `myth.str`

#### 5.9.3: The mini Language Example (Pages 69-71)

**Grammar:**
```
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

**Features:**
- Built-in tokens: ID, INTEGER, EOLN, REAL
- COMMENT_NEST: nestable comments
- STRING_ESC: C-style strings with escapes
- Directives: TITLE, SUFFIX

#### 5.9.4: Building a mini Parser (Page 72)

**Commands:**
```bash
rdp -omini mini
gcc -o mini mini.c
mini mini.str
```

**Test File (mini.str):**
```
int a=3+4, b=1;
print("a is ", a, "\n");
b=a*2;
print("b is ", b, ", -b is ", -b, "\n");
int z = a;
print(z, "\n");
```

---

### 📖 Section 5.10: Strategies for Dealing With Ambiguity (Pages 72-73)

**First Match Strategy:**
- Choose first alternate whose FIRST set contains current input
- Naturally implemented by nested if statements in RD parsers

**Longest Match Strategy:**
- Continue matching rather than reducing
- For left-factored grammars: ε-rule is last choice
- Correctly resolves if-then-else ambiguity

**rdp Flag:** `-F` forces parser generation even for non-LL(1) grammars

**Example:**
```
S ::= 'if' B 'then' S E | 'a'
E ::= 'else' S | ε
```
Longest match correctly associates else with nearest if

**WARNING:** These strategies only work for ambiguities. For true non-determinism, may incorrectly reject valid inputs.

---

## Important Algorithms Summary

| Algorithm | Input | Output | Purpose | Page |
|-----------|-------|--------|---------|------|
| FIRST Set Calculation | Grammar | FIRST sets | Determine valid lookahead | 58-59 |
| FOLLOW Set Calculation | Grammar | FOLLOW sets | Handle ε-productions | 62-63 |
| Left Recursion Removal | Grammar | Equivalent grammar | Enable top-down parsing | 61 |
| Left Factoring | Grammar | Equivalent grammar | Make grammar LL(1) | 62 |
| Recursive Descent | Grammar | Parser code | Implement parser | 63-65 |
| rdp Generation | EBNF | C code | Auto-generate parser | 68-72 |

---

## Key Algorithms in Detail

### **FIRST Set Calculation (Page 59)**

```
For production A ::= α where α = X₁X₂...Xₙ:

1. i = 1
2. while i ≤ n and Xᵢ ⇒* ε:
     add FIRST(Xᵢ)\{ε} to FIRST(A)
     i = i + 1
3. if i ≤ n:
     if Xᵢ is terminal a: add a to FIRST(A)
     else: add FIRST(Xᵢ) to FIRST(A)
   else:
     add ε to FIRST(A)
```

### **FOLLOW Set Calculation (Page 62-63)**

```
Initialize:
  FOLLOW(S) = {$}
  For all other non-terminals: FOLLOW(A) = ∅

Repeat until no changes:
  For each production B ::= αAβ:
    if β = ε:
      add FOLLOW(B) to FOLLOW(A)
    else:
      add FIRST(β)\{ε} to FOLLOW(A)
      if β ⇒* ε:
        add FOLLOW(B) to FOLLOW(A)
```

### **Left Recursion Removal (Page 61)**

```
For each non-terminal Aᵢ in order:
  For each j < i:
    Replace Aᵢ ::= Aⱼγ with Aᵢ ::= δ₁γ | δ₂γ | ... | δₖγ
      where Aⱼ ::= δ₁ | δ₂ | ... | δₖ

  Remove immediate left recursion from Aᵢ:
    If Aᵢ ::= Aᵢα₁ | ... | Aᵢαₘ | β₁ | ... | βₙ
    Replace with:
      Aᵢ ::= β₁B | β₂B | ... | βₙB
      B ::= α₁B | α₂B | ... | αₘB | ε
```

---

## Grammar Properties Checklist

**To determine if grammar is LL(1):**

- [ ] No left recursion: ∀A, A ↛+ Aα
- [ ] Left factored: ∀A ::= α | β, FIRST(α) ∩ FIRST(β) = ∅
- [ ] Follow determined: If A *⇒ ε, then FIRST(A) ∩ FOLLOW(A) = ∅

---

## Common Patterns

**Identifiers:**
```
id ::= letter {letter | digit}
```

**Expressions with Precedence:**
```
expr ::= term {('+' | '-') term}
term ::= factor {('*' | '/') factor}
factor ::= NUMBER | ID | '(' expr ')'
```

**Statements:**
```
statement ::= assignment | if_stmt | while_stmt | block
assignment ::= ID '=' expr ';'
if_stmt ::= 'if' '(' expr ')' statement ['else' statement]
while_stmt ::= 'while' '(' expr ')' statement
block ::= '{' {statement} '}'
```

**Delimited Lists:**
```
arg_list ::= '(' (expr)@',' ')'
array ::= '[' (element)@',' ']'
```

---

## rdp Tool Reference

### **Command-Line Options:**
```bash
rdp -o<output> <input>.bnf    # Generate parser
rdp -F <input>.bnf            # Force generation (non-LL(1))
rdp -h                         # Help
```

### **Grammar File Structure:**
```
TITLE "My Parser"
SUFFIX "str"

program ::= {statement ';'}.
statement ::= ID '=' expr.
expr ::= term {'+' term}.
term ::= ID | NUMBER.

comment ::= COMMENT_LINE("//")
```

### **Built-in Tokens:**
- `ID` - identifiers
- `INTEGER` - integers
- `REAL` - floating-point
- `EOLN` - end of line
- `STRING` - quoted strings

### **Special Constructs:**
- `COMMENT_LINE("prefix")` - line comments
- `COMMENT_NEST("open" "close")` - nestable comments
- `STRING_ESC("quote" "escape")` - strings with escapes

---

## Page Reference Quick Guide

| Topic | Pages |
|-------|-------|
| Introduction | 51 |
| Parsing efficiency | 51-52 |
| Context-free grammars | 52-53 |
| Exercises | 53-54 |
| Derivation trees | 54-57 |
| Top-down parsing | 57-58 |
| FIRST sets | 58-59 |
| FOLLOW sets | 62-63 |
| Left recursion | 60-61 |
| Left factoring | 62 |
| LL(1) grammars | 63 |
| Recursive descent | 63-65 |
| EBNF | 65-67 |
| C-- grammar | 66-67 |
| rdp tool | 68-72 |
| mini language | 69-71 |
| Ambiguity strategies | 72-73 |

---

## Important Notes

1. **Left recursion kills top-down parsers** - must remove first
2. **FIRST sets guide alternate selection** - no overlap needed
3. **FOLLOW sets handle ε-productions** - determine when to stop
4. **LL(1) is restrictive** - many grammars need transformation
5. **EBNF simplifies grammars** - use {}, [], <> instead of recursion
6. **rdp generates fast code** - linear time for LL(1) grammars
7. **Ambiguity needs strategies** - longest match usually correct

---

This map covers **ALL** of Chapter 5. Use it to:
- Navigate the textbook quickly
- Find algorithms and formulas
- Reference page numbers
- Understand the complete picture
- Plan your learning path

**Next:** Chapter 6 (Bottom-Up Parsing) for more powerful techniques!
