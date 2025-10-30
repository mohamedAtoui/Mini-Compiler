# CS3470 Chapter 7: Syntax Analysis III – GLL Parsers - Complete Map

**Source:** CS3470_7.pdf
**Pages:** 89-103 (15 pages)
**Topic:** Generalized LL Parsing (handles ALL context-free grammars)

---

## Chapter Overview

This chapter introduces **Generalized LL (GLL) parsing**, a modern (2009) technique that extends recursive descent to handle **all context-free grammars**, including left-recursive ones.

**Key Achievement:**
```
Recursive Descent → Explicit Stacks → Parallel Descriptors → GSS → GLL Parser
```

**Properties:**
- Handles **ALL** CFGs (no restrictions!)
- Worst-case: O(n³) time complexity
- Best-case: Linear time on LL(1) grammars
- No grammar transformation needed
- **Left recursion works directly!**

---

## Section Breakdown

### 📖 Introduction (Page 89)

**Historical Context:**
- **1970:** Earley's O(n³) general parser (but incorrect tree construction)
- **General parsers:** Extensions of recursive descent or LR
- **Main RD problem:** Left recursion causes infinite loops
- **Traditional solution:** Remove left recursion first (obscures grammar)
- **2009:** First GLL parser published

**Key Innovation:** Explicit handling of what would be function call stack in RD parser

**Advantages:**
- Works on original grammar (no transformation)
- Linear time on LL(1) grammars
- Cubic worst-case for ambiguous grammars
- Hand implementation feasible
- ANSI C parser built before tool existed!

---

### 📖 Section 7.1: Introduction to GLL (Pages 89-90)

**Recursive Descent Review:**
- Collection of parse functions: `parseA()` for each non-terminal A
- Function selects alternate α based on current input
- Calls parse functions for symbols in α

**Two Main Problems:**
1. **Non-determinism:** Current input doesn't uniquely determine alternate
2. **Left recursion:** Parse function enters infinite loop

**GLL Solution:**
- **Spawn parallel processes** for each choice
- Each process has its own stack
- Combine stacks into **Graph Structured Stack (GSS)** when processes converge

**Process Descriptor:** Records parser configuration:
- Current parse position (line label)
- Stack state (GSS node)
- Input position

**Key Features:**
- Descriptors processed in turn
- All derivation routes explored
- Record of descriptors prevents repeated exploration
- **This record makes algorithm cubic!**

---

### 📖 Section 7.2: Using Explicit Call Stacks (Pages 90-93)

**Starting with LL(1) Grammar Γ₀:**
```
S ::= A S d | B S | ε
A ::= a | c
B ::= b
```

#### Traditional Recursive Descent:

```c
main() {
    i := 0
    parseS()
    if I[i] == $ report success else error()
}

parseS() {
    if (I[i] == a or I[i] == c) {
        parseA()
        parseS()
        if (I[i] == d) { i := i + 1 } else error()
    }
    else if (I[i] == b) {
        parseB()
        parseS()
    }
}

parseA() {
    if (I[i] == a) { i := i + 1 } else error()
}

parseB() {
    if (I[i] == b) { i := i + 1 } else error()
}
```

#### Explicit Stack Version:

**Changes for GLL:**
- Replace function calls with explicit stack operations
- Use **goto L** to jump to labeled positions
- **push(s, L)** and **pop(s, R)** for stack management
- Input position **i** tracks current token
- Set **R** holds return labels

**Complete Algorithm:**
```
i := 0; R := ∅; s := [L0]
goto LS

L0: if (R ≠ ∅) remove element L from R and goto L
    else { if (s == [] and i == m) return success
           else return failure }

LS:
LS1: if (I[i] == a or I[i] == c) {
        push(s, R1); goto LA
R1:     push(s, R2); goto LS
R2:     if (I[i] == d) { i := i + 1 } else goto L0
        pop(s, R); goto L0
    }
LS2: if (I[i] == b) {
        push(s, R3); goto LB
R3:     push(s, R4); goto LS
R4:     pop(s, R); goto L0
    }
LS3: if (I[i] == d or I[i] == $) {
        pop(s, R); goto L0
    }
    goto L0  /* all tests failed */
```

