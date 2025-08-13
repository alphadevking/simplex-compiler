// lexer.c
#include "lexer.h"
#include <stdio.h> // For EOF
#include <string.h> // For strlen, memcpy, strdup, strtod
#include <stdlib.h> // For malloc, free, strtod
#include <ctype.h> // For isspace, isalpha, isalnum, isdigit
#include <stdbool.h> // For true/false

#include "utils.h" // For safe_strdup

Lexer* lexer_create(const char* source) {
    Lexer* lexer = (Lexer*)malloc(sizeof(Lexer));
    if (!lexer) {
        perror("Failed to allocate Lexer");
        return NULL;
    }
    lexer->source_code = safe_strdup(source);
    if (!lexer->source_code) {
        free(lexer);
        perror("Failed to duplicate source code");
        return NULL;
    }
    lexer->current_pos = 0;
    lexer->current_token = lexer_get_next_token(lexer); // Get the first token
    return lexer;
}

void lexer_destroy(Lexer* lexer) {
    if (lexer) {
        free(lexer->source_code);
        // lexer->identifier_str is no longer a member of Lexer, so no need to free here.
        free(lexer);
    }
}

Token lexer_get_next_token(Lexer* lexer) {
    // Skip any whitespace or comments.
    while (true) {
        // Skip whitespace
        while (lexer->current_pos < strlen(lexer->source_code) && isspace(lexer->source_code[lexer->current_pos])) {
            lexer->current_pos++;
        }

        // Skip single-line comments (//)
        if (lexer->current_pos + 1 < strlen(lexer->source_code) &&
            lexer->source_code[lexer->current_pos] == '/' &&
            lexer->source_code[lexer->current_pos + 1] == '/') {
            lexer->current_pos += 2; // Skip "//"
            // Skip until newline or EOF
            while (lexer->current_pos < strlen(lexer->source_code) &&
                   lexer->source_code[lexer->current_pos] != '\n' &&
                   lexer->source_code[lexer->current_pos] != '\r') {
                lexer->current_pos++;
            }
            // If we found a newline, skip it too
            if (lexer->current_pos < strlen(lexer->source_code) &&
                (lexer->source_code[lexer->current_pos] == '\n' || lexer->source_code[lexer->current_pos] == '\r')) {
                lexer->current_pos++;
                if (lexer->current_pos < strlen(lexer->source_code) &&
                    ((lexer->source_code[lexer->current_pos - 1] == '\r' && lexer->source_code[lexer->current_pos] == '\n') ||
                     (lexer->source_code[lexer->current_pos - 1] == '\n' && lexer->source_code[lexer->current_pos] == '\r'))) {
                    lexer->current_pos++; // Handle Windows-style newlines (\r\n)
                }
            }
            continue; // Go back to check for more whitespace or comments
        }
        break; // No more whitespace or comments, exit loop
    }

    if (lexer->current_pos == strlen(lexer->source_code)) {
        return (Token){EOF_TOKEN, NULL, 0.0};
    }

    char current_char = lexer->source_code[lexer->current_pos];

    // Handle identifiers and keywords.
    if (isalpha(current_char)) {
        size_t start_pos = lexer->current_pos;
        while (lexer->current_pos < strlen(lexer->source_code) && isalnum(lexer->source_code[lexer->current_pos])) {
            lexer->current_pos++;
        }
        size_t len = lexer->current_pos - start_pos;

        char* current_id_str = (char*)malloc(len + 1);
        if (!current_id_str) {
            perror("Failed to allocate current_id_str");
            return (Token){EOF_TOKEN, NULL, 0.0}; // Error token
        }
        snprintf(current_id_str, len + 1, "%.*s", (int)len, lexer->source_code + start_pos);

        Token result_token;
        if (strcmp(current_id_str, "let") == 0) {
            result_token = (Token){LET, NULL, 0.0};
        } else if (strcmp(current_id_str, "print") == 0) {
            result_token = (Token){PRINT, NULL, 0.0};
        } else {
            result_token = (Token){IDENTIFIER, safe_strdup(current_id_str), 0.0};
        }

        free(current_id_str); // Free the temporary string
        return result_token;
    }

    // Handle numbers.
    if (isdigit(current_char) || current_char == '.') {
        size_t start_pos = lexer->current_pos;
        while (lexer->current_pos < strlen(lexer->source_code) && (isdigit(lexer->source_code[lexer->current_pos]) || lexer->source_code[lexer->current_pos] == '.')) {
            lexer->current_pos++;
        }
        char* num_str = (char*)malloc(lexer->current_pos - start_pos + 1);
        if (!num_str) {
            perror("Failed to allocate num_str");
            return (Token){EOF_TOKEN, NULL, 0.0}; // Error token
        }
        snprintf(num_str, lexer->current_pos - start_pos + 1, "%s", lexer->source_code + start_pos);

        double val = strtod(num_str, NULL);
        free(num_str); // Free temporary string
        return (Token){NUMBER, NULL, val};
    }

    // Handle operators and other single characters.
    // Handle operators and other single characters.
    // For single-character tokens, the TokenType is just their ASCII value.
    // For other tokens, it's an enum value > 255.
    lexer->current_pos++; // Only increment once
    return (Token){(TokenType)current_char, NULL, 0.0};
}

const char* get_token_type_string(TokenType type) {
    switch (type) {
        case EOF_TOKEN: return "EOF";
        case DEF: return "DEF";
        case EXTERN: return "EXTERN";
        case IDENTIFIER: return "IDENTIFIER";
        case NUMBER: return "NUMBER";
        case PRINT: return "PRINT";
        case LET: return "LET";
        case PLUS: return "PLUS";
        case MINUS: return "MINUS";
        case STAR: return "STAR";
        case SLASH: return "SLASH";
        case EQUALS: return "EQUALS";
        case LPAREN: return "LPAREN";
        case RPAREN: return "RPAREN";
        case SEMICOLON: return "SEMICOLON";
        case COMMA: return "COMMA";
        default:
            if (type > 0 && type < 256) {
                // Return character for ASCII tokens
                static char str[2] = {0};
                str[0] = (char)type;
                return str;
            }
            return "UNKNOWN";
    }
}