# MiniLang Compiler Learning Journey

**Welcome to your compiler construction learning path!** This journal tracks your progress through building a compiler from scratch.

---

## 📍 Current Status

**Currently working on:** Phase 0, Week 2 (complete this before Phase 1)
**Last updated:** 2025-10-30
**New:** Weeks 5-7 (Parsing) now available!

---

## 📚 Learning Path Overview

This journey is organized into phases and weeks. Each week has its own focused document with exercises, feedback, and checkpoints.

### 🎯 Learning Approach
- **You focus on:** Compiler concepts and design decisions
- **Claude handles:** C implementation details and build systems
- **Together:** Build a complete compiler while you deeply understand how it works

---

## 📖 Phase 0: Understanding Compilation (Weeks 1-2)

**Goal:** Understand what compilers do before building one

| Week | Topic | Status | Link |
|------|-------|--------|------|
| **Week 1** | The Big Picture | ✅ Complete | [→ Go to Week 1](phase0_week1.md) |
| **Week 2** | Three-Address Code | 🔄 In Progress | [→ Go to Week 2](phase0_week2.md) |

**Week 1 Checklist:**
- [ ] Revise Question 2 (multiple phases)
- [ ] Draw the tree for Task 2
- [ ] Answer reflection questions

**Week 2 Checklist:**
- [ ] Answer "why TAC" question
- [ ] Complete TAC Exercise 1
- [ ] Complete TAC Exercise 2
- [ ] Answer checkpoint question

---

## 📖 Phase 1: Lexical Analysis (Weeks 3-4)

**Goal:** Build a tokenizer and understand pattern matching
**Reference:** Chapter 4 of your textbook (CS3470_4.pdf)

| Week | Topic | Textbook Sections | Status | Link |
|------|-------|-------------------|--------|------|
| **Week 3** | Understanding Tokens | 4.1-4.4 (p.31-36) | ⏳ Ready | [→ Go to Week 3](phase1_week3.md) |
| **Week 4** | Building the Lexer | 4.5-4.12 (p.36-50) | ⏳ Ready | [→ Go to Week 4](phase1_week4.md) |

**Phase 1 covers:**
- **Week 3:** Tokens, lexemes, patterns, regular expressions, NFAs, DFAs
- **Week 4:** Thompson's construction, subset construction, DFA minimization, Lex tool, symbol tables, hash tables

**Week 3 Key Exercises:**
- Write regex patterns for mini3adr tokens
- Draw NFAs and DFAs by hand
- Create transition tables

**Week 4 Key Exercises:**
- Apply Thompson's construction
- Convert NFA to DFA manually
- Write complete Lex program
- Design and implement symbol table

---

## 📖 Phase 2: Syntax Analysis (Weeks 5-6)

**Goal:** Build a parser that understands program structure
**Reference:** Chapters 5 & 6 of your textbook (CS3470_5.pdf, CS3470_6.pdf)

| Week | Topic | Textbook Sections | Status | Link |
|------|-------|-------------------|--------|------|
| **Week 5** | Top-Down Parsing (LL) | Ch 5 (p.51-73) | ✅ Ready | [→ Go to Week 5](phase2_week5.md) |
| **Week 6** | Bottom-Up Parsing (LR) | Ch 6 (p.89-107) | ✅ Ready | [→ Go to Week 6](phase2_week6.md) |

**Phase 2 covers:**
- **Week 5:** Context-free grammars, FIRST/FOLLOW sets, LL(1) parsing, recursive descent, rdp tool
- **Week 6:** LR(0) items, DFA construction, SLR(1) parsing, stack-based parsing, YACC tool

**Week 5 Key Exercises:**
- Calculate FIRST and FOLLOW sets by hand
- Remove left recursion from grammars
- Write recursive descent parser
- Use rdp tool to generate parser

**Week 6 Key Exercises:**
- Construct LR(0) DFA by hand
- Build SLR(1) parse tables
- Trace stack-based LR parsing
- Write YACC grammar with semantic actions

**Textbook Maps:**
- [Chapter 5 Map](textbook_chapter5_map.md) - Complete reference for top-down parsing
- [Chapter 6 Map](textbook_chapter6_map.md) - Complete reference for bottom-up parsing

---

## 📖 Phase 3: Advanced Parsing (Week 7 - Optional)

**Goal:** Understand general parsing techniques for ALL grammars
**Reference:** Chapter 7 of your textbook (CS3470_7.pdf)

