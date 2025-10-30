# Mini-Compiler Source Code

Welcome to the source code directory! This contains working examples and your compiler project.

---

## Directory Structure

```
src/
├── examples/lexer/          # Learning examples (Week 4)
│   ├── 01_hello/           # Simplest lexer
│   ├── 02_tokens/          # Multiple token types
│   ├── 03_symtab/          # With symbol table
│   └── 04_mini3adr/        # (You'll complete this!)
│
└── mini3adr/               # Your actual compiler
    ├── lexer.l             # Main lexer (start here!)
    ├── parser.y            # Parser (Week 5-6)
    ├── Makefile
    └── tests/              # Test programs
```

---

## Learning Path

### Week 4: Lexical Analysis

Work through the examples **in order**:

**1. Example 01_hello** - Understand Lex basics
```bash
cd examples/lexer/01_hello
make test
```

**2. Example 02_tokens** - Multiple token types
```bash
cd examples/lexer/02_tokens
make test
```

**3. Example 03_symtab** - Symbol tables
```bash
cd examples/lexer/03_symtab
make test
```

**4. Build Your Lexer** - Apply what you learned
```bash
cd mini3adr
# Edit lexer.l to add all mini3adr tokens
make
./lexer < tests/test01.txt
```

---

## Quick Start Guide

### Build an Example

```bash
cd examples/lexer/02_tokens
make              # Compile
make test         # Run with test file
./token_lexer     # Run interactively
```

### Build Your Compiler

```bash
cd mini3adr
make              # Compile lexer
make test         # Run test suite
make clean        # Remove generated files
```

---

## Common Issues

**"lex: command not found"**
- Install flex: `brew install flex` (macOS) or `apt install flex` (Linux)

**Linking errors with -ll or -lfl**
- Try removing the flag: `gcc lex.yy.c -o lexer`

**"undefined reference to yylex"**
- Make sure you're compiling lex.yy.c (generated file)

---

## What Each Example Teaches

| Example | Concepts | Files |
|---------|----------|-------|
| 01_hello | Basic Lex structure, patterns, actions | simple.l |
| 02_tokens | Token types, rule ordering, operators | tokens.{l,h,c} |
| 03_symtab | Hash tables, symbol storage | lexer.l, symbol_table.{h,c} |

---

## Next Steps

1. **Study each example** - Read the code and READMEs
2. **Compile and run** them
3. **Modify** them to experiment
4. **Build your lexer** in mini3adr/

When lexer is done, move to **Week 5** (Parsing)!

---

## Getting Help

- Check example READMEs
- Reference textbook Chapter 4
- Review docs/phase1_week4.md
- Ask Claude specific questions
