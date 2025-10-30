# Example 1: Simplest Possible Lexer

**What this teaches:** The absolute basics of Lex

**Textbook reference:** Section 4.10, page 43

---

## What This Does

This is the simplest possible Lex program. It recognizes just one word: "hello"

When it sees "hello", it prints: `Found HELLO token!`
For any other character, it prints: `Found character: X`
For newlines, it prints: `Found newline`

---

## How to Build and Run

```bash
# Build the lexer
make

# Run interactively (type text, press Enter, Ctrl+D to quit)
./simple_lexer

# Or test with the provided file
make test
```

---

## Expected Output

When you run `make test` (which feeds `test.txt` to the lexer):

```
Found HELLO token!
Found newline
Found character: w
Found character: o
Found character: r
Found character: l
Found character: d
Found newline
Found HELLO token!
Found newline
...
```

---

## Understanding the Code

### The Structure

Every Lex program has three sections separated by `%%`:

```lex
%{
   /* C declarations (headers, globals, etc.) */
%}

%%
   /* Pattern-action rules */
%%

   /* C functions (main, yywrap, etc.) */
```

### The Rules Section

```lex
"hello"    { printf("Found HELLO token!\n"); }
```

This means: When you see the exact string "hello", execute the action in braces.

```lex
.          { printf("Found character: %c\n", yytext[0]); }
```

The `.` matches any single character (except newline).
`yytext` is a special variable that holds the matched text.

```lex
\n         { printf("Found newline\n"); }
```

`\n` matches a newline character.

### Special Lex Variables

- **`yytext`**: The actual text that matched (a string)
- **`yyleng`**: Length of the matched text
- **`yylex()`**: The function that runs the lexer

### Required Functions

**`yywrap()`**: Called when input ends. Return 1 to stop, 0 to continue with more input.

**`main()`**: Calls `yylex()` to start the lexer.

---

## Experiment!

Try modifying the code:

1. **Add another word:** Add a rule for "goodbye"
2. **Add whitespace handling:** Add a rule for spaces/tabs
3. **Count tokens:** Use a global variable to count how many "hello"s you see

---

## Common Build Issues

**If you get "lex: command not found":**
- Install flex: `brew install flex` (macOS) or `apt install flex` (Linux)

**If you get linking errors:**
- Try: `gcc lex.yy.c -o simple_lexer -lfl`
- Or: `gcc lex.yy.c -o simple_lexer` (without -ll)

---

## Next Step

Once you understand this, move to **Example 2** which recognizes multiple token types (keywords, identifiers, numbers).
