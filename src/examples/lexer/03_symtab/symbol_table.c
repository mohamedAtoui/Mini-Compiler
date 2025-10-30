/*
 * Symbol Table Implementation
 * Uses hash table with chaining for collisions
 *
 * Textbook reference: Section 4.12 (page 49) - hash function
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbol_table.h"

#define HASH_PRIME 31  /* Prime number for hash function */

/* Hash function from textbook (page 49) */
static unsigned int hash(const char *str) {
    unsigned int h = 0;
    while (*str) {
        h = (h * HASH_PRIME + *str) % HASH_SIZE;
        str++;
    }
    return h;
}

/* Create new symbol table */
SymbolTable* symtab_create(void) {
    SymbolTable *table = malloc(sizeof(SymbolTable));
    for (int i = 0; i < HASH_SIZE; i++) {
        table->buckets[i] = NULL;
    }
    table->count = 0;
    return table;
}

/* Insert or update symbol */
void symtab_insert(SymbolTable *table, const char *name, int line) {
    /* Check if already exists */
    SymbolEntry *entry = symtab_lookup(table, name);
    if (entry) {
        /* Update last use */
        entry->line_last = line;
        return;
    }

    /* Create new entry */
    entry = malloc(sizeof(SymbolEntry));
    entry->name = strdup(name);
    entry->line_first = line;
    entry->line_last = line;

    /* Insert at head of bucket */
    unsigned int h = hash(name);
    entry->next = table->buckets[h];
    table->buckets[h] = entry;
    table->count++;
}

/* Lookup symbol */
SymbolEntry* symtab_lookup(SymbolTable *table, const char *name) {
    unsigned int h = hash(name);
    SymbolEntry *entry = table->buckets[h];

    while (entry) {
        if (strcmp(entry->name, name) == 0) {
            return entry;
        }
        entry = entry->next;
    }
    return NULL;
}

/* Print all symbols */
void symtab_print(SymbolTable *table) {
    printf("\nSymbol Table (%d entries):\n", table->count);
    printf("=================================\n");
    printf("%-20s %10s %10s\n", "Name", "First", "Last");
    printf("---------------------------------\n");

    for (int i = 0; i < HASH_SIZE; i++) {
        SymbolEntry *entry = table->buckets[i];
        while (entry) {
            printf("%-20s %10d %10d\n",
                   entry->name, entry->line_first, entry->line_last);
            entry = entry->next;
        }
    }
}

/* Free symbol table */
void symtab_free(SymbolTable *table) {
    for (int i = 0; i < HASH_SIZE; i++) {
        SymbolEntry *entry = table->buckets[i];
        while (entry) {
            SymbolEntry *next = entry->next;
            free(entry->name);
            free(entry);
            entry = next;
        }
    }
    free(table);
}
