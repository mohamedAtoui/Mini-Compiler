# Phase 1, Week 3: Understanding Tokens

**Goal:** Master the theory behind lexical analysis before building the lexer

**Textbook Reference:** Chapter 4, Sections 4.1-4.4 (Pages 31-36)

**Navigation:** [← Week 2](phase0_week2.md) | [Back to Index](learning_journal.md) | [Next: Week 4 →](phase1_week4.md)

---

## What is Lexical Analysis?

From your textbook (p. 31):
> "Grouping the input characters into terminals is usually done by a **lexical analyser**. At the lexical analysis stage, the terminals are usually called **tokens**."

**The lexer's job:**
1. Read character stream from source file
2. Group characters into meaningful units (tokens)
3. Remove whitespace and comments
4. Store identifiers in symbol table
5. Return tokens to the parser

---

## Section 4.1: Tokens, Lexemes, and Patterns

**Read:** Textbook pages 31-32, Section 4.1

### Key Definitions

**Token:** A category or type (e.g., `IF`, `ID`, `NUM`)
**Lexeme:** The actual string that matches (e.g., "if", "count", "123")
**Pattern:** The rule describing which strings belong to a token

**Example from textbook:**
- Token `IFSYM` has pattern/lexeme: `{ if }`
- Token `NUM` has pattern: `{..., -2, -1, 0, 1, 2, 3, ...}`
- Token `ID` has pattern: all identifiers (letters + digits, starting with letter)

---

### Exercise 3.1: Identify Tokens

For this code, list all tokens with their lexemes:
```
int count;
count = 10 + 5;
```

**Your answer:**
```
Token Type   | Lexeme
-------------|--------
???          | ???
???          | ???
...
```




**After answering:** Check against the token list on p. 31-32

---

### Key Question 1: What information does a token need?

**From textbook (p. 32):**
> "The compiler must keep track of the actual string that was input... several pieces of information may be stored, and these are called the **attributes** of the token."

**Token attributes include:**
- The lexeme itself (if not deducible from token alone)
- Line number (for error reporting)
- Value (for numbers/constants)

**Your answer:** What attributes should mini3adr tokens have?




---

## Section 4.2: Regular Expressions

**Read:** Textbook pages 32-33, Section 4.2

### Regular Expression Basics (Review)

From textbook (p. 32-33), regular expressions are built from:

1. `ε` - empty string
2. `a` - single character (where a ∈ alphabet)
3. `rs` - concatenation of r and s
4. `r*` - zero or more occurrences of r (Kleene closure)
5. `r|s` - alternation (union) of r and s

**Precedence:** `*` (highest) > concatenation > `|` (lowest)

**Examples from textbook (p. 33):**
- `a|b` = `{a, b}`
- `(ab)*` = `{ε, ab, abab, ababab, ...}`
- `ab*` = `{a, ab, abb, abbb, ...}`
- `(ba|c)*d` = strings ending with d, having ba's and c's in front

---

### Exercise 3.2: Regular Expression Practice

**Write regular expressions for these patterns:**

1. **Integer literals** (one or more digits):
   ```
   Your regex:


   ```

2. **Identifiers** (letter followed by zero or more letters/digits):
   ```
   Your regex:


   ```

3. **Floating point numbers** (digits, optional decimal point, more digits):
   ```
   Your regex (example: 3.14, 0.5, 42):


   ```

**Check:** Compare with textbook examples on p. 33-34

---

## Section 4.3: Tokens and Regular Expressions

**Read:** Textbook pages 33-34, Section 4.3

### Regular Definitions

From textbook (p. 34), we use **named** regular expressions:

```
digit → 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9
letter → A | B | ... | Z | a | b | ... | z
id → letter(letter | digit)*
```

**Note from textbook:** Each definition can reference previously defined names.

### Shorthand Notation (from p. 33)

Your textbook mentions useful extensions:
- `r+` - one or more (positive closure)
- `r?` - zero or one
- `[abc]` - character class (any of a, b, c)
- `[a-d]` - range (a, b, c, or d)
- `[¬a-c]` - negation (anything except a, b, c)

---

### Exercise 3.3: Design mini3adr Token Patterns

**Define regular expressions for ALL tokens in mini3adr:**

**Keywords:**
```
if → ???
while → ???
int → ???
(add more keywords your language needs)
```

**Operators:**
```
plus → ???
assign → ???
rel → ???  (from textbook example p. 42-43)
```

**Identifiers and literals:**
```
digit → ???
letter → ???
id → ???
num → ???
```

**Special symbols:**
```
semicolon → ???
lparen → ???
rparen → ???
```

