"""Observable language behavior, including executing the emitted teaching IR."""

import subprocess
import unittest
from pathlib import Path

COMPILER = Path(__file__).resolve().parents[1] / "mini3adr"


def compile_source(source, *args):
    return subprocess.run(
        [str(COMPILER), *args],
        check=False,
        input=source,
        text=True,
        capture_output=True,
        timeout=5,
    )


def execute_ir(code):
    lines = code.splitlines()
    labels = {line[:-1]: i for i, line in enumerate(lines) if line.endswith(":")}
    values, printed, pc = {}, [], 0

    def number(text):
        return values[text] if text in values else int(text)

    operations = {
        "+": lambda a, b: a + b,
        "-": lambda a, b: a - b,
        "*": lambda a, b: a * b,
        "/": lambda a, b: int(a / b),
        "<": lambda a, b: int(a < b),
        ">": lambda a, b: int(a > b),
        "<=": lambda a, b: int(a <= b),
        ">=": lambda a, b: int(a >= b),
        "==": lambda a, b: int(a == b),
        "!=": lambda a, b: int(a != b),
    }
    for _ in range(10000):
        if pc >= len(lines):
            return printed
        line = lines[pc]
        pc += 1
        if line.endswith(":"):
            continue
        if line.startswith("print "):
            printed.append(number(line[6:]))
            continue
        if line.startswith("goto "):
            pc = labels[line[5:]]
            continue
        if line.startswith("ifFalse "):
            condition, label = line[8:].split(" goto ")
            if not number(condition):
                pc = labels[label]
            continue
        target, expression = line.split(" = ")
        parts = expression.split()
        if len(parts) == 3:
            value = operations[parts[1]](number(parts[0]), number(parts[2]))
        elif expression.startswith("-") and expression[1:] in values:
            value = -number(expression[1:])
        else:
            value = number(expression)
        values[target] = value
    raise AssertionError("IR did not terminate")


class CompilerTests(unittest.TestCase):
    def test_original_lexer_examples(self):
        folder = Path(__file__).parent
        for name in ["test01", "test02"]:
            with self.subTest(name=name):
                result = compile_source(
                    (folder / (name + ".txt")).read_text(), "--tokens"
                )
                self.assertEqual(result.returncode, 0, result.stderr)
                self.assertEqual(
                    result.stdout, (folder / (name + ".tokens")).read_text()
                )

    def test_token_sequence(self):
        result = compile_source(
            "int x_1; // ignored\nx_1 = 20 + 3; if (x_1 >= 2) print(x_1);", "--tokens"
        )
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(
            result.stdout.splitlines(),
            [
                "KEYWORD\tint",
                "ID\tx_1",
                "SYMBOL\t;",
                "ID\tx_1",
                "SYMBOL\t=",
                "NUM\t20",
                "SYMBOL\t+",
                "NUM\t3",
                "SYMBOL\t;",
                "KEYWORD\tif",
                "SYMBOL\t(",
                "ID\tx_1",
                "RELOP\t>=",
                "NUM\t2",
                "SYMBOL\t)",
                "KEYWORD\tprint",
                "SYMBOL\t(",
                "ID\tx_1",
                "SYMBOL\t)",
                "SYMBOL\t;",
            ],
        )

    def test_precedence_unary_and_parentheses(self):
        result = compile_source("int x,y; x=2+3*4; y=-(x+1); print(x,y);")
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(execute_ir(result.stdout), [14, -15])
        self.assertLess(result.stdout.index("3 * 4"), result.stdout.index("2 +"))

    def test_nested_loop_and_branch(self):
        result = compile_source(
            "int x,sum; x=0; sum=0; while(x<5){ if(x!=2){sum=sum+x;} else {sum=sum+10;} x=x+1;} print(sum);"
        )
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(execute_ir(result.stdout), [18])

    def test_all_comparisons(self):
        for operator in ["<", "<=", ">", ">=", "==", "!="]:
            with self.subTest(operator=operator):
                result = compile_source(
                    f"int x; x=2; if(x {operator} 2) print(1); else print(0);"
                )
                self.assertEqual(result.returncode, 0, result.stderr)
                expected = int(
                    {
                        "<": False,
                        "<=": True,
                        ">": False,
                        ">=": True,
                        "==": True,
                        "!=": False,
                    }[operator]
                )
                self.assertEqual(execute_ir(result.stdout), [expected])

    def test_errors_produce_no_partial_ir(self):
        for source in [
            "int x x=2;",
            "int x; x=;",
            "int x; while(x<2){x=x+1;",
            "int x; x=@;",
            "x=2;",
            "int x,x;",
            "int x; x=y;",
            "if(1<2){int y;}",
        ]:
            with self.subTest(source=source):
                result = compile_source(source)
                self.assertNotEqual(result.returncode, 0)
                self.assertEqual(result.stdout, "")
                self.assertRegex(result.stderr, r"line \d+:")

    def test_nearest_if_owns_else(self):
        result = compile_source("if(1==1) if(0==1) print(1); else print(2);")
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(execute_ir(result.stdout), [2])


if __name__ == "__main__":
    unittest.main()
