# Phase 2, Week 6: Bottom-Up Parsing

**Goal:** Master LR parsing techniques and build parsers using YACC

**Textbook Reference:** Chapter 6 (CS3470_6.pdf), Pages 89-107
**Textbook Map:** [textbook_chapter6_map.md](textbook_chapter6_map.md) - Complete reference guide

**Navigation:** [← Week 5](phase2_week5.md) | [Back to Index](learning_journal.md) | [Next: Week 7 →](phase3_week7.md)

---

## Bottom-Up vs Top-Down Parsing

**Top-Down (Week 5):**
- Builds parse tree from root to leaves
- Starts with start symbol, derives input
- Problems: left recursion, limited grammar class (LL(1))

**Bottom-Up (This Week):**
- Builds parse tree from leaves to root
- Starts with input, reduces to start symbol
- Advantages: handles left recursion, larger grammar class (LR)

**Visual Comparison:**
```
Top-Down:    S ⇒ E ⇒ E+T ⇒ id+T ⇒ id+id  (derivation)
Bottom-Up:   id+id ⇒ id+T ⇒ E+T ⇒ E     (reduction)
```

**Key Insight:** Bottom-up is a **right-most derivation in reverse**!

---

## LR Parsing Overview (Introduction, p. 89)

**LR Family:**
- **LR(0):** Simplest, most restrictive
- **SLR(1):** Simple LR with lookahead
- **LALR:** Look-Ahead LR (used by YACC!)
- **LR(1):** Most powerful, largest tables

**Grammar Hierarchy:**
```
LR(0) ⊂ SLR(1) ⊂ LALR ⊂ LR(1)
```

**Why LR Better Than LL:**
- Handles left recursion naturally
- More grammars are LR than LL
- Can delay decisions longer
- Most widely used (YACC, Bison, CUP)

---

## LR(0) Items (Section 6.3.1, p. 93-94)

**LR(0) Item:** Production with dot showing position

**Example:** For production E ::= E + T, items are:
```
E ::= · E + T    (at start)
E ::= E · + T    (after E)
E ::= E + · T    (after +)
E ::= E + T ·    (complete - REDUCE!)
```

**Dot Meaning:**
- **Before** dot: already parsed (on stack)
- **After** dot: expecting to see

**Item E ::= E + T ·** means:
- We've seen E, +, and T
- Ready to reduce: replace E+T with E

---

## Closure Operation (Section 6.3.1, p. 94)

**Purpose:** Find all items reachable via ε-transitions

**Definition:**
```
closure(I) includes:
1. All items in I
2. For each item A ::= α·Bβ in closure(I):
   - For each production B ::= γ:
     - Add B ::= ·γ to closure(I)
```

**Intuition:** If we're looking for B, we're also looking for anything B can start with.

---

## Exercise 6.1: Compute Closure

### Grammar:
```
S' ::= S        (augmented start)
S ::= E ;
E ::= E + T | T
T ::= id
```