| Week | Topic | Textbook Sections | Status | Link |
|------|-------|-------------------|--------|------|
| **Week 7** | GLL Parsing (Advanced) | Ch 7 (p.89-103) | ✅ Ready (Optional) | [→ Go to Week 7](phase3_week7.md) |

**Phase 3 covers:**
- Explicit stacks and parallel processing
- Process descriptors and memoization
- Graph-structured stacks (GSS)
- Handling left recursion and ambiguity
- O(n³) general parsing

**Note:** Week 7 is **optional/advanced**. You already have practical tools (rdp and YACC) for real compiler work!

**Textbook Map:**
- [Chapter 7 Map](textbook_chapter7_map.md) - Complete reference for GLL parsing

---

## 📋 Quick Reference

### Key Files
- **Language Spec:** [mini3adr_spec.md](mini3adr_spec.md) - Define your language here
- **Textbooks:** CS3470_4.pdf, CS3470_5.pdf, CS3470_6.pdf, CS3470_7.pdf
- **📖 Textbook Maps:**
  - [textbook_chapter4_map.md](textbook_chapter4_map.md) - Lexical Analysis
  - [textbook_chapter5_map.md](textbook_chapter5_map.md) - Top-Down Parsing
  - [textbook_chapter6_map.md](textbook_chapter6_map.md) - Bottom-Up Parsing
  - [textbook_chapter7_map.md](textbook_chapter7_map.md) - GLL Parsing (Advanced)
- **Source Code:** ../src/examples/ (progressive examples) + ../src/mini3adr/ (your compiler)
- **Tests:** ../tests/ (test programs)

### Important Concepts to Master

**Phase 0:**
- [ ] Compilation vs Interpretation
- [ ] Why multiple compiler phases?
- [ ] Syntax vs Semantics
- [ ] Three-Address Code (TAC)

**Phase 1:**
- [ ] What is a token?
- [ ] Regular expressions
- [ ] NFA and DFA
- [ ] Symbol tables
- [ ] Hash tables

**Phase 2 (Weeks 5-6):**
- [ ] Context-free grammars (CFG)
- [ ] FIRST and FOLLOW sets
- [ ] LL(1) grammars and parsing
- [ ] Left recursion removal
- [ ] Recursive descent parsing
- [ ] LR(0) items and DFA construction
- [ ] SLR(1) parse tables
- [ ] Stack-based LR parsing
- [ ] YACC tool and semantic actions

**Phase 3 (Week 7 - Optional/Advanced):**
- [ ] Explicit stack management
- [ ] Process descriptors
- [ ] Graph-structured stacks (GSS)
- [ ] GLL parsing for all CFGs
- [ ] Handling ambiguity

---

## 💡 How to Use This Journal

1. **Start with the current week** - Click the link in the table above
2. **Work through exercises** - Don't skip the thinking questions!
3. **Complete the checklist** - Check boxes as you finish tasks
4. **Share your answers** - Discuss with Claude for feedback
5. **Move to next week** - Only after completing the checklist

### When You're Stuck
- Review the feedback in your current week's file
- Check the textbook reference (if applicable)
- Ask Claude specific questions
- Try rephrasing the question in your own words

### When You're Done with a Week
- Mark all checkboxes complete
- Update the status in this index (🔄 → ✅)
- Celebrate the progress!
- Move to the next week

---

## 🎯 Learning Principles

**Remember:**
1. **Understanding beats speed** - Take time to really get it
2. **Do the manual exercises** - They build intuition
3. **Answer questions in writing** - Forces clear thinking
4. **Test frequently** - Catch problems early
5. **Ask "why?"** constantly - Don't just accept how, understand why

---

## 📝 General Notes & Insights

Use this space for any "aha!" moments or connections you make across weeks:








---

## ❓ Questions for Claude

Keep a running list of things you want to understand better:

-
-
-

---

## 🏆 Milestones

- [ ] **Phase 0 Complete** - Understand compilation basics (Weeks 1-2)
- [ ] **Phase 1 Complete** - Built a working lexer (Weeks 3-4)
- [ ] **Phase 2 Complete** - Built a working parser with YACC (Weeks 5-6)
- [ ] **Phase 3 Complete** - Understand advanced parsing (Week 7 - Optional)
- [ ] **Full Compiler** - Generates three-address code!

---

**Ready to start?** → [Go to Week 1: The Big Picture](phase0_week1.md)
