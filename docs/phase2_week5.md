# Phase 2, Week 5: Top-Down Parsing

**Goal:** Understand context-free grammars and build top-down parsers using LL(1) techniques

**Textbook Reference:** Chapter 5 (CS3470_5.pdf), Pages 51-73
**Textbook Map:** [textbook_chapter5_map.md](textbook_chapter5_map.md) - Complete reference guide

**Navigation:** [← Week 4](phase1_week4.md) | [Back to Index](learning_journal.md) | [Next: Week 6 →](phase2_week6.md)

---

## What is Syntax Analysis (Parsing)?

**The lexer's job:** Convert character stream → token stream
**The parser's job:** Convert token stream → parse tree

**Example:**
```
Source: if (x > 10) x = x + 1;

After lexer: IF LPAREN ID GT NUM RPAREN ID ASSIGN ID PLUS NUM SEMICOLON

After parser:    if_stmt
                /    |    \
             IF   condition  statement
                     |          |
                  x > 10     x = x + 1
```

The parse tree shows the **structure** of the program, which we need for:
- Checking semantic correctness (type checking, scope)
- Generating code
- Understanding program meaning

---

## Context-Free Grammars (CFG)

### Definition (Section 5.2, p. 52-53)

A grammar G = (N, T, S, P) where:
- **N:** Non-terminals (syntactic categories like `expr`, `stmt`)
- **T:** Terminals (tokens from lexer like `IF`, `ID`, `NUM`)
- **S:** Start symbol (S ∈ N)
- **P:** Production rules (X ::= β)

**Example Grammar:**
```
stmt ::= 'if' '(' exp ')' stmt
       | 'if' '(' exp ')' stmt 'else' stmt
       | 'stop'
       | 'skip'

exp ::= 'id' '=' 'digit'
      | 'id' '<' 'digit'
```

**Terminology:**
- **Derivation:** S ⇒ α₁ ⇒ α₂ ⇒ ... ⇒ αₙ (sequence of replacements)
- **Sentence:** String where S *⇒ u and u contains only terminals
- **Left-most derivation:** Always replace leftmost non-terminal first
- **Ambiguous grammar:** Two different left-most derivations for same string

---

## Exercise 5.1: Understanding Grammars

### Given Grammar:
```
E ::= E + T | T
T ::= T * F | F
F ::= ( E ) | id | num
```

**Question 1:** What language does this grammar generate?
```
Your answer: Arithmetic expressions with +, *, parentheses, identifiers, and numbers




```

**Question 2:** Give a left-most derivation for `id + id * id`:
```
E ⇒ E + T            (using E ::= E + T)
  ⇒ T + T            (using E ::= T)
  ⇒ F + T            (using T ::= F)
  ⇒ id + T           (using F ::= id)
  ⇒ id + T * F       (using _____________________)
  ⇒ id + F * F       (using _____________________)
  ⇒ id + id * F      (using _____________________)
  ⇒ id + id * id     (using _____________________)
```

**Question 3:** Draw the parse tree for `id + id * id`. Does it enforce operator precedence correctly?
```
Your tree:





Answer: Yes/No, because _______________________________
```

---

## Top-Down Parsing Strategy (Section 5.5, p. 57-59)

**Idea:** Build parse tree from root to leaves (top to bottom)

**Algorithm:**
1. Start with start symbol S
2. Look at current input token
3. Choose a production rule for leftmost non-terminal
4. Expand using that rule
5. Match terminals; recursively parse non-terminals
6. Success if all input consumed!

**Problem:** Which production to choose?

**Solution:** Use **FIRST sets** to guide the choice!

---

## FIRST Sets (Section 5.5.2, p. 58-59)

**Definition:**
```
FIRST(γ) = {t | t is terminal and γ *⇒ tα for some α}
```
If γ ⇒* ε (empty string), then ε ∈ FIRST(γ)

**Intuition:** FIRST(γ) is the set of terminals that can appear first when deriving from γ

### Calculating FIRST Sets by Hand (p. 59)