**Question:** Compute closure({S' ::= ·S})

**Step 1:** Start with given item:
```
{S' ::= ·S}
```

**Step 2:** Dot before S, so add all S productions:
```
{S' ::= ·S, S ::= ·E ;}
```

**Step 3:** Dot before E, so add all E productions:
```
{S' ::= ·S, S ::= ·E ;, E ::= ·E + T, E ::= ·T}
```

**Step 4:** Dot before T, so add all T productions:
```
{S' ::= ·S, S ::= ·E ;, E ::= ·E + T, E ::= ·T, T ::= ·id}
```

**Step 5:** No more non-terminals after dot. Done!

**Your Turn:** Compute closure({E ::= E + ·T})
```
Step 1: Start with {E ::= E + ·T}

Step 2: Dot before _____. Add productions for _____:

Final closure: {_________________________________}
```

---

## Move Operation (Section 6.3.1, p. 94)

**Purpose:** Advance dot over a symbol

**Definition:**
```
move(I, X) = closure({A ::= αX·β | A ::= α·Xβ in I})
```

**Process:**
1. Find all items with dot before X
2. Move dot past X
3. Take closure of result

---

## Exercise 6.2: Compute Move

### Given:
```
I = {E ::= E · + T, E ::= E + · T}
```

**Question 1:** Compute move(I, +)
```
Items with dot before '+': E ::= E · + T

After moving dot: E ::= E + · T

Closure: {E ::= E + · T, T ::= · id}  (add T productions)
```

**Your Turn:** Given I = {S ::= · E ;, E ::= · T, T ::= · id}, compute move(I, id)
```
Items with dot before 'id': _____________________

After moving dot: _____________________

Closure: _____________________
```

---

## LR(0) DFA Construction (Section 6.3.2, p. 94-95)

**Algorithm:**
1. State 0 = closure({S' ::= ·S})
2. For each state I and each symbol X:
   - J = move(I, X)
   - If J non-empty and new: add as new state
   - Add transition I →(X)→ J
3. Repeat until no new states

**Accepting State:** Contains S' ::= S·
**Reducing States:** Contain item A ::= α·

---

## Exercise 6.3: Build LR(0) DFA

### Grammar:
```
S' ::= S
S ::= a S b | c
```

**State 0:** closure({S' ::= ·S})
```
{S' ::= ·S, S ::= ·a S b, S ::= ·c}
```

**From State 0, move on 'a':**
```
move(State 0, a) = closure({S ::= a · S b})
                 = {S ::= a · S b, S ::= ·a S b, S ::= ·c}
This is State 1.
```

**From State 0, move on 'c':**
```
move(State 0, c) = closure({S ::= c ·})
                 = {S ::= c ·}
This is State 2 (reducing state!)
```

**Your Turn:** From State 0, move on S:
```
move(State 0, S) = _____________________

This is State _____.
```

**Complete the DFA by continuing this process!**

---

## LR(0) Parse Tables (Section 6.3.4, p. 95-96)

**Table Structure:**
- **Rows:** DFA states
- **Columns:** Terminals and non-terminals
- **Entries:**
  - **sn:** Shift and go to state n (for terminals)
  - **gn:** Goto state n (for non-terminals)
  - **rk:** Reduce using production k
  - **acc:** Accept

**Example:**
```
State | a  | b  | $  | S
------|----|----|----|-----
  0   | s1 |    |    | g3
  1   |    |    | r1 |
  2   | s1 |    |    | g4
  3   |    |    |acc |
  4   |    | s5 |    |
  5   |    |    | r2 |
```

---

## Stack-Based LR Parsing (Section 6.4, p. 96-97)

**Stack:** Alternates between states and symbols: `$ 0 sym₁ state₁ sym₂ state₂ ...`

**Algorithm:**
1. Start: stack = `[$ 0]`, input = `tokens $`
2. Look at top state s and current input a
3. Read ACTION[s, a]:
   - **sn:** Push a and n, advance input
   - **rk:** Pop 2×|RHS| items, push LHS and GOTO[top_state, LHS]
   - **acc:** Success!
   - **blank:** Error

---

## Exercise 6.4: Trace LR(0) Parse

### Grammar (productions numbered):
```
0: S' ::= S
1: S ::= a
2: S ::= b
```

### Parse Table:
```
State | a  | b  | $  | S
------|----|----|----|-----
  0   | s2 | s3 |    | g1
  1   |    |    |acc |
  2   |    |    | r1 |
  3   |    |    | r2 |
```

**Input:** `a $`

**Trace:**
```
Stack          Input    Action
$ 0            a $      ACTION[0,a] = s2 → shift
$ 0 a 2        $        ACTION[2,$] = r1 → reduce S::=a
                        Pop 2 items (a, 2)
                        State on top: 0
                        Push S and GOTO[0,S]=1
$ 0 S 1        $        ACTION[1,$] = acc → ACCEPT!
```

**Your Turn:** Trace parse of `b $`
```
Stack          Input    Action
$ 0            b $      _____________________
_____________  _____    _____________________
_____________  _____    _____________________
```

---

## SLR(1) Parsing (Section 6.5, p. 97-101)

**Problem with LR(0):** Sometimes can't decide between shift and reduce

**Solution:** Use **lookahead**!
- Only reduce A ::= α when next input is in FOLLOW(A)

**SLR(1) = Simple LR with 1-symbol lookahead**

### SLR(1) Parse Table Construction (p. 99-100)

**Algorithm:**
1. Build LR(0) DFA (same as before)
2. For each state I:
   - If A ::= α·Xβ in I and move(I,X) = J:
     - ACTION[I,X] = shift J (if X is terminal)
     - GOTO[I,X] = J (if X is non-terminal)
   - If A ::= α· in I:
     - For each a in FOLLOW(A):
       - ACTION[I,a] = reduce A ::= α
   - If S' ::= S· in I:
     - ACTION[I,$] = accept

**Key Difference:** Reductions only on FOLLOW set!

---

## Exercise 6.5: Build SLR(1) Table

### Grammar:
```
0: S' ::= S
1: S ::= L = R
2: S ::= R
3: L ::= * R
4: L ::= id
5: R ::= L
```

**FOLLOW Sets (calculated from grammar):**
```
FOLLOW(S) = {$}
FOLLOW(L) = {=, $}
FOLLOW(R) = {$}
```

**State 2 contains:**
```
{S ::= L · = R, R ::= L ·}
```

**Build ACTION[2, x]:**
```
For = : S ::= L · = R has dot before =
        → ACTION[2, =] = shift (go to some state)

For $ : R ::= L · is complete, and $ ∈ FOLLOW(R)
        → ACTION[2, $] = reduce 5 (R ::= L)

But also: S ::= L · = R and = ∈ FOLLOW(S)?
        No, because = is not in FOLLOW(S)
        → No conflict with reduce!
```

**This grammar is SLR(1)!**

---

## YACC: Yet Another Compiler-Compiler (Section 6.7, p. 102-105)

**YACC:** Parser generator for LALR grammars (widely used!)

**File Structure:**
```c
%{
// C declarations
%}

// YACC declarations
%token TOKEN1 TOKEN2
%left '+' '-'

%%

// Grammar rules
rule: alternate1 { /* action */ }
    | alternate2 { /* action */ }
    ;

%%

// C code
int main() { return yyparse(); }
void yyerror(char *s) { printf("%s\n", s); }
```

### Semantic Actions

**Use $1, $2, ... for values:**
```c
expr: expr '+' term { $$ = $1 + $3; }
```
- **$$** = result (LHS)
- **$1** = value of first symbol (expr)
- **$2** = value of second symbol (+)
- **$3** = value of third symbol (term)

---

## Exercise 6.6: Write YACC Grammar

**Task:** Write YACC grammar for a calculator

**Requirements:**
- Operators: +, -, *, /
- Precedence: * and / before + and -
- Parentheses for grouping
- Numbers as tokens

**Your Grammar:**
```c
%{
#include <stdio.h>
%}

%token NUMBER
%left '+' '-'
%left '*' '/'

%%

expr: expr '+' expr { $$ = _______________; }
    | expr '-' expr { $$ = _______________; }
    | expr '*' expr { $$ = _______________; }
    | expr '/' expr { $$ = _______________; }
    | '(' expr ')' { $$ = _______________; }
    | NUMBER { $$ = _______________; }
    ;

%%

int main() {
    return yyparse();
}

void yyerror(char *s) {
    fprintf(stderr, "%s\n", s);
}
```

---

## Precedence and Associativity (p. 103-104)

**Declarations:**
```c
%left '+' '-'      // left-associative, lower precedence
%left '*' '/'      // left-associative, higher precedence
%right '='         // right-associative
%nonassoc '<' '>'  // non-associative (error if chained)
```

**How It Works:**
- Later declarations = higher precedence
- Resolves shift/reduce conflicts automatically
- Left-assoc: reduce on conflict
- Right-assoc: shift on conflict

**Example:** `1 + 2 + 3`
- At `1 + 2`, seeing `+`:
  - Shift: parse as `1 + (2 + 3)`
  - Reduce: parse as `(1 + 2) + 3` ← correct for left-assoc
- Declaration `%left '+'` causes reduce

---

## Exercise 6.7: Precedence and Associativity

**Question 1:** Given `%left '+' '-'` and `%left '*' '/'`, how does `2 + 3 * 4` parse?
```
Parse tree:





Explanation: ____________________________
```

**Question 2:** With `%right '='`, how does `a = b = c` parse?
```
Parse tree:




Explanation: ____________________________
```

---

## Shift/Reduce Conflicts (Section 6.8, p. 105)

**Conflict:** Parser can both shift and reduce at same point

**Example:** Classic if-then-else ambiguity
```
stmt: IF '(' expr ')' stmt
    | IF '(' expr ')' stmt ELSE stmt
    | OTHER
```

**Input:** `if (a) if (b) s1 else s2`

**At `else`, after parsing `if (a) if (b) s1`:**
- **Reduce:** Close inner if (wrong!)
- **Shift:** Read else and continue (correct!)

**Resolution:** Prefer shift (longest match)
- Built into YACC
- Can override with precedence declarations

---

## Why Have a Scanner? (Section 6.9, p. 106-107)

**Three Reasons:**

**1. Efficiency:**
- Character-level I/O is slow
- Fewer tokens = smaller parse tables
- Keyword lookup optimized in scanner

**2. Error Reporting:**
- Token-level: "expected THEN, got ELSE" (clear!)
- Character-level: hard to generate meaningful messages

**3. Removing Formatting:**
- Scanner handles whitespace and comments
- Parser sees clean token stream
- Simplifies grammar enormously

**Historical:** FORTRAN had fixed format (columns mattered!). Modern languages use free format. Scanner normalizes both.

---

## Checkpoint Questions

### Question 1: Shift vs Reduce

**What's the difference between shifting and reducing?**
```
Your answer:







```

### Question 2: Why Lookahead?

**Why do SLR(1) parsers use FOLLOW sets?**
```
Your answer:







```

### Question 3: LR vs LL

**What's the main advantage of LR parsing over LL parsing?**
```
Your answer:







```

---

## Putting It All Together

**The Bottom-Up Parsing Process:**

```
1. Write CFG (left recursion OK!)
   ↓
2. Build LR(0) DFA from grammar
   ↓
3. Construct parse table (SLR, LALR, or LR(1))
   ↓
4. Check for conflicts
   ↓
5. Write YACC grammar with actions
   ↓
6. Generate parser with yacc
   ↓
7. Link with lexer and test
```

---

## Reflection Questions

### What Clicked for You?

**What aspect of bottom-up parsing made sense?**
```







```

### Comparing Approaches

**How do you decide between top-down (rdp) and bottom-up (YACC)?**
```







```

### Practical Use

**Why is YACC so widely used in real compilers?**
```







```

---

## ✅ WEEK 6 CHECKLIST - Complete Before Week 7:

**Understanding:**
- [ ] Explain bottom-up parsing strategy
- [ ] Define LR(0) items and their meaning
- [ ] Understand closure and move operations
- [ ] Know when to shift vs reduce
- [ ] Explain FOLLOW sets in SLR(1)

**LR(0) DFA:**
- [ ] Compute closure by hand
- [ ] Compute move by hand
- [ ] Build small LR(0) DFA
- [ ] Identify shift and reduce states

**Parse Tables:**
- [ ] Construct LR(0) parse table
- [ ] Construct SLR(1) parse table
- [ ] Trace stack-based parsing
- [ ] Recognize shift/reduce conflicts

**Exercises:**
- [ ] Complete Exercise 6.1 (closure)
- [ ] Complete Exercise 6.2 (move)
- [ ] Complete Exercise 6.3 (DFA construction)
- [ ] Complete Exercise 6.4 (parse trace)
- [ ] Complete Exercise 6.5 (SLR(1) table)
- [ ] Complete Exercise 6.6 (YACC grammar)
- [ ] Complete Exercise 6.7 (precedence)

**YACC:**
- [ ] Understand YACC file structure
- [ ] Write simple YACC grammar
- [ ] Use semantic actions with $$, $1, $2
- [ ] Declare precedence and associativity
- [ ] Build and test YACC parser

**Hands-On:**
- [ ] Work through example 08_lr0_dfa in src/examples/parser/
- [ ] Build and test 09_yacc_calculator
- [ ] Extend calculator with new operators
- [ ] Start 10_yacc_mini3adr project

**Textbook:**
- [ ] Read Chapter 6, Sections 6.1-6.7 (pages 89-105)
- [ ] Study YACC examples (pages 102-105)
- [ ] Reference textbook_chapter6_map.md as needed

**Checkpoint:**
- [ ] Answer all checkpoint questions
- [ ] Complete reflection section
- [ ] Can explain LR parsing to someone else

**When all checked, you're ready for Week 7 (GLL Parsing - Optional Advanced Topic)!**

---

## Next Steps

Week 7 covers **GLL (Generalized LL) Parsing**, an advanced (2009) technique that:
- Handles **ALL** context-free grammars
- Works with left recursion directly
- Manages ambiguity with parse forests
- O(n³) worst case, O(n) for LL(1) grammars

**Note:** Week 7 is optional/advanced. You already have practical tools (rdp and YACC) for real compiler work!

---

## Additional Resources

- **Textbook Map:** [textbook_chapter6_map.md](textbook_chapter6_map.md) - Complete reference
- **Chapter 6 PDF:** CS3470_6.pdf pages 89-107
- **Practice Code:** src/examples/parser/08_lr0_dfa/ and 09_yacc_calculator/
- **YACC Manual:** `man yacc` or online Bison documentation

**Build Your Parser:** Use YACC to build the parser for your mini3adr compiler!

---

**Navigation:** [← Week 5](phase2_week5.md) | [Back to Index](learning_journal.md) | [Next: Week 7 →](phase3_week7.md)
