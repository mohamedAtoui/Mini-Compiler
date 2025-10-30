# Phase 3, Week 7: GLL Parsing (Advanced)

**Goal:** Understand general parsing techniques that handle ALL context-free grammars

**Textbook Reference:** Chapter 7 (CS3470_7.pdf), Pages 89-103
**Textbook Map:** [textbook_chapter7_map.md](textbook_chapter7_map.md) - Complete reference guide

**Navigation:** [← Week 6](phase2_week6.md) | [Back to Index](learning_journal.md)

**Note:** This week is **optional/advanced**. GLL is a modern (2009) research topic. You already have practical tools (rdp and YACC) for real compiler work!

---

## Why GLL? The Motivation

### Limitations We've Seen:

**LL(1) Parsers (Week 5):**
- ✗ Can't handle left recursion
- ✗ Restricted grammar class
- ✓ Fast (linear time)
- ✓ Easy to understand

**LR Parsers (Week 6):**
- ✓ Handle left recursion
- ✓ Larger grammar class
- ✗ Still can't handle ambiguity
- ✗ Complex table construction

**What if we want:**
- Original grammar (no transformation)
- Left recursion OK
- Ambiguity OK (multiple parse trees)
- Still reasonably fast

**Answer: GLL Parsing!**

---

## GLL at a Glance

**GLL = Generalized LL Parsing**

**Published:** 2009 (very modern!)

**Key Properties:**
- Handles **ALL** context-free grammars
- No grammar restrictions or transformations
- Worst-case: O(n³) time
- Best-case: O(n) for LL(1) grammars
- Can build parse forests for ambiguous grammars

**The Innovation:** Extend recursive descent with parallel processing and graph-structured stacks

---

## From Recursive Descent to GLL

### Step 1: Explicit Stacks (Section 7.2, p. 90-93)

**Traditional Recursive Descent:**
```c
void parseS() {
    if (current == 'a') {
        match('a');
        parseA();
        parseS();
    }
    // ...
}
```

**Problem:** Function call stack is implicit

**GLL Approach:** Make stack explicit!

**Explicit Stack Version:**
```c
i := 0;           // input position
s := [L0];        // explicit stack
R := ∅;           // return labels

LS:  // Start of parseS
    if (I[i] == 'a') {
        match('a');
        push(s, R1);  // Save return point
        goto LA;      // Call parseA
    R1:
        push(s, R2);
        goto LS;      // Call parseS
    R2:
        // Continue
    }
```

**Key Change:** Instead of calling functions, we:
- Push return labels onto explicit stack
- Use `goto` to jump to other parsers
- Pop returns from stack

---

## Exercise 7.1: Trace Explicit Stack Parser

### Grammar:
```
S ::= A S d | B S | ε
A ::= a
B ::= b
```

**Input:** "ab d"

**Initial State:**
- i = 0 (at 'a')
- s = [L0]
- R = ∅

**Parse Steps:**
```
Step 1: At LS, test first alternate (FIRST = {a})
        Current token 'a' ∈ {a}, so enter alternate 1
        push(s, R1), s = [L0, R1], goto LA

Step 2: At LA, match 'a'
        i = 1 (now at 'b')
        pop(s, R), R = {R1}, s = [L0]
        goto L0

Step 3: At L0, R = {R1}, remove R1 and goto R1

Step 4: At R1, push(s, R2), s = [L0, R2], goto LS

Continue this process...
```

**Your Turn:** Complete the trace until success or failure.

---

## Step 2: Handle Non-Determinism (Section 7.3, p. 93-97)

**Problem:** What if grammar is not LL(1)?
```
S ::= A S d | B S | ε
A ::= a | c        (both start with different symbols)
B ::= a d | b      (B also starts with 'a'!)
```

**At input 'a':** Should we choose S ::= A S d or S ::= B S?

