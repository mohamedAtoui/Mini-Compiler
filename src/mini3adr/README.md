# Mini3ADR Compiler

Your main compiler project!

## Getting Started

### Step 1: Complete the Lexer

Edit `lexer.l` and add:
- All keywords from your mini3adr spec
- All operators
- All punctuation
- Symbol table integration

### Step 2: Build and Test

```bash
make              # Compile
make test         # Run tests
./lexer file.txt  # Test specific file
```

### Step 3: Add More Tests

Create `tests/test03.txt`, `test04.txt` etc. with different mini3adr programs.

## Week 4 Checklist

- [ ] All keywords recognized
- [ ] All operators recognized
- [ ] Identifiers stored in symbol table
- [ ] Line numbers tracked
- [ ] Error handling for invalid characters
- [ ] At least 5 test files passing

## What's Next?

Week 5-6: Add `parser.y` to build the parser!

## Tips

- Study the examples in `../examples/lexer/`
- Reference textbook Chapter 4
- Test incrementally (add one feature at a time)
