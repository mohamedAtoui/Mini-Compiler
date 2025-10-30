/*
 * Symbol Table - stores identifier information
 * Textbook: Section 4.11-4.12 (pages 47-50)
 */

#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#define HASH_SIZE 101  /* Prime number for better distribution */

/* Symbol table entry - one per identifier */
typedef struct SymbolEntry {
    char *name;                  /* Identifier name */
    int line_first;              /* Line where first declared */
    int line_last;               /* Line where last used */
    struct SymbolEntry *next;    /* For hash collision chaining */
} SymbolEntry;

/* Symbol table - array of linked lists */
typedef struct {
    SymbolEntry *buckets[HASH_SIZE];
    int count;                   /* Total number of symbols */
} SymbolTable;

/* Create a new symbol table */
SymbolTable* symtab_create(void);

/* Insert or update a symbol */
void symtab_insert(SymbolTable *table, const char *name, int line);

/* Lookup a symbol */
SymbolEntry* symtab_lookup(SymbolTable *table, const char *name);

/* Print all symbols (for debugging) */
void symtab_print(SymbolTable *table);

/* Free symbol table memory */
void symtab_free(SymbolTable *table);

#endif /* SYMBOL_TABLE_H */
