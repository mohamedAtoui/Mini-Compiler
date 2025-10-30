# CS3470 Chapter 4: Lexical Analysis - Complete Map

**Source:** CS3470_4.pdf
**Pages:** 31-50
**Topic:** Lexical Analysis (Building a Lexer)

---

## Chapter Overview

This chapter covers how to build a **lexical analyzer (lexer)** that converts character streams into tokens.

**Main Pipeline:**
```
Regular Expression → NFA → DFA → Minimized DFA → Lex Code → Working Lexer
```

---

## Section Breakdown

### 📖 Section 4.1: Tokens (Pages 31-32)

**Key Concepts:**
- **Token:** Category/type (e.g., IF, ID, NUM)
- **Lexeme:** Actual string that matches (e.g., "if", "count", "123")
- **Pattern:** Rule describing which strings belong to a token
- **Attributes:** Additional info stored with token (lexeme, line number, value)

**Examples:**
- Token `IFSYM` has lexeme `{if}`
- Token `NUM` has pattern `{..., -2, -1, 0, 1, 2, 3, ...}`
- Token `ID` has pattern: letters+digits starting with letter, excluding keywords

**What the lexer does:**
1. Read characters from input
2. Group into tokens
3. Store lexemes in symbol table
4. Return tokens to parser
5. Remove comments and whitespace

---

### 📖 Section 4.2: Regular Expressions (Pages 32-33)

**Key Concepts:**
- Formal way to specify token patterns
- Built from: ε, a, rs, r*, r|s

**Definitions:**
1. `ε` - empty string
2. `a` - single character (a ∈ alphabet)
3. `rs` - concatenation of r and s
4. `r*` - zero or more occurrences of r (Kleene closure)
5. `r|s` - alternation (union)

**Precedence:** `*` > concatenation > `|`

**Examples from textbook:**
- `a|b = {a, b}`
- `(ab)* = {ε, ab, abab, ababab, ...}`
- `ab* = {a, ab, abb, abbb, ...}`
- `(ba|c)*d` = strings ending with d, with ba's and c's before

**Important properties:**
- `r|s = s|r` (commutative)
- `r|(s|t) = (r|s)|t` (associative)
- `r(s|t) = rs|rt` (distributive)

---

### 📖 Section 4.3: Tokens and Regular Expressions (Pages 33-34)

**Key Concepts:**
- Using regex to define token patterns
- Regular definitions (named patterns)

**Shorthand notation:**
1. `r+` - one or more (positive closure)
2. `r?` - zero or one
3. `[abc]` - character class
4. `[a-d]` - range
5. `[¬a-c]` - negation (anything except)

**Example regular definition:**
```
digit → 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9
letter → A | B | ... | Z | a | b | ... | z
id → letter(letter | digit)*
```

**Rules:**
- Each definition can reference previously defined names
- Used to build up complex patterns from simple ones

---

### 📖 Section 4.4: Finite State Automata (Pages 34-36)

#### 4.4.1: NFAs (Pages 34-35)

**Key Concepts:**
- **NFA** (Non-deterministic Finite Automaton) = directed graph
- **States:** Nodes in the graph
- **Transitions:** Arrows labeled with alphabet symbols
- **Start state:** Where machine begins
- **Accepting states:** Successful end states (double circles)

**Formal definition:**
- Set S of states
- Set L of input symbols (+ special ε)
- Function move(state, symbol) → set of states
- Start state s₀
- Set of accepting states

**Key feature:** Can have:
- Multiple transitions for same symbol
- ε-transitions (move without consuming input)

**Example from textbook (p. 34):**
```
NFA for c*(a|b)((a|c)b)*
- Accepts: caabcb ✓
- Rejects: caabc, cab ✗
```

#### 4.4.2: Transition Tables (Page 35)

**Key Concepts:**
- Table representation of NFA
- Row per state, column per input symbol
- Entries show which states are reachable

**Example:**
```
State | a   | b   | c
------|-----|-----|-----
  1   | 2   | 2   | 1
  2   | 3   | -   | 3
  3   | -   | 2   | -
```

#### 4.4.3: DFAs (Pages 35-36)

**Key Concepts:**
- **DFA** (Deterministic Finite Automaton)
- **Key difference:** At most one transition per (state, symbol)
- **No ε-transitions**

