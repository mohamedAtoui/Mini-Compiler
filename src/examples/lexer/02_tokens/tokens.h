/*
 * Token Definitions for Example 2
 *
 * These are the token types our lexer can recognize.
 * In a real compiler, these would be used by the parser.
 *
 * Textbook reference: Section 4.1 (page 31-32)
 */

#ifndef TOKENS_H
#define TOKENS_H

/* Token type enum - each token gets a unique integer */
typedef enum {
    /* Keywords */
    TOKEN_IF = 1,
    TOKEN_WHILE,
    TOKEN_INT,

    /* Identifiers and literals */
    TOKEN_ID,          /* Identifiers like x, count, myVar */
    TOKEN_NUM,         /* Numbers like 123, 456 */

    /* Operators */
    TOKEN_ASSIGN,      /* = */
    TOKEN_PLUS,        /* + */
    TOKEN_MINUS,       /* - */
    TOKEN_MULT,        /* * */
    TOKEN_DIV,         /* / */

    /* Relational operators */
    TOKEN_LT,          /* < */
    TOKEN_GT,          /* > */
    TOKEN_LE,          /* <= */
    TOKEN_GE,          /* >= */
    TOKEN_EQ,          /* == */
    TOKEN_NE,          /* != */

    /* Punctuation */
    TOKEN_SEMICOLON,   /* ; */
    TOKEN_LPAREN,      /* ( */
    TOKEN_RPAREN,      /* ) */
    TOKEN_LBRACE,      /* { */
    TOKEN_RBRACE,      /* } */

    TOKEN_EOF          /* End of file */
} TokenType;

/* Token structure - holds both type and value */
typedef struct {
    TokenType type;    /* What kind of token */
    char *lexeme;      /* The actual text */
    int line;          /* Line number (for error reporting) */
    int value;         /* For numbers, the actual value */
} Token;

/* Function to get token name as string (for debugging) */
const char* token_name(TokenType type);

#endif /* TOKENS_H */
