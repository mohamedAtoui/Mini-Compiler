# Mini-Compiler

A compiler front end for **mini3adr**, a small C-like language, written from
scratch with `flex` — no parser generator libraries, no framework. Built while
working through a compilers course, one phase at a time.

**Where it is right now: the lexical analyser works. The parser is the next
phase and is not written yet.** So this repository tokenises mini3adr; it does
not yet build a syntax tree or emit three-address code.

## What it recognises

| Category | Tokens |
|---|---|
| Keywords | `int`, `if`, `while` |
| Identifiers | `{letter}({letter}\|{digit})*` |
| Numbers | `{digit}+` |
| Assignment / arithmetic | `=`, `+`, `-` |
| Relational | `<`, `>`, `<=`, `>=`, `==`, `!=` |
| Punctuation | `;`, `(`, `)`, `{`, `}` |

Unrecognised characters are reported with their line number rather than silently
skipped.

## An example, input and output

`src/mini3adr/tests/test02.txt`:

```c
int count;
count = 100;

while (count > 0) {
    count = count - 1;
}
```

`./lexer tests/test02.txt`:

```
Mini3ADR Lexer
==============

Line   1: INT             int
Line   1: ID              count
Line   1: SEMICOLON       ;
Line   2: ID              count
Line   2: ASSIGN          =
Line   2: NUM             100
Line   2: SEMICOLON       ;
Line   4: WHILE           while
Line   4: LPAREN          (
Line   4: ID              count
Line   4: GT              >
Line   4: NUM             0
Line   4: RPAREN          )
Line   4: LBRACE          {
Line   5: ID              count
Line   5: ASSIGN          =
Line   5: ID              count
Line   5: MINUS           -
Line   5: NUM             1
Line   5: SEMICOLON       ;
Line   6: RBRACE          }

==============
Total: 21 tokens, 6 lines
```

## Build and run

Needs `flex` and a C compiler (`apt install flex` / `brew install flex`).

```bash
cd src/mini3adr
make          # flex lexer.l -> lex.yy.c -> ./lexer
make test     # runs both programs in tests/
```

On macOS you may need to drop `-ll` from the link line in the `Makefile`.

## Repository layout

```
src/mini3adr/            the mini3adr lexer — the main project
  lexer.l                token rules
  tests/                 example programs
src/examples/lexer/      three worked examples, each independently buildable
  01_hello/              minimal flex program
  02_tokens/             token classification with an enum + printer
  03_symtab/             adds a hash-table symbol table (101 buckets,
                         collision chaining, first/last line tracking)
docs/                    weekly notes and textbook chapter maps
```

Each example directory has its own `Makefile` and `README.md`; `cd` into one and
run `make test`.

## Roadmap

- [x] Lexical analysis — keywords, identifiers, numbers, operators, punctuation
- [x] Symbol table (built in `examples/03_symtab`, not yet wired into `mini3adr`)
- [ ] Wire the symbol table into the mini3adr lexer
- [ ] Remaining operators and keywords (`*`, `/`, `%`, `else`, `return`)
- [ ] Grammar and parser
- [ ] Three-address code generation — the "3adr" the language is named for