**Why DFAs matter:**
- Easy to implement directly in code
- Efficient to execute
- Used by actual lexers

**Formal definition:**
- For each state s and symbol a: `move(s,a)` contains at most one element
- `move(s, ε)` is always empty

---

### 📖 Section 4.5: Thompson's Construction (Pages 36-38)

**Key Concepts:**
- Systematic algorithm to build NFA from regex
- Uses inductive definition of regex

**Base cases:**

1. **For ε:**
   ```
   start → (ε) → accepting
   ```

2. **For single character a:**
   ```
   start → (a) → accepting
   ```

**Recursive cases:**

3. **For rs (concatenation):**
   ```
   NFA(r) → (ε) → NFA(s)
   ```

4. **For r|s (alternation):**
   ```
        ┌─(ε)→ NFA(r) ─(ε)─┐
   start┤                   ├→ accepting
        └─(ε)→ NFA(s) ─(ε)─┘
   ```

5. **For r* (Kleene closure):**
   ```
          ┌──────(ε)──────┐
          ↓               │
   start─(ε)→ NFA(r) ─(ε)─┴→ accepting
          └──────(ε)────────→
   ```

**Example from textbook (p. 38):**
- Regex: `(a|b)a(b|ε)*`
- Shows complete NFA construction step-by-step

**Key insight:**
- Mechanical process - no intuition needed!
- Can be programmed
- Forms basis of lexer generators

---

### 📖 Section 4.6: The Subset Construction (Pages 38-40)

**Key Concepts:**
- Algorithm to convert NFA to DFA
- DFA states = sets of NFA states

**Key operations:**

1. **ε-closure(T):**
   - Set of NFA states reachable from T via ε-transitions only

2. **T^a:**
   - Set of NFA states reachable from T via one 'a' transition

**Algorithm:**
```
1. T₀ = ε-closure({s₀})  (start state of DFA)
2. For each unmarked state T in DFA:
   a. Mark T
   b. For each symbol a:
      - U = ε-closure(T^a)
      - If U not in DFA, add it
      - Add transition T →(a)→ U
3. DFA accepting states = any T containing NFA accepting state
```

**Pseudocode (page 39-40):**
```
Dstates := epsilon-closure(s0)
while there is an unmarked state T in Dstates do
    mark T
    for each input symbol a do
        U := epsilon-closure(move(T,a))
        if NOT U IN Dstates then
            add U to Dstates
        moveD(T,a):=U
```

**Computing ε-closure (page 40):**
```
push all states in T
initialise epsilon-closure(T) to T
while NOT stack empty do
    pop t
    for each state u with edge from t to u labeled ε do
        if NOT u IN epsilon-closure(T)
            push u
            add u to epsilon-closure(T)
```

**Example from textbook (p. 39):**
- Shows complete subset construction for `(a|b)a(b|ε)*`
- NFA with 16 states → DFA with 5 states

---

### 📖 Section 4.7: Minimising a DFA (Pages 40-42)

**Key Concepts:**
- Reduce number of states
- Merge equivalent states (states that behave identically)

**Algorithm:**

1. **Add dead state d:**
   - Where undefined transitions go

2. **Initial partition:**
   - S₁ = {accepting states}
   - S₂ = {non-accepting} ∪ {d}

3. **Refine partitions:**
   - Two states s, t stay together if:
     - For all input symbols a:
     - move(s,a) and move(t,a) are in same partition
   - Otherwise: split into separate partitions

4. **Repeat until stable**

5. **Remove partition with d**

6. **Each partition becomes one state in minimal DFA**

**Example from textbook (p. 41-42):**
- Shows complete minimization process
- Step-by-step partition refinement
- DFA with 5 states → minimal DFA with 3 states

**Why minimize:**
- Fewer states = less memory
- Faster execution
- Simpler to understand

---

### 📖 Section 4.8: Lexical Analysis Algorithm (Page 42)

**Key Concepts:**
- How to use a DFA to recognize tokens

**Pseudocode:**
```c
s := s0
c := nextch()
while move(s, c) is non-empty do
    s := move(s, c)
    c := nextch()
end
if s lies in N then return "YES"
else return "NO"
```

**Implementation details:**
- `nextch()` reads next character
- `move(s, c)` looks up transition
- Check if final state is accepting

---

### 📖 Section 4.9: Lexer for Whole Language (Pages 42-43)