**Labels:**
- **LS, LA, LB:** Start of parse for each non-terminal
- **LS1, LS2, LS3:** Start of each alternate
- **R1, R2, R3, R4:** Return positions from function calls

**Stack Functions:**
```
push(s, L) {
    s := [s, L]
}

pop(s, R) {
    if (s is not empty) {
        remove top element L from s
        add L to R
    }
}
```

#### Example Trace: Input "bcd"

**Initial State:**
- i = 0 (at 'b')
- s = [L0]
- R = ∅

**Step-by-step (34 steps total):**
1. goto LS → test LS2 (I[0]='b') → push(s,R3), s=[L0,R3], goto LB
2. At LB: test 'b', i=1, pop(s,R), R={R3}, s=[L0], goto L0
3. At L0: remove R3 from R, goto R3
4. At R3: push(s,R4), s=[L0,R4], goto LS
5. At LS: test LS1 (I[1]='c') → push(s,R1), s=[L0,R4,R1], goto LA
... (continues with full trace)
34. Final: s=[], i=3=m, SUCCESS

**Exercises (Page 93):** Work through algorithm with inputs:
1. acd
2. b
3. aadd
4. ε (empty)
5. da
6. add
7. ccd

---

### 📖 Section 7.3: Non-LL(1) Grammars - Elementary Descriptors (Pages 93-97)

**Grammar Γ₁ (Non-LL(1)):**
```
S ::= A S d | B S | ε
A ::= a | c
B ::= a d | b
```

**Problem:** FIRST(A) ∩ FIRST(B) = {a} ≠ ∅
- Both A and B can start with 'a'
- Traditional RD can't decide which to choose

#### Elementary Descriptor:

**Definition:** Triple (L, s, j) where:
- **L:** line label
- **s:** complete stack
- **j:** input position

**Sets:**
- **R:** Current descriptors to process
- **U:** All descriptors ever added (prevents duplication)

#### Modified Operations:

**add((L, s, i), R):**
```
if ((L, s, i) not in U) {
    add (L, s, i) to U
    add (L, s, i) to R
}
```

**pop(s, i, R):**
```
if (s is not empty) {
    remove top element (L, j) from s to get s'
    if ((L, s', i) not in U) {
        add (L, s', i) to R and to U
    }
}
```

**push(s, L, k):**
```
s := [s, (L, k)]
```
Records both label L and input position k

#### Elementary GLL Algorithm for Γ₁:

```
i := 0; s := [(L0, 0)]; U := {(LS, s, i)}; R := ∅
goto LS

L0: if (R ≠ ∅) {
        remove (L, s1, j) from R
        s := s1; i := j; goto L
    }
    else {
        if ((L0, [], m) ∈ U) report success
        else report failure
    }

LS: if (I[i] ∈ {a, c}) add((LS1, s, i), R)
    if (I[i] ∈ {a, b}) add((LS2, s, i), R)
    if (I[i] ∈ {d, $}) add((LS3, s, i), R)
    goto L0

LS1: push(s, R1, i); goto LA
R1:  push(s, R2, i); goto LS
R2:  if (I[i] == d) { i := i + 1 } else goto L0
     pop(s, i, R); goto L0

LS2: push(s, R3, i); goto LB
R3:  push(s, R4, i); goto LS
R4:  pop(s, i, R); goto L0

LS3: pop(s, i, R); goto L0

LA: if (I[i] ∈ {a}) add((LA1, s, i), R)
    if (I[i] ∈ {c}) add((LA2, s, i), R)
    goto L0

LA1: if (I[i] == a) { i := i + 1 } else goto L0
     pop(s, i, R); goto L0

LA2: if (I[i] == c) { i := i + 1 } else goto L0
     pop(s, i, R); goto L0

LB: if (I[i] ∈ {a}) add((LB1, s, i), R)
    if (I[i] ∈ {b}) add((LB2, s, i), R)
    goto L0

LB1: if (I[i] == a) { i := i + 1 } else goto L0
     if (I[i] == d) { i := i + 1 } else goto L0
     pop(s, i, R); goto L0

LB2: if (I[i] == b) { i := i + 1 } else goto L0
     pop(s, i, R); goto L0
```