**Rules:**
1. `FIRST(aγ) = {a}` where a is a terminal
2. `FIRST(ε) = {ε}`
3. If A is non-terminal:
   - If A ↛* ε: `FIRST(Aγ) = FIRST(A)`
   - If A *⇒ ε: `FIRST(Aγ) = (FIRST(A) \ {ε}) ∪ FIRST(γ)`
4. For alternates: `FIRST(A) = FIRST(α₁) ∪ FIRST(α₂) ∪ ... ∪ FIRST(αₙ)`

---

## Exercise 5.2: Calculate FIRST Sets

### Grammar:
```
S ::= a B | B c
B ::= b B | ε
```

**Step 1:** Can B derive ε?
```
Yes/No: _____
```

**Step 2:** Calculate FIRST(B):
```
B ::= b B → FIRST(B) includes {b}
B ::= ε   → FIRST(B) includes {ε}
Therefore: FIRST(B) = {_____, _____}
```

**Step 3:** Calculate FIRST(S):
```
S ::= a B:
  First symbol is 'a' (terminal)
  → FIRST(a B) = {_____}

S ::= B c:
  First symbol is B (non-terminal)
  B *⇒ ε, so we need FIRST(B) \ {ε} ∪ FIRST(c)
  → FIRST(B c) = ({b, ε} \ {ε}) ∪ {c} = {_____, _____}

Therefore: FIRST(S) = {_____, _____, _____}
```

---

## FOLLOW Sets (Section 5.6.4, p. 62-63)

**Definition:**
```
FOLLOW(A) = {t | t is terminal and S *⇒ βAtα for some β, α}
```
Add $ (end-of-file) if S *⇒ βA

**Intuition:** FOLLOW(A) is the set of terminals that can appear immediately after A

**Why needed?** When A can derive ε, we need to know what comes next to decide if we should use the ε-production.

### Calculating FOLLOW Sets (p. 62-63)

**Algorithm:**
1. FOLLOW(S) = {$} (start symbol)
2. For each production B ::= αAβ:
   - Add FIRST(β) \ {ε} to FOLLOW(A)
   - If β *⇒ ε, add FOLLOW(B) to FOLLOW(A)
3. Repeat until no changes

---

## Exercise 5.3: Calculate FOLLOW Sets

### Grammar:
```
S ::= A B $
A ::= a A | ε
B ::= b B | c
```

**Step 1:** Initialize:
```
FOLLOW(S) = {_____}  (start symbol gets $)
FOLLOW(A) = {}
FOLLOW(B) = {}
```

**Step 2:** Process S ::= A B $:
```
A is followed by B:
  → Add FIRST(B) to FOLLOW(A)
  → FIRST(B) = {b, c}, so FOLLOW(A) includes {_____, _____}

B is followed by $:
  → Add FIRST($) to FOLLOW(B)
  → FOLLOW(B) includes {_____}
```

**Step 3:** Process A ::= a A:
```
A is followed by ε (nothing):
  → Add FOLLOW(A) to FOLLOW(A) (no change)
```

**Step 4:** Process A ::= ε:
```
(No non-terminals on RHS)
```

**Step 5:** Final answer:
```
FOLLOW(S) = {_____}
FOLLOW(A) = {_____, _____}
FOLLOW(B) = {_____}
```

---

## LL(1) Grammars (Section 5.6.5, p. 63)

**Definition:** Grammar is LL(1) if for all non-terminals A and productions A ::= α | β:

1. **FIRST sets disjoint:** FIRST(α) ∩ FIRST(β) = ∅
2. **No FIRST/FOLLOW conflict:** If α *⇒ ε then FIRST(β) ∩ FOLLOW(A) = ∅

**What does LL(1) mean?**
- **L:** Left-to-right scan of input
- **L:** Left-most derivation
- **1:** One symbol lookahead

**Why important?** LL(1) grammars can be parsed efficiently with simple recursive descent!

---

## Exercise 5.4: Check if LL(1)

### Grammar:
```
S ::= a S b | c
```

**Question 1:** Calculate FIRST sets:
```
FIRST(a S b) = {_____}
FIRST(c) = {_____}
```

**Question 2:** Are FIRST sets disjoint?
```
{a} ∩ {c} = _____
Therefore: Yes/No
```