**Key Concepts:**
- Combining multiple token patterns
- Handling ambiguity

**Problem:**
- Need to recognize many different tokens
- Some patterns overlap (e.g., keywords vs identifiers)

**Solution:**
- Write separate machines for each token
- Join them together
- Use ordering to resolve conflicts

**Example from textbook (p. 42-43):**
- Pattern `rel` for `<`, `<=`, `<>`
- Two DFAs: one for `<=|<>`, one for just `<`
- Try longer match first (lookahead)

**Disambiguation rules:**
1. **Longest match** preferred
2. **First rule** wins if same length

**Keywords vs Identifiers:**
- Put keyword rules before identifier rule
- Lex automatically handles this

---

### 📖 Section 4.10: Lex (Pages 43-47)

**Key Concepts:**
- **Lex:** Lexical analyzer generator
- **Input:** Regex patterns + actions
- **Output:** C program that recognizes patterns

**Lex program structure (p. 43):**
```
declarations
%%
rules
%%
auxiliary procedures
```

**Three sections:**
1. **Declarations:** `%{...%}` C code, regex definitions
2. **Rules:** pattern {action} pairs
3. **Auxiliary:** C functions (main, yywrap, etc.)

**Simple example (p. 44):**
```lex
%{
#define rel 6
%}
rel <(=|>)?
%%
{rel}    {printf("rel") ;}
%%
```

**Lex workflow (p. 43):**
```
example.l → Lex → lex.yy.c → C compiler → a.out
```

**Commands:**
```bash
lex example.l
gcc lex.yy.c -lfl
./a.out
```

#### Lex Metasymbols (Pages 44-45)

**Pattern syntax:**
- `c` - non-operator character
- `\c` - character c literally
- `'s'` - string s literally
- `.` - any character except newline
- `^` - beginning of line
- `$` - end of line
- `[s]` - any character in string s
- `[^s]` - any character NOT in s
- `r{n,m}` - n to m occurrences
- `(r)` - grouping
- `r/s` - r when followed by s (lookahead)
- `[a-z]` - lowercase letters
- `[A-Z]` - uppercase letters
- `[0-9]` - digits
- `\t` - tab
- `\n` - newline

**Disambiguation (p. 46):**
- Longer substring wins
- First rule wins if same length

#### Working with Parser (Pages 45-47)

**Returning tokens:**
```c
{rel}  {yylval = install_rel(); return(rel);}
```

**Global variables:**
- `yylval` - attribute value passed to parser
- `yytext` - matched text
- `yyleng` - length of match

**Complete example (p. 45-46):**
```lex
%{
#define ifsym 7
#define thensym 8
#define id 10
%}
rel <(=|>)?
delim [\t \n]
ws {delim}+
letter [A-Za-z]
id {letter}{letter}*
%%
{ws}     { ;}
if       {return(ifsym) ;}
then     {return(thensym) ;}
{id}     {yylval = install_id(); return(id) ;}
{rel}    {yylval = install_rel(); return(rel) ;}
%%
```

**Context operator (p. 46-47):**
- `DO / {digit}({letter}|{digit})*...`
- Recognizes DO only if followed by specific pattern
- Doesn't consume the lookahead part

---

### 📖 Section 4.11: Symbol Tables (Pages 47-48)

**Key Concepts:**
- Store attribute information for identifiers
- Used throughout compilation phases

**Attributes to store (p. 47):**
- Type (int, float, etc.)
- Reference level (constant, variable, pointer)
- Line/column where declared
- Lines where used
- Value (for constants)
- Scope

**Data structure example (p. 47-48):**
```c
struct coordinate_struct {
    unsigned line;
    unsigned column;
    struct coordinate_struct* next;
};

struct sym_tab_struct {
    char *id;                        // Search key
    int scope;
    struct sym_tab_struct* type;
    unsigned reference_level;
    struct coordinate_struct instances;
    union {
        char c;
        float f;
        int i;
        void *p;
        char *s;
    } data;
};
```

**Operations needed:**
- Insert identifier
- Lookup identifier
- Delete identifier (when scope ends)
- Search (most common operation!)

**Performance considerations:**
- Lookups ~10x more frequent than insertions
- Linear search too slow (O(n/2) average)
- Need better data structure → hash tables

---

### 📖 Section 4.12: Hash Tables (Pages 48-50)