**LL(1) Solution:** Transform grammar (but that's ugly!)

**GLL Solution:** Try **both paths in parallel**!

### Process Descriptors

**Descriptor = (Label, Stack, InputPosition)**

Example: (LS, [L0, R1], 2) means:
- Currently at label LS
- Stack is [L0, R1]
- Input position is 2

**Sets:**
- **R:** Descriptors to process (work queue)
- **U:** All descriptors ever created (prevent duplicates)

---

## Exercise 7.2: Elementary GLL Parsing

### Grammar:
```
S ::= A S d | B S | ε
A ::= a | c
B ::= a d | b
```

**Modified Parser (creates descriptors):**
```
LS:
    if (I[i] ∈ {a, c})  add((LS1, s, i), R)  // Try first alternate
    if (I[i] ∈ {a, b})  add((LS2, s, i), R)  // Try second alternate
    if (I[i] ∈ {d, $})  add((LS3, s, i), R)  // Try ε alternate
    goto L0

L0:
    if (R ≠ ∅) {
        remove (L, s', j) from R
        s := s'; i := j; goto L
    }
    else {
        if ((L0, [], m) ∈ U) success!
        else failure
    }
```

**Key Idea:** Create descriptor for each possible choice, process them all!

**Question:** For input "ad", which alternates will be tried?
```
Your answer:







```

---

## Step 3: Graph-Structured Stack (GSS) (Section 7.4, p. 97-99)

**Problem:** Exponentially many possible stacks!

**Example:** Two processes with stacks:
- Process 1: [L0, R1, R3]
- Process 2: [L0, R1, R5]

**They share:** [L0, R1]

**Solution:** Combine into a **graph**!

### GSS Structure

**Nodes:** Labeled with (Label, InputPosition)
**Edges:** Represent stack links

**Example GSS:**
```
($, 0) ← (L0, 0) ← (R1, 1) ← (R3, 1)
  u0       u1        u2     ↗
                            ← (R5, 1)
```

**Advantages:**
- Shared structure saves space
- Polynomial instead of exponential
- Enables practical general parsing

---

## Full GLL with GSS (Section 7.5, p. 99-101)

**Descriptor now:** (Label, GSSNode, InputPosition)

**Three Key Operations:**

### 1. create(L, u, j)

**Purpose:** Create or find GSS node, add edge

```
if no node labeled (L, j) exists: create it
let v = node labeled (L, j)
if no edge v → u:
    create edge v → u
    for all (v, k) in P:  // contingent pops!
        add descriptor (L, u, k) to R
return v
```

### 2. pop(u, j, R)

**Purpose:** Apply pop to all children, record for future

```
if u ≠ u0:  // u0 is base node
    add (u, j) to P
    for each child v of u:
        add descriptor (label_of_u, v, j) to R
```

### 3. add((L, u, j), R)

**Purpose:** Prevent duplicate processing

```
if (L, u, j) not in U:
    add to both U and R
```

---

## Exercise 7.3: GSS Construction

### Grammar:
```
S ::= a B c | A B d
A ::= a | c
B ::= b B | ε
```

**Input:** "a b b c"

**Initial GSS:**
```
u0 = ($, 0)  ← u1 = (L0, 0)
```

**After processing first 'a':**
```
Two paths possible:
1. S ::= a B c (first alternate)
2. S ::= A B d where A ::= a (second alternate)
```

**GSS becomes:**
```
         (R2, 0)  ← for path through A
        ↗       u3
u0 ← u1 ← (R1, 1)  ← for direct 'a' path
            u2
```

**Question:** Draw the final GSS after parsing "a b b c"
```
Your GSS:






```

---

## Why GLL Works: Key Insights

### 1. Parallel Exploration

Instead of choosing one path, **explore all paths**

### 2. Memoization

Set **U** prevents re-exploring same (Label, Stack, Input) combination

### 3. Sharing

**GSS** shares common stack prefixes

### 4. Contingent Pops

Set **P** handles pops when stacks converge later

**Result:** Cubic worst-case but efficient in practice!

---

## Complexity Analysis

**Time Complexity:**
- **Worst case:** O(n³) for ambiguous grammars
- **Best case:** O(n) for LL(1) grammars
- **Practical:** Often closer to linear

**Space Complexity:**
- Descriptors: O(n²) in worst case
- GSS nodes: O(n²) in worst case

**Why Cubic?**
- At most O(n²) descriptors (Label × GSSNode × InputPos)
- Each processed once
- Each processing takes O(n) worst case

---

## Comparison Table

| Feature | RD | LL(1) | LR(1) | GLL |
|---------|----|----|------|-----|
| Left recursion | ✗ | ✗ | ✓ | ✓ |
| Ambiguity | ✗ | ✗ | ✗ | ✓ |
| All CFGs | ✗ | ✗ | ✗ | ✓ |
| Time | O(n) | O(n) | O(n) | O(n) to O(n³) |
| Grammar transform | Yes | Yes | No | No |
| Published | 1960s | 1960s | 1965 | **2009** |
| Practical use | Common | Common | Very common | Research/special |

---

## When to Use GLL

**Use GLL when:**
- Grammar naturally left-recursive and can't/won't transform
- Grammar is ambiguous (want all parse trees)
- Research/experimental language
- Educational purposes (understanding general parsing)

**Don't use GLL when:**
- Grammar is LL(1) → use rdp
- Grammar is LALR → use YACC
- Need guaranteed linear time
- Production system (stick with proven tools)

**Real-World Example:** Experimental programming language with complex expression syntax that's naturally ambiguous

---

## Exercise 7.4: Design Choice

**Scenario:** You're building a parser for mini3adr language.

**Grammar properties:**
- Simple statement list
- Expression with left-recursive operators
- No ambiguity
- LL(1) after left-recursion removal

**Question:** Which parsing technique would you choose and why?

**Options:**
- A) Recursive descent (rdp)
- B) YACC (LALR)
- C) GLL

