// include/tokens.h
#ifndef TOKENS_H
#define TOKENS_H

typedef enum {
    // Special tokens
    EOF_TOKEN = 0, // End of file

    // Commands/Keywords
    DEF = 256,
    EXTERN = 257,
    PRINT = 258,
    LET = 259,

    // Primary
    IDENTIFIER = 260,
    NUMBER = 261,

    // Operators
    PLUS = '+',
    MINUS = '-',
    STAR = '*',
    SLASH = '/',
    EQUALS = '=',
    LPAREN = '(',
    RPAREN = ')',
    SEMICOLON = ';',
    COMMA = ',',
} TokenType;

#endif // TOKENS_H