**Key Differences:**
- At each non-terminal: **test all alternates**, create descriptors
- Descriptors processed from R set
- Algorithm terminates when R is empty
- Success: (L0, [], m) in U

#### Example Trace: Input "ad"

Detailed trace showing:
- Descriptor creation: D1, D2, D3, D4, D5, D6, D7, etc.
- Stack evolution for each descriptor
- Multiple parallel processes
- Successful paths converging
- Final acceptance

**Problem with Elementary Descriptors:**
- Can create exponentially many descriptors
- Infinitely many possible stacks
- Need more efficient representation → **GSS**

---

### 📖 Section 7.4: The GSS and the Set P (Pages 97-99)

**Graph Structured Stack (GSS):**
- Combine all stacks into single graph structure
- Nodes labeled with (L, j) where L is label, j is input position
- Edges represent stack connections
- Descriptor records only top GSS node, not entire stack

#### Example Stack Representations:

**Single Stack:**
```
Stack [1, 4, 15, 11, 6, 5] as chain:
(1) ← (4) ← (15) ← (11) ← (6) ← (5)
```

**Three Stacks Combined:**
- [1, 4, 15, 11, 6, 5]
- [1, 4, 7, 2, 6, 5]
- [1, 4, 15, 3]

**GSS Representation:**
```
         (7) ← (2)
        ↗         ↘
(1) ← (4) ← (15) ← (11) ← (6) ← (5)
              ↘         ↙
               (3)    (node v)
                     (node u)
```

**Base Node u₀:** Labeled ($, 0), represents empty stack

#### For Grammar Γ₁, Input "ab":

**Initial GSS:**
```
($, 0) ← (L0, 0)
  u0       u1
```

**After Processing:**
```
($, 0) ← (L0, 0) ← (R1, 0) ← (R2, 1) ← (R4, 2)
  u0       u1        u2        u4        u5
                  ↖ (R3, 0)
                      u3
```

#### Full Descriptor:

**Definition:** (L, s, j) where s is GSS node (not entire stack)

#### Set P:

**Purpose:** Contains pairs (u, k) for which 'pop' has been executed
- Enables **contingent pop application**
- When new child added to u, apply pops retroactively

#### Modified Operations:

**add((L, u, j), R):**
```
if ((L, u, j) not in U) {
    add (L, u, j) to U
    add (L, u, j) to R
}
```

**pop(u, j, R):**
```
if (u ≠ u0) {
    add (u, j) to P
    for each child v of u {
        add((Lu, v, j), R)  // Lu is label in u
    }
}
```

**create(L, u, j):**
```
if there is not already a GSS node labeled (L, j) create one
let v be the GSS node labeled (L, j)
if there is not an edge from v to u {
    create an edge from v to u
    for all ((v, k) ∈ P) {
        add((L, u, k), R)
    }
}
return v
```

**Key Features:**
1. **Space efficiency:** Shared stack structure
2. **Reduced descriptors:** Nodes combine descriptors with same top
3. **Left recursion:** Loops in GSS handle recursive calls
4. **Contingent pops:** Set P ensures pops applied to new children

---

### 📖 Section 7.5: Example - A GLL Parser (Pages 99-101)

**Grammar Γ₂:**
```
S ::= a B c | A B d
A ::= a | c
B ::= b B | ε
```

#### Complete GLL Parser:

