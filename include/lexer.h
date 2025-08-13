// include/lexer.h
#ifndef LEXER_H
#define LEXER_H

#include <stdlib.h> // For malloc, free, strtod
#include <string.h> // For strlen, strcpy, strdup
#include <stddef.h> // For size_t (should define size_t)
#include <stdio.h> // For EOF
#include "tokens.h"


// Forward declaration of Lexer struct
typedef struct Lexer Lexer;

typedef struct {
    TokenType type;
    char* identifier_str;
    double numeric_val;
} Token;

struct Lexer {
    char* source_code;
    unsigned int current_pos;
    Token current_token;
};

// Function prototypes for Lexer
Lexer* lexer_create(const char* source);
void lexer_destroy(Lexer* lexer);
Token lexer_get_next_token(Lexer* lexer);
const char* get_token_type_string(TokenType type);

#endif // LEXER_H