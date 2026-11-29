#include "ast.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void *allocate(size_t size) {
    void *value = calloc(1, size);
    if (!value) { perror("allocation"); exit(2); }
    return value;
}

Node *node(Kind kind, const char *text, Node *a, Node *b, Node *c, int line) {
    Node *n = allocate(sizeof(*n));
    n->kind = kind;
    n->text = text ? strdup(text) : NULL;
    if (text && !n->text) { perror("strdup"); exit(2); }
    n->a = a; n->b = b; n->c = c; n->line = line;
    return n;
}

Node *append(Node *list, Node *item) {
    if (!list) return item;
    Node *tail = list;
    while (tail->next) tail = tail->next;
    tail->next = item;
    return list;
}

void free_tree(Node *tree) {
    if (!tree) return;
    free_tree(tree->a); free_tree(tree->b); free_tree(tree->c);
    free_tree(tree->next); free(tree->text); free(tree);
}

typedef struct Symbol { const char *name; struct Symbol *next; } Symbol;
static Symbol *symbols;
static int errors;

static int declared(const char *name) {
    for (Symbol *s = symbols; s; s = s->next)
        if (!strcmp(s->name, name)) return 1;
    return 0;
}

static void error(Node *n, const char *message) {
    fprintf(stderr, "line %d: %s '%s'\n", n->line, message, n->text ? n->text : "");
    errors++;
}

static void expression(Node *n) {
    if (!n) return;
    if (n->kind == VARIABLE && !declared(n->text)) error(n, "undeclared variable");
    expression(n->a); expression(n->b);
}

static void statements(Node *n, int depth) {
    for (; n; n = n->next) {
        switch (n->kind) {
            case DECLARE:
                if (depth) error(n, "declarations must be at top level");
                else if (declared(n->text)) error(n, "duplicate declaration");
                else {
                    Symbol *s = allocate(sizeof(*s));
                    s->name = n->text; s->next = symbols; symbols = s;
                }
                break;
            case ASSIGN:
                if (!declared(n->text)) error(n, "undeclared variable");
                expression(n->a);
                break;
            case PRINT: expression(n->a); break;
            case IF:
                expression(n->a); statements(n->b, depth + 1); statements(n->c, depth + 1);
                break;
            case WHILE: expression(n->a); statements(n->b, depth + 1); break;
            default: error(n, "unexpected statement");
        }
    }
}

int validate(Node *tree) {
    symbols = NULL; errors = 0;
    statements(tree, 0);
    while (symbols) { Symbol *next = symbols->next; free(symbols); symbols = next; }
    return errors == 0;
}

static unsigned temporary, label;

static char *value(Node *n) {
    char buffer[40];
    if (n->kind == NUMBER || n->kind == VARIABLE) return strdup(n->text);
    char *left = value(n->a);
    unsigned id;
    if (n->kind == UNARY) { id = ++temporary; printf("%%t%u = %s%s\n", id, n->text, left); }
    else {
        char *right = value(n->b);
        /* Children must be emitted before the parent instruction. */
        id = ++temporary;
        printf("%%t%u = %s %s %s\n", id, left, n->text, right);
        free(right);
    }
    free(left);
    snprintf(buffer, sizeof buffer, "%%t%u", id);
    return strdup(buffer);
}

static void emit_statements(Node *n) {
    for (; n; n = n->next) {
        char *result;
        unsigned start, alternate, end;
        switch (n->kind) {
            case DECLARE: printf("%s = 0\n", n->text); break;
            case ASSIGN:
                result = value(n->a); printf("%s = %s\n", n->text, result); free(result); break;
            case PRINT:
                result = value(n->a); printf("print %s\n", result); free(result); break;
            case IF:
                alternate = ++label; end = ++label;
                result = value(n->a);
                printf("ifFalse %s goto L%u\n", result, alternate); free(result);
                emit_statements(n->b);
                printf("goto L%u\nL%u:\n", end, alternate);
                emit_statements(n->c); printf("L%u:\n", end);
                break;
            case WHILE:
                start = ++label; end = ++label;
                printf("L%u:\n", start);
                result = value(n->a);
                printf("ifFalse %s goto L%u\n", result, end); free(result);
                emit_statements(n->b);
                printf("goto L%u\nL%u:\n", start, end);
                break;
            default: break; /* validate() rejects non-statement nodes. */
        }
    }
}

void emit(Node *tree) { temporary = label = 0; emit_statements(tree); }