```
create GSS nodes u1 = (L0, 0), u0 = ($, 0) and edge from u1 to u0
i := 0; s := u1; U := {(LS, u1, 0)}; R := ∅; P := ∅
goto LS

L0: if (R ≠ ∅) {
        remove (L, s1, j) from R
        s := s1; i := j; goto L
    }
    else {
        if ((L0, u0, m) ∈ U) report success
        else report failure
    }

LS: if (I[i] ∈ {a}) add((LS1, s, i), R)
    if (I[i] ∈ {a, c}) add((LS2, s, i), R)
    goto L0

LS1: if (I[i] == a) { i := i + 1 } else goto L0
     s := create(R1, s, i); goto LB
R1:  if (I[i] == c) { i := i + 1 } else goto L0
     pop(s, i, R); goto L0

LS2: s := create(R2, s, i); goto LA
R2:  s := create(R3, s, i); goto LB
R3:  if (I[i] == d) { i := i + 1 } else goto L0
     pop(s, i, R); goto L0

LA: if (I[i] ∈ {a}) add((LA1, s, i), R)
    if (I[i] ∈ {c}) add((LA2, s, i), R)
    goto L0

LA1: if (I[i] == a) { i := i + 1 } else goto L0
     pop(s, i, R); goto L0

LA2: if (I[i] == c) { i := i + 1 } else goto L0
     pop(s, i, R); goto L0

LB: if (I[i] ∈ {b}) add((LB1, s, i), R)
    if (I[i] ∈ {c, d}) add((LB2, s, i), R)
    goto L0

LB1: if (I[i] == b) { i := i + 1 } else goto L0
     s := create(R4, s, i); goto LB
R4:  pop(s, i, R); goto L0

LB2: pop(s, i, R); goto L0
```

#### Example Trace: Input "abbc"

**Final GSS:**
```
            (R2, 0)
           ↗       u3
($, 0) ← (L0, 0) ← (R1, 1) ← (R4, 2) ← (R4, 3)
  u0       u1        u2        u4        u5
                            ↖ (R3, 1)
                                u6
```

**Key Observations:**
- Multiple processes run in parallel
- GSS nodes recombine when paths converge
- Contingent pops trigger new descriptors
- Efficient: no repeated descriptor processing

**Detailed Step-by-Step:**
1. Initial: i=0, s=u1, R={}, U={(LS,u1,0)}
2. At LS: I[0]=a, create D2=(LS1,u1,0) and D3=(LS2,u1,0)
3. Process D2: goto LS1, increment i=1, create u2=(R1,1)
4. At LB: I[1]=b, create D4=(LB1,u2,1)
5. Process D3: goto LS2, create u3=(R2,0)
... (continues with complete trace)
10. Success: (L0, u0, 4) in U

---

### 📖 Section 7.6: Formal Templates for Generating GLL Parsers (Pages 101-103)

#### Global Identifiers:

```
m         : length of input
I         : integer array[m+1] containing input (I[m] = $)
i         : current input position
GSS       : graph structured stack
s         : GSS node
P         : set of (GSS node, integer) pairs
R         : set of descriptors
U         : set of all created descriptors
```

#### FIRST/FOLLOW:

Same definitions as LL(1) parsing

#### SELECT Set:

```
SELECT(α, A) = {
    (FIRST(α) \ {ε}) ∪ FOLLOW(A)  if ε ∈ FIRST(α)
    FIRST(α)                       if ε ∉ FIRST(α)
}
```

#### Instance Numbering:

- Each non-terminal occurrence: Aₖ (kth instance of A)
- Each alternate: A ::= αₖ (kth alternate of A)

#### Templates:

**For Terminal a:**
```c
code(a) = if (I[i] == a) { i := i + 1 } else { goto L0 }
```

**For Non-terminal Instance Aₖ in B ::= αAβ:**
```c
code(Aₖ) = s := create(RAₖ, s, i); goto LA
RAₖ:
```

**For Production A ::= αₖ where αₖ = x₁x₂...xf:**
```c
code(A ::= αₖ) = code(x₁)
                 code(x₂)
                 ...
                 code(xf)
                 pop(s, i, R); goto L0
```
If αₖ = ε (f = 0): just `pop(s, i, R); goto L0`

