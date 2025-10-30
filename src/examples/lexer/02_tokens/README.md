# Example 2: Multi-Token Lexer

**What this teaches:** Recognizing multiple token types (keywords, IDs, numbers, operators)

**Textbook:** Section 4.10 (pages 43-46), Section 4.1 (tokens)

---

## What's New

- **Token types** defined in `tokens.h`
- **Keywords** recognized before identifiers
- **Operators** including multi-character ones (`<=`, `>=`, `==`)
- **Line number tracking** for error reporting

---

## Build and Run

```bash
make
make test
```

Expected output:
```
Line 1: INT          "int"
Line 1: ID           "x"
Line 1: SEMICOLON    ";"
Line 2: ID           "x"
Line 2: ASSIGN       "="
Line 2: NUM          "10"
Line 2: PLUS         "+"
Line 2: NUM          "5"
Line 2: SEMICOLON    ";"
...
```

---

## Key Concepts

### 1. Rule Ordering Matters

**Keywords MUST come before identifiers!**

```lex
"if"       { /* matches first */ }
{id}       { /* matches after keywords fail */ }
```

If you put `{id}` first, "if" would be recognized as an identifier, not a keyword!

### 2. Longest Match Rule

For input "<=" :
- Both "<" and "<=" could match
- Lex chooses the longest match: "<="

This is why we put longer operators first.

### 3. Named Patterns

```lex
digit  [0-9]
id     {letter}({letter}|{digit})*
```

Defined in the first section, used in rules.

---

## Experiment

1. **Add `else` keyword**
2. **Add `%` (modulo) operator**
3. **Add float support** (numbers with decimal point)

---

## Next: Example 3

Symbol table - storing identifier information!