**Question 3:** Can S derive ε?
```
No, so condition 2 doesn't apply.
```

**Question 4:** Is this grammar LL(1)?
```
Your answer: _________
```

---

## Left Recursion Problem (Section 5.6.1-5.6.2, p. 60-61)

**Problem:** Grammar like `E ::= E + T | T` causes infinite loop in top-down parser!

**Why?** parseE() calls itself immediately without consuming input.

**Definition:** Grammar is **left recursive** if ∃ non-terminal A where A +⇒ Aα

### Left Recursion Removal Algorithm (p. 61)

**For immediate left recursion:**

Replace:
```
A ::= Aα₁ | Aα₂ | ... | β₁ | β₂ | ...
```

With:
```
A  ::= β₁ A' | β₂ A' | ...
A' ::= α₁ A' | α₂ A' | ... | ε
```

---

## Exercise 5.5: Remove Left Recursion

### Original Grammar:
```
E ::= E + T | E - T | T
T ::= id | num
```

**Step 1:** Identify left-recursive productions:
```
E ::= E + T    (left recursive)
E ::= E - T    (left recursive)
E ::= T        (not left recursive)
```

**Step 2:** Separate into Aα form and β form:
```
α₁ = _____
α₂ = _____
β₁ = _____
```

**Step 3:** Apply transformation:
```
E  ::= _____________________
E' ::= _____________________
     | _____________________
     | ε

T  ::= id | num  (unchanged)
```

---

## Recursive Descent Parsing (Section 5.7, p. 63-65)

**Idea:** Write one function per non-terminal

**Structure:**
```c
void parseE() {
    // Test FIRST sets to choose production
    if (current_token in FIRST(α₁)) {
        // Use production E ::= α₁
        // For each symbol in α₁:
        //   - If terminal: match it
        //   - If non-terminal: call its parse function
    }
    else if (current_token in FIRST(α₂)) {
        // Use production E ::= α₂
    }
    else {
        error("Syntax error");
    }
}
```

---

## Exercise 5.6: Write Recursive Descent Parser

### Grammar (after left recursion removal):
```
E  ::= T E'
E' ::= + T E' | - T E' | ε
T  ::= id | num
```

**Write parseE():**
```c
void parseE() {
    // E ::= T E'
    parseT();
    parseEprime();
}
```

**Write parseEprime():**
```c
void parseEprime() {
    if (current_token == _____) {  // FIRST(+ T E')
        match(PLUS);
        parseT();
        parseEprime();
    }
    else if (current_token == _____) {  // FIRST(- T E')
        match(_____);
        parseT();
        parseEprime();
    }
    // else: ε production (do nothing)
}
```

**Write parseT():**
```c
void parseT() {
    if (current_token == _____) {
        match(ID);
    }
    else if (current_token == _____) {
        match(NUM);
    }
    else {
        error("Expected identifier or number");
    }
}
```

---

## The rdp Tool (Section 5.9, p. 68-72)

**rdp:** Recursive Descent Parser generator (like Lex for parsers!)

**Input:** EBNF grammar with semantic actions
**Output:** C source code for parser

### EBNF Extensions (Section 5.8, p. 65-67)

- `[...]` : optional (zero or one)
- `{...}` : zero or more (Kleene star)
- `<...>` : one or more (positive closure)
- `(...)` : grouping
- `(x)@sep` : list of x separated by sep

**Example:**
```
statement ::= 'print' '(' (expr)@',' ')' ';'
```
Matches: `print(a, b, c);`

### Using rdp (Section 5.9.4, p. 72)

**Create grammar file (mini.bnf):**
```
program ::= {statement ';'}.
statement ::= ID '=' expr.
expr ::= term {'+' term}.
term ::= ID | NUMBER.
```

**Generate parser:**
```bash
rdp -omini mini.bnf
gcc -o mini mini.c
./mini test.txt
```

---

## Exercise 5.7: Design Your Grammar

**Task:** Write an EBNF grammar for mini3adr assignment statements

**Requirements:**
- Variables: `int x, y, z;`
- Assignment: `x = expression;`
- Expressions: `a + b`, `a - b`, `a * b`, precedence matters!
- Parentheses: `(a + b) * c`

