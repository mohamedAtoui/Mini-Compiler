/*
 * Token utility functions
 */

#include "tokens.h"

/* Convert token type to string for debugging/printing */
const char* token_name(TokenType type) {
    switch(type) {
        case TOKEN_IF:        return "IF";
        case TOKEN_WHILE:     return "WHILE";
        case TOKEN_INT:       return "INT";
        case TOKEN_ID:        return "ID";
        case TOKEN_NUM:       return "NUM";
        case TOKEN_ASSIGN:    return "ASSIGN";
        case TOKEN_PLUS:      return "PLUS";
        case TOKEN_MINUS:     return "MINUS";
        case TOKEN_MULT:      return "MULT";
        case TOKEN_DIV:       return "DIV";
        case TOKEN_LT:        return "LT";
        case TOKEN_GT:        return "GT";
        case TOKEN_LE:        return "LE";
        case TOKEN_GE:        return "GE";
        case TOKEN_EQ:        return "EQ";
        case TOKEN_NE:        return "NE";
        case TOKEN_SEMICOLON: return "SEMICOLON";
        case TOKEN_LPAREN:    return "LPAREN";
        case TOKEN_RPAREN:    return "RPAREN";
        case TOKEN_LBRACE:    return "LBRACE";
        case TOKEN_RBRACE:    return "RBRACE";
        case TOKEN_EOF:       return "EOF";
        default:              return "UNKNOWN";
    }
}
