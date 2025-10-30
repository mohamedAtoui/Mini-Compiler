# Phase 0, Week 2: Three-Address Code (TAC)

**Goal:** Understand intermediate representations before building a compiler

**Note:** Your textbook is Chapter 4 (Lexical Analysis), so we'll learn TAC concepts here without external reading!

**Navigation:** [← Week 1](phase0_week1.md) | [Back to Index](learning_journal.md) | [Next: Phase 1 →](phase1_overview.md)

---

## What is Three-Address Code?

TAC is an **intermediate representation** - halfway between high-level code and machine code.

**Key idea:** Each instruction has at most 3 "addresses" (operands):
```
result = operand1 operator operand2
```

**Example:**
```
High-level:  x = (a + b) * (c - d);

TAC (breaks it into simple steps):
t1 = a + b      ← temp variable t1 holds a+b
t2 = c - d      ← temp variable t2 holds c-d
x = t1 * t2     ← final result
```

Each line is simple: one operation, at most 3 things involved.

---

## Key Question: Why do compilers use intermediate representations like TAC?



1. **Simpler to analyze** - Each instruction is atomic (can't be broken down further)
2. **Easier to optimize** - Can rearrange simple instructions more easily
3. **Machine-independent** - Same TAC can target different CPUs
4. **Separates concerns** - Front-end produces TAC, back-end converts TAC to machine code






---

## Exercise 2.1: Manual TAC Translation

### Example 1: Arithmetic Expressions

**Given:**
```
int result;
result = (a + b) * (c - d);
```

**TAC translation:**
```
// Step 1: Do inner operations first
t1 = a + b
t2 = c - d
result = t1 * t2
```

**Now you try this one:**
```
x = a * b + c * d;
```

**Your TAC:**
```
// Fill in:
t1 = a * b
t2 = c * d
x = t1 + t2
```




---

### Example 2: Control Flow

**Given:**
```
int x;
if (x > 10) {
    x = x + 1;
}
```

TAC uses **labels** and **goto** for control flow:
```
    t1 = x > 10
    if_false t1 goto L1
    x = x + 1
L1: (finish)
```

**Explanation:**
- `t1 = x > 10` → Evaluate condition, store result in t1
- `if_false t1 goto L1` → If condition is false, jump to label L1
- `x = x + 1` → Execute if condition is true
- `L1:` → Label marking where to jump

---

**Now you try:**
```
if (a < b) {
    c = a;
} else {
    c = b;
}
```

**Your TAC with labels and gotos:**
```
// Fill in (Hint: You'll need 2 labels - one for else, one for end)
t1 = a < b
if_false t1 goto L1
c = a
goto L2
L1: c = b
L2: (continue)





```

---

## Checkpoint Questions

### Why does TAC use temporary variables (t1, t2, etc.)? What problem do they solve?

**Your answer (think about nested expressions like `(a+b)*(c-d)`):**

1. Store intermediate results: Where do you put the result of a + b when evaluating (a+b)*(c-d)?
2. Break complex into simple: CPU can only do one operation at a time, temps let us split it up
3. Order of operations: Forces explicit sequencing



**Hint:** What if you could only do one operation at a time? How would you store intermediate results?

---

## Reflection After Week 2

**What clicked for you about TAC?**




**How would you explain TAC to someone who doesn't know compilers?**




---

## ✅ WEEK 2 CHECKLIST - Complete Before Phase 1:

**Required Actions:**
- [ ] **Answer the "why TAC" question** in your own words
- [ ] **Complete TAC Exercise 1** (arithmetic expression: `x = a * b + c * d`)
- [ ] **Complete TAC Exercise 2** (if-else with labels)
- [ ] **Answer checkpoint question** about temporary variables
- [ ] **Complete reflection questions**

**When all checked, you're ready for Phase 1 (Lexical Analysis from Chapter 4)!**

---

## What's Next?

After completing Week 2, you'll move to **Phase 1: Lexical Analysis** where you'll:
- Work through Chapter 4 of your textbook
- Learn about tokens, regular expressions, and finite automata
- Build your first lexer using Lex/Flex

---

**Navigation:** [← Week 1](phase0_week1.md) | [Back to Index](learning_journal.md) | [Next: Phase 1 →](phase1_overview.md)