**Your Grammar:**
```
program ::= _______________________________________________

var_decl ::= _______________________________________________

statement ::= _______________________________________________

expr ::= _______________________________________________

term ::= _______________________________________________

factor ::= _______________________________________________
```

---

## Checkpoint Questions

### Question 1: Why FIRST Sets?

**When do we use FIRST sets in parsing?**
```
Your answer:






```

### Question 2: Why FOLLOW Sets?

**When do we use FOLLOW sets? (Hint: think about ε-productions)**
```
Your answer:






```

### Question 3: Why Remove Left Recursion?

**What happens if we try to parse E ::= E + T using top-down parsing?**
```
Your answer:






```

---

## Putting It All Together

**The Top-Down Parsing Process:**

```
1. Write CFG for your language
   ↓
2. Check for left recursion → remove if found
   ↓
3. Check for left factoring → apply if needed
   ↓
4. Calculate FIRST and FOLLOW sets
   ↓
5. Verify LL(1) property
   ↓
6. Write recursive descent parser (or use rdp)
   ↓
7. Test with example programs
```

---

## Reflection Questions

### What Clicked for You?

**What concept from this week made the most sense?**
```






```

### What's Still Unclear?

**What topics do you want to explore more?**
```






```

### Connection to Previous Weeks

**How does parsing connect to lexical analysis?**
```






```

---

## ✅ WEEK 5 CHECKLIST - Complete Before Week 6:

**Understanding:**
- [ ] Define context-free grammar components (N, T, S, P)
- [ ] Explain left-most derivation
- [ ] Distinguish parse tree from derivation
- [ ] Understand why left recursion is a problem

**FIRST/FOLLOW Sets:**
- [ ] Calculate FIRST sets for simple grammars by hand
- [ ] Calculate FOLLOW sets for simple grammars by hand
- [ ] Explain when FIRST vs FOLLOW sets are used
- [ ] Check if grammar is LL(1)

**Exercises:**
- [ ] Complete Exercise 5.1 (grammar derivations)
- [ ] Complete Exercise 5.2 (FIRST sets)
- [ ] Complete Exercise 5.3 (FOLLOW sets)
- [ ] Complete Exercise 5.4 (LL(1) check)
- [ ] Complete Exercise 5.5 (left recursion removal)
- [ ] Complete Exercise 5.6 (recursive descent code)
- [ ] Complete Exercise 5.7 (design grammar)

**Hands-On:**
- [ ] Work through example 05_first_follow in src/examples/parser/
- [ ] Build and test 06_recursive_descent example
- [ ] Use rdp tool with 07_rdp_tool example
- [ ] Trace a parse by hand for simple input

**Textbook:**
- [ ] Read Chapter 5, Sections 5.1-5.7 (pages 51-65)
- [ ] Study mini language example (pages 69-71)
- [ ] Reference textbook_chapter5_map.md as needed

**Checkpoint:**
- [ ] Answer all checkpoint questions in writing
- [ ] Complete reflection section
- [ ] Feel confident explaining LL(1) parsing to someone else

**When all checked, you're ready for Week 6 (Bottom-Up Parsing)!**

---

## Next Steps

After mastering top-down parsing, you'll learn **bottom-up parsing** in Week 6:
- More powerful than LL(1)
- Handles left recursion naturally
- LR parsing and YACC tool
- Build more complex parsers

**Key Insight:** Top-down builds tree from root to leaves; bottom-up builds from leaves to root!

---

## Additional Resources

- **Textbook Map:** [textbook_chapter5_map.md](textbook_chapter5_map.md) - Complete reference
- **Chapter 5 PDF:** CS3470_5.pdf pages 51-73
- **Practice Code:** src/examples/parser/05_first_follow/
- **Language Spec:** [mini3adr_spec.md](mini3adr_spec.md) - Your language grammar

**Got Questions?** Review the textbook sections, check the map file, or work through the code examples!

---

**Navigation:** [← Week 4](phase1_week4.md) | [Back to Index](learning_journal.md) | [Next: Week 6 →](phase2_week6.md)