**Key Concepts:**
- Fast lookup: O(1) average
- Random distribution of identifiers

**Hash function from textbook (p. 49):**
```pascal
hashnumber := 0;
for i:=0 to length_of_string(str) do
    hashnumber := ord(str[i]) + hashprime*hashnumber;
hashnumber := hashnumber MOD hashsize;
```

**Key parameters:**
- `hashsize` - prime number (e.g., 101)
- `hashprime` - coprime with hashsize (e.g., 31)

**Collision handling:**
- Use linked lists (chaining)
- Multiple identifiers per bucket

**Structure (p. 48-49):**
```
Hash table (array of size n)
    ↓
Bucket 0 → id1 → id2 → ...
Bucket 1 → id3 → ...
Bucket 2 → (empty)
...
```

**Scope handling (p. 49-50):**
- Nested scopes supported
- Most recent declaration found first
- Scope markers in lists

**Diagram from textbook (p. 50):**
- Shows complete hash table with:
  - Hash buckets
  - Symbol entries with data
  - Scope chain
  - Current scope pointer

**Why hash tables work:**
- Even distribution across buckets
- Short chains per bucket
- Fast lookup even with many identifiers

---

## Complete Learning Path Using This Chapter

### Week 3: Theory (Sections 4.1-4.4)
- **4.1:** Understand tokens, lexemes, patterns
- **4.2:** Master regular expressions
- **4.3:** Write regex for token patterns
- **4.4:** Learn NFAs and DFAs
- **Exercises:** Hand-draw automata, create transition tables

### Week 4: Implementation (Sections 4.5-4.12)
- **4.5:** Apply Thompson's construction
- **4.6:** Convert NFA to DFA (subset construction)
- **4.7:** Minimize DFAs
- **4.8-4.9:** Understand lexer algorithms
- **4.10:** **Learn Lex tool** (main tool!)
- **4.11-4.12:** Implement symbol table with hash table
- **Exercises:** Write working Lex programs

---

## Key Algorithms Summary

| Algorithm | Input | Output | Purpose |
|-----------|-------|--------|---------|
| Thompson's | Regex | NFA | Build automaton from pattern |
| Subset Construction | NFA | DFA | Remove non-determinism |
| DFA Minimization | DFA | Minimal DFA | Reduce states |
| ε-closure | State set | State set | Find reachable states via ε |

---

## Common Patterns from Textbook

**Identifiers:**
```
letter → [a-zA-Z]
digit → [0-9]
id → {letter}({letter}|{digit})*
```

**Numbers:**
```
digit → [0-9]
number → {digit}+
```

**Relational operators:**
```
rel → < (ε | = | >)
```

**Whitespace:**
```
delim → [\t \n ]
ws → {delim}+
```

---

## Tools and Workflow

**From textbook:**
```
Regular Expression (manual)
    ↓ Thompson's construction
   NFA (page 36-38)
    ↓ Subset construction
   DFA (page 38-40)
    ↓ Minimization
Minimal DFA (page 40-42)
    ↓ Implement with Lex
   lex.yy.c (page 43)
    ↓ gcc
Working Lexer!
```

**Lex shortcuts all the manual steps!**

---

## Page Reference Quick Guide

| Topic | Pages |
|-------|-------|
| Tokens | 31-32 |
| Regular expressions | 32-33 |
| Token patterns | 33-34 |
| NFAs | 34-35 |
| DFAs | 35-36 |
| Thompson's construction | 36-38 |
| Subset construction | 38-40 |
| DFA minimization | 40-42 |
| Lexer algorithm | 42 |
| Multiple tokens | 42-43 |
| Lex tool | 43-47 |
| Symbol tables | 47-48 |
| Hash tables | 48-50 |

---

## Important Notes

1. **Order matters:** Keywords before identifiers in Lex rules
2. **Longest match:** Lex prefers longer matches
3. **First match wins:** If same length, first rule chosen
4. **Hash table size:** Use prime numbers
5. **Collision handling:** Use chaining (linked lists)
6. **ε-transitions:** NFA only, not in DFA
7. **yywrap():** Return 1 to stop, 0 to continue

---

This map covers **ALL** of Chapter 4 from your textbook. Use it to:
- Navigate the textbook
- Plan your learning
- Reference specific algorithms
- Find page numbers quickly
- Understand the complete picture

**Next:** Share parsing chapters for Week 5-6 map!