**For Grammar Rule A ::= α₁ | ... | αt:**
```c
code(A) = if (I[i] ∈ SELECT(α₁, A)) add((LA1, s, i), R)
          ...
          if (I[i] ∈ SELECT(αt, A)) add((LAt, s, i), R)
          goto L0
LA1: code(A ::= α₁)
     ...
LAt: code(A ::= αt)
```

#### Complete GLL Algorithm Template:

```c
read input into I and set I[m] := $
create GSS nodes u1 = (L0, 0), u0 = ($, 0) and edge from u1 to u0
i = 0; s := u1; R := ∅; U := {(LS, u1, 0)}; P := ∅
goto LS

L0: if R ≠ ∅ {
        remove descriptor (L, u, j) from R
        s := u, i := j, goto L
    }
    else if ((L0, u0, m) ∈ U) { report success }
    else { report failure }

LA: code(A)
...
LX: code(X)
```

#### Extension Possibilities:

**Mentioned but not detailed:**
1. **Efficiency improvements:**
   - Remove redundant tests
   - Add tests before pop() and create()
   - Run in RD mode for LL(1) non-terminals
2. **Derivation tree construction** (non-trivial for ambiguous grammars)
3. **EBNF support** (handling [x] and {x} where x *⇒ ε)

---

## Important Algorithms Summary

| Algorithm | Input | Output | Purpose | Page |
|-----------|-------|--------|---------|------|
| Explicit Stack RD | LL(1) Grammar | Parser code | Convert RD to explicit | 90-93 |
| Elementary GLL | Non-LL(1) Grammar | Parser with descriptors | Handle non-determinism | 93-97 |
| create() | Label, node, position | GSS node | Build/update GSS | 98 |
| pop() | Node, position, R | Descriptors | Contingent pop application | 98 |
| Full GLL | Any CFG | Parser code | General parsing | 99-101 |
| Template Generation | Grammar | Parser template | Systematic construction | 101-103 |

---

## Key Algorithms in Detail

### **create(L, u, j) - Page 98**

```
if there is not already a GSS node v labeled (L, j):
    create node v labeled (L, j)

let v be the GSS node labeled (L, j)

if there is not an edge from v to u:
    create edge from v to u
    for all pairs (v, k) in P:
        add descriptor (L, u, k) to R and U

return v
```

**Purpose:** Create or find GSS node, handle contingent pops

### **pop(u, j, R) - Page 98**

```
if u ≠ u0:  // u0 is base node
    add (u, j) to P

    for each child v of u:
        let L be the label in node u
        add descriptor (L, v, j) to R and U
```

**Purpose:** Apply pop to all current children, record for future children

### **add((L, u, j), R) - Implicit**

```
if (L, u, j) not in U:
    add (L, u, j) to U
    add (L, u, j) to R
```

**Purpose:** Prevent duplicate descriptor processing

---

## Parsing Technique Comparisons

| Feature | RD | LL(1) | LR(1) | GLL |
|---------|----|----|------|-----|
| **Left recursion** | ✗ | ✗ | ✓ | ✓ |
| **Ambiguity** | ✗ | ✗ | ✗ | ✓ |
| **All CFGs** | ✗ | ✗ | ✗ | ✓ |
| **Time complexity** | O(n) | O(n) | O(n) | O(n) to O(n³) |
| **Space** | O(n) | O(n) | O(n) | O(n²) worst |
| **Grammar transform** | Yes | Yes | No | No |
| **Implementation** | Easy | Easy | Table | Moderate |
| **Published** | 1960s | 1960s | 1960s | **2009** |

---

## Grammar Class Hierarchy

```
LL(1) ⊂ LR(1) ⊂ All CFGs
          ↓
        GLL handles ALL CFGs
```

**GLL Advantages:**
- No grammar restrictions
- Original grammar preserved
- Left recursion works
- Ambiguity handled
- Linear on LL(1) grammars

**GLL Disadvantages:**
- Cubic worst-case
- More complex implementation than LL/LR
- Requires GSS management
- Tree construction for ambiguous grammars complex

---

## GSS Concepts

### **Node Structure:**
```
Node: (Label, InputPosition)
```

### **Edge:**
```
Edge: ParentNode → ChildNode
```

