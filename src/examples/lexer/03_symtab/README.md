# Example 3: Lexer with Symbol Table

**What this teaches:** Storing identifier information using hash tables

**Textbook:** Section 4.11-4.12 (pages 47-50)

---

## What's New

- **Symbol table** with hash table implementation
- **Tracks first/last use** of each identifier
- **Hash function** from textbook (page 49)
- **Collision handling** with chaining

---

## Build and Run

```bash
make test
```

Output shows tokens AND a symbol table summary:
```
Symbol Table (3 entries):
=================================
Name                      First       Last
---------------------------------
x                            1          7
y                            2          5
```

---

## Key Concepts

### Hash Function (Textbook p. 49)

```c
h = (h * HASH_PRIME + char) % HASH_SIZE
```

### Collision Handling

Multiple identifiers may hash to same bucket → use linked list

### Why Track Line Numbers?

- Error reporting: "variable 'x' used but not declared"
- Unused variable warnings
- Cross-reference table generation

---

## Experiment

1. Add type information to entries (int, float, etc.)
2. Add scope support (blocks)
3. Detect undeclared variables

---

## Next: Example 4

Complete mini3adr lexer with all features!