**TODO:** Fill in the patterns above, then add to `docs/mini3adr_spec.md`

---

## Section 4.4: Finite State Automata

**Read:** Textbook pages 34-36, Section 4.4

### What are NFAs and DFAs?

**From textbook (p. 34):**
> "A **finite state automaton (NFA)** (also called a **transition diagram**) is a directed graph. The nodes of the graph are called **states** and the nodes are connected by arrows (transitions) that are labelled with letters from an alphabet."

**Key concepts:**
- **Start state** - where the machine begins
- **Accepting states** - successful end states (double circles)
- **Transitions** - arrows labeled with input symbols

**NFA vs DFA:**
- **NFA** - Can have multiple transitions for same symbol, can have ε-transitions
- **DFA** - Exactly one transition per symbol per state, no ε-transitions

---

### Example from Textbook (p. 34)

The NFA for `c*(a|b)((a|c)b)*`:

```
    ┌─c─┐
  ┌─┴───┴─┐
 →│   1   │
  └───┬───┘
      │ a,b
      ↓
  ┌───┴───┐     b      ┌─────┐
  │   2   │──────────→ │  3  │
  │       │←────────── │     │◉
  └───────┘   a,c      └─────┘
```

**Trace:** String "caabcb" - accepted ✓

---

### Exercise 3.4: Draw NFAs

**Draw NFAs for these regular expressions:**

1. **For:** `a*b`
   ```
   Your NFA:




   ```

2. **For:** `(a|b)*abb`
   ```
   Your NFA:




   ```

**Hint:** Use the patterns from textbook p. 34-36

---

### Transition Tables (from p. 35)

**From textbook:** We can represent NFAs as tables.

**Example transition table:**
```
State | a   | b   | c
------|-----|-----|-----
  1   | 2   | 2   | 1
  2   | 3   | -   | 3
  3   | -   | 2   | -
```

Where `-` means "no transition"

---

### Exercise 3.5: Transition Table

**For the `ID` pattern from textbook (p. 35):**

```
Pattern: letter(letter | digit)*
```

**Create the transition table:**
```
State | letter | digit
------|--------|-------
  1   | ???    | ???
  2   | ???    | ???
```

**Is this a DFA or NFA?** Why?




---

## Key Question 2: Why do we need finite automata?

**Your answer (think about how the lexer recognizes tokens):**




**Hint from textbook (p. 36):** "The lexical analysers that we are going to describe use DFAs as the mechanism for recognising token lexemes."

---

## Section 4.4.3: DFAs (pages 35-36)

**From textbook (p. 35):**
> "A **deterministic finite-state automaton** or **DFA** is a finite-state automaton for which, for each state and input symbol there is **at most one** state into which the machine can go."

**DFA rules:**
1. No ε-transitions
2. At most one transition per (state, symbol) pair

**Why DFAs matter:** They're easy to implement directly in code!

---

### Exercise 3.6: Is it a DFA?

**For each automaton, determine if it's a DFA or NFA:**

1. **Automaton A:**
   - State 1 →(a)→ State 2
   - State 1 →(b)→ State 3
   - State 2 →(a)→ State 2

   **Answer:** DFA or NFA? Why?



2. **Automaton B:**
   - State 1 →(a)→ State 2
   - State 1 →(a)→ State 3  (also on 'a'!)

   **Answer:** DFA or NFA? Why?



---

## Reflection After Week 3

**What's the relationship between regex and automata?**




**How does the lexer use these concepts?**




**What's still confusing?**




---

## ✅ WEEK 3 CHECKLIST - Complete Before Week 4:

**Required Reading:**
- [ ] Read Section 4.1 (Tokens) - pages 31-32
- [ ] Read Section 4.2 (Regular Expressions) - pages 32-33
- [ ] Read Section 4.3 (Tokens and Regular Expressions) - pages 33-34
- [ ] Read Section 4.4 (Finite State Automata) - pages 34-36

**Required Exercises:**
- [ ] Exercise 3.1: Identify tokens in code
- [ ] Exercise 3.2: Write regex for integers, identifiers, floats
- [ ] Exercise 3.3: Define ALL mini3adr token patterns
- [ ] Exercise 3.4: Draw NFAs for two patterns
- [ ] Exercise 3.5: Create transition table for ID
- [ ] Exercise 3.6: Identify DFA vs NFA

**Key Questions:**
- [ ] Answer: What attributes should tokens have?
- [ ] Answer: Why do we need finite automata?

**When all checked, you're ready for Week 4 (building the lexer)!**

---

**Navigation:** [← Week 2](phase0_week2.md) | [Back to Index](learning_journal.md) | [Next: Week 4 →](phase1_week4.md)
