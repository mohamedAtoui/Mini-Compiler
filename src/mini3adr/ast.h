#ifndef MINI3ADR_AST_H
#define MINI3ADR_AST_H

typedef enum { NUMBER, VARIABLE, BINARY, UNARY, DECLARE, ASSIGN, PRINT, IF, WHILE } Kind;
typedef struct Node {
    Kind kind;
    char *text;
    int line;
    struct Node *a, *b, *c, *next;
} Node;

Node *node(Kind kind, const char *text, Node *a, Node *b, Node *c, int line);
Node *append(Node *list, Node *item);
void free_tree(Node *tree);
int validate(Node *tree);
void emit(Node *tree);

#endif
