# Mini-Compiler

A small C-like language compiler for learning how tokens become an AST and then
three-address code. Written in C, with Flex for lexing and Bison for parsing.

## Build and try

Install a C compiler, Flex, Bison and Python 3 (`apt install build-essential flex
bison` on Ubuntu; the macOS developer tools include them).

```sh
cd src/mini3adr
make
printf 'int x; x = 2 + 3 * 4; print(x);' | ./mini3adr
make test
```

Output:

```text
x = 0
%t1 = 3 * 4
%t2 = 2 + %t1
x = %t2
print x
```

Use `./mini3adr file.txt` to compile a file, or `./mini3adr --tokens file.txt`
to inspect tokens. Errors include line numbers, return a failing exit code and
produce no partial intermediate code.

## Language

Integer declarations, assignment, arithmetic (`+ - * /`), comparisons,
`print`, `if/else`, `while` and `//` comments. Variables must be declared at the
top level before use. There is one global symbol table; declarations initialize
to zero. No functions, types beyond integers, optimizer or machine-code backend.
The [language specification](docs/mini3adr_spec.md) defines the grammar and IR.

## Follow the stages

- `lexer.l`: token rules; `--tokens` exposes the stream.
- `parser.y`: precedence and AST construction.
- `ast.c`: symbol checking and intermediate-code generation.
- `tests/`: expected token fixtures, syntax/semantic errors and IR execution checks.

These files live in `src/mini3adr/`. Earlier standalone lexer/symbol-table lessons
are in `src/examples/lexer/`. Historical course notes and PDFs are in `docs/`;
the current executable behavior is defined by the specification and tests.
