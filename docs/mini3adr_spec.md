# mini3adr specification

A program is a sequence of statements. Identifiers match
`[A-Za-z_][A-Za-z0-9_]*`; integer literals contain decimal digits. Whitespace
and `//` line comments are ignored. Keywords are reserved.

```ebnf
program      = { statement } ;
statement    = "int", identifier, { ",", identifier }, ";"
             | identifier, "=", expression, ";"
             | "print", "(", expression, { ",", expression }, ")", ";"
             | "if", "(", condition, ")", block, [ "else", block ]
             | "while", "(", condition, ")", block ;
block        = "{", { statement }, "}" | statement ;
condition    = expression, comparison, expression ;
comparison   = "<" | "<=" | ">" | ">=" | "==" | "!=" ;
expression   = term, { ("+" | "-"), term } ;
term         = factor, { ("*" | "/"), factor } ;
factor       = identifier | integer | "(", expression, ")"
             | ("+" | "-"), factor ;
```

Unary operators bind most tightly, then multiplication/division, then
addition/subtraction. Binary arithmetic associates to the left. `else` belongs
to the nearest unmatched `if`. Conditions require exactly one comparison.

## Symbol rules

Declarations are permitted only at program level, before the variable's first
use. A single global symbol table rejects duplicate declarations and unknown
names. The teaching language has no block-local scope or shadowing.

## Intermediate representation

- `x = 0`: declaration with zero initialization.
- `%t1 = a + b`: arithmetic or comparison; temporaries cannot collide with identifiers.
- `%t2 = -a`: unary negation.
- `x = value`, `print value`: assignment and output.
- `L1:`, `goto L1`, `ifFalse value goto L1`: control flow.

Comparison results are 0 or 1. The compiler emits textual IR, rather than
executing operations: integer width, overflow and division traps belong to a
future backend. Tests contain a bounded reference interpreter for ordinary
integer cases; it is a test utility, not a production runtime.

The entire AST is checked before emission. Lexical, syntax and symbol errors
produce stderr diagnostics and a nonzero exit status. `--tokens` intentionally
runs only lexical analysis and therefore does not enforce declaration rules.

## Reproduce the examples

```sh
make -C src/mini3adr clean all test
src/mini3adr/mini3adr --tokens src/mini3adr/tests/test02.txt
src/mini3adr/mini3adr src/mini3adr/tests/test02.txt
```

The original examples have explicit `.tokens` expectation files. Additional
checks execute generated IR for arithmetic, every comparison, nested branches
and loops, and verify that malformed programs never emit partial output.