**Your choice:** _____

**Reasoning:**
```







```

---

## Checkpoint Questions

### Question 1: Explicit Stacks

**Why does GLL use explicit stacks instead of function call stack?**
```
Your answer:







```

### Question 2: GSS Purpose

**What problem does the Graph-Structured Stack solve?**
```
Your answer:







```

### Question 3: Cubic Complexity

**Why is GLL O(n³) in worst case but O(n) for LL(1) grammars?**
```
Your answer:







```

---

## Reflection Questions

### Modern Technique

**GLL was published in 2009. Why did it take so long to discover?**
```







```

### Practical Adoption

**Why isn't GLL more widely used in production compilers?**
```







```

### Future of Parsing

**What role might GLL play in future programming languages?**
```







```

---

## ✅ WEEK 7 CHECKLIST - Optional Advanced Content:

**Understanding:**
- [ ] Explain why LL and LR have limitations
- [ ] Understand explicit stack management
- [ ] Know what process descriptors represent
- [ ] Explain GSS structure and purpose

**GLL Mechanics:**
- [ ] Trace explicit stack parser
- [ ] Understand descriptor creation
- [ ] Know how GSS shares structure
- [ ] Explain create(), pop(), and add() operations

**Exercises:**
- [ ] Complete Exercise 7.1 (explicit stack trace)
- [ ] Complete Exercise 7.2 (elementary GLL)
- [ ] Complete Exercise 7.3 (GSS construction)
- [ ] Complete Exercise 7.4 (design choice)

**Hands-On (Optional):**
- [ ] Study example 11_gll_basic in src/examples/parser/
- [ ] Explore 12_gll_descriptors
- [ ] Understand 13_gll_gss implementation

**Textbook:**
- [ ] Read Chapter 7, Sections 7.1-7.4 (pages 89-99)
- [ ] Study GLL example (pages 99-101)
- [ ] Reference textbook_chapter7_map.md as needed

**Checkpoint:**
- [ ] Answer all checkpoint questions
- [ ] Complete reflection section
- [ ] Understand when GLL is appropriate

**Congratulations! You've completed the parsing phase!**

---

## What You've Accomplished

### Three Parsing Techniques Mastered:

**Week 5: Top-Down (LL)**
- FIRST/FOLLOW sets
- Recursive descent
- rdp tool
- ✓ Fast and simple

**Week 6: Bottom-Up (LR)**
- LR(0) items and DFA
- SLR(1) parse tables
- YACC tool
- ✓ Widely used

**Week 7: General (GLL)**
- Explicit stacks
- Process descriptors
- Graph-structured stacks
- ✓ Most powerful

### You Can Now:
- Choose appropriate parsing technique
- Build parsers for your language
- Use industry-standard tools (rdp, YACC)
- Understand cutting-edge research (GLL)

---

## Next Steps Beyond This Course

### For Your mini3adr Compiler:
1. Choose parsing technique (probably YACC)
2. Write complete grammar
3. Add semantic actions for code generation
4. Integrate with lexer from Week 4
5. Test thoroughly!

### Further Learning:
- **Parse tree construction:** Build AST for semantic analysis
- **Error recovery:** Better error messages and recovery
- **Semantic analysis:** Type checking, scope checking
- **Code generation:** From AST to three-address code
- **Optimization:** Improve generated code

---

## Additional Resources

- **Textbook Map:** [textbook_chapter7_map.md](textbook_chapter7_map.md) - Complete reference
- **Chapter 7 PDF:** CS3470_7.pdf pages 89-103
- **Practice Code:** src/examples/parser/11_gll_basic/ (optional)
- **Original Paper:** "GLL Parsing" by Scott and Johnstone (2009)

**Research Topic:** GLL is still an active research area! Recent work on:
- Incremental GLL parsing
- Error recovery in GLL
- Practical GLL implementations

---

## Final Thoughts

**You've learned three generations of parsing:**
- **1960s:** LL and LR (foundation)
- **1970s-2000s:** Tools like YACC (practical)
- **2009-present:** GLL (research frontier)

**Most important:** You understand **why** different techniques exist and **when** to use each one.

**Remember:** Good engineers choose the right tool for the job. Often, that's YACC, not the newest technique!

---

**Navigation:** [← Week 6](phase2_week6.md) | [Back to Index](learning_journal.md)

**Congratulations on completing Phase 2-3!** 🎉