### **Base Node:**
```
u0 = ($, 0)  // Represents empty stack
```

### **Multiple Stacks Sharing:**

**Before GSS:**
- 3 stacks: [A,B,C], [A,B,D], [A,E,F]
- Storage: 9 elements

**With GSS:**
- Shared structure with 6 nodes
- Storage: 6 nodes + edges

**Efficiency:**
- Exponentially many stacks
- Polynomial space
- Enables practical general parsing

### **Loops in GSS:**
Handle left recursion!

**Example:** S ::= S a | ε
```
(S, 0) ←→ (R1, 0)  // Loop!
  ↓
(u0)
```

Loop represents recursive call without infinite descent.

---

## Descriptor Types

### **Elementary Descriptor:**
```
(Label, CompleteStack, InputPosition)
```
- Pro: Conceptually simple
- Con: Exponentially many possible

### **Full Descriptor:**
```
(Label, GSSNode, InputPosition)
```
- Pro: Polynomial number possible
- Con: Requires GSS management

### **Sets:**
- **R:** Descriptors to process (queue)
- **U:** All descriptors ever created (prevents duplicates)
- **P:** Pairs (node, position) where pop occurred (contingent application)

---

## Implementation Strategies

### **Basic GLL:**
1. Convert RD to explicit stacks
2. Use goto labels instead of calls
3. Track input position explicitly

### **Handle Non-determinism:**
1. Create descriptor for each choice
2. Process descriptors from R set
3. Record in U to prevent repeats

### **Efficiency with GSS:**
1. Share stack structures
2. Use create() to build GSS
3. Use pop() with contingent application
4. Prevent duplicate work

---

## Practical Considerations

### **When to Use GLL:**
- Grammar cannot be made LL(1) or LR(1)
- Left recursion natural in grammar
- Ambiguous grammar acceptable
- Parse forest needed (multiple derivations)

### **When Not to Use GLL:**
- Grammar is LL(1) - use RD instead
- Grammar is LALR - use YACC instead
- Must have guaranteed linear time
- Memory constrained environment

### **Optimization Opportunities:**
1. **LL(1) non-terminals:** Use RD mode (no descriptors)
2. **Redundant tests:** Remove when SELECT sets disjoint
3. **Pre-computed FIRST/FOLLOW:** Avoid runtime calculation
4. **Specialized GSS operations:** Optimize for common patterns

---

## Page Reference Quick Guide

| Topic | Pages |
|-------|-------|
| Introduction | 89 |
| GLL overview | 89-90 |
| Explicit stacks | 90-93 |
| Elementary descriptors | 93-97 |
| GSS introduction | 97-99 |
| Full GLL example | 99-101 |
| Formal templates | 101-103 |

---

## Important Notes

1. **GLL published 2009** - very modern technique
2. **Handles ALL CFGs** - no restrictions
3. **O(n³) worst case** - but linear on LL(1)
4. **GSS is key** - enables polynomial space
5. **Descriptors prevent loops** - set U records processed
6. **Set P enables contingent pops** - handle convergence
7. **create() builds GSS** - manages sharing
8. **pop() applies retroactively** - when paths join
9. **Templates systematic** - can auto-generate
10. **Left recursion works** - no transformation needed!

---

## Common Pitfalls

1. **Forgetting to check U** - leads to infinite loops
2. **Not implementing P** - miss contingent pops
3. **Wrong GSS node labels** - must include input position
4. **Not handling u0 in pop** - base case important
5. **Missing edge check in create** - duplicate edges bad
6. **Incorrect SELECT sets** - leads to missed paths

---

This map covers **ALL** of Chapter 7. Use it to:
- Understand modern general parsing
- Implement GLL parsers
- Handle left-recursive grammars
- Compare with LL and LR techniques
- Appreciate the 2009 breakthrough!

**This completes the three parsing chapters:**
- **Chapter 5:** LL (top-down, restricted)
- **Chapter 6:** LR (bottom-up, less restricted)
- **Chapter 7:** GLL (general, unrestricted)
