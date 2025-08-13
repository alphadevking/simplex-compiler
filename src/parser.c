// parser.c
#include <stdio.h>   // For printf, fprintf
#include <stdlib.h>  // For malloc, free, realloc
#include <string.h>  // For strcmp, strdup
#include <stdbool.h> // For bool
#include <ctype.h>   // For isalnum, isalpha, isdigit, isspace

#include "lexer.h"   // Defines Token and Lexer structs
#include "ast.h"     // Defines ExprAST and other AST structs
#include "parser.h"  // Defines Parser struct and function prototypes

// Operator Precedence (for now, simple)
static int BinopPrecedence[256]; // Using an array for char-based lookup

// Function to get precedence, needs to be accessible by Parser methods
static int getTokenPrecedence(int tokenType) {
    if (tokenType >= 0 && tokenType < 256) { // Check if it's an ASCII character
        return BinopPrecedence[tokenType];
    }
    return -1; // Not a binary operator
}

// Parser creation and destruction
Parser* parser_create(Lexer* lexer) {
    Parser* parser = (Parser*)malloc(sizeof(Parser));
    if (!parser) {
        perror("Failed to allocate Parser");
        return NULL;
    }
    parser->lexer = lexer;
    parser->current_token = parser->lexer->current_token; // Use the current token from the lexer

    // Initialize BinopPrecedence (once)
    static bool initialized = false;
    if (!initialized) {
        for (int i = 0; i < 256; ++i) BinopPrecedence[i] = -1; // Default to -1
        BinopPrecedence['<'] = 10;
        BinopPrecedence['>'] = 10;
        BinopPrecedence['+'] = 20;
        BinopPrecedence['-'] = 20;
        BinopPrecedence['*'] = 40;
        BinopPrecedence['/'] = 40;
        initialized = true;
    }

    return parser;
}

void parser_destroy(Parser* parser) {
    if (parser) {
        // No dynamically allocated members in Parser struct itself
        // Lexer is destroyed separately, no need to free parser->lexer
        free(parser);
    }
}

Token parser_get_next_token(Parser* parser) {
    parser->current_token = lexer_get_next_token(parser->lexer);
    return parser->current_token;
}

ExprAST* parse_expression(Parser* parser) {
    ExprAST* LHS = parse_primary(parser);
    if (!LHS) {
        fprintf(stderr, "Error: Failed to parse primary expression.\n");
        return NULL;
    }
    return parse_binary_op_rhs(parser, 0, LHS);
}

ExprAST* parse_number_expr(Parser* parser) {
    NumberExprAST* result = create_NumberExprAST(parser->current_token.numeric_val);
    parser->current_token = parser_get_next_token(parser);
    return (ExprAST*)result;
}

ExprAST* parse_paren_expr(Parser* parser) {
    parser->current_token = parser_get_next_token(parser); // Eat (.
    ExprAST* V = parse_expression(parser);
    if (!V) {
        fprintf(stderr, "Error: Failed to parse expression inside parentheses.\n");
        return NULL;
    }

    if (parser->current_token.type != (TokenType)')') {
        fprintf(stderr, "Error: Expected ')' but got token type %d (%s)\n",
                parser->current_token.type, get_token_type_string(parser->current_token.type));
        return NULL;            // Expected ')'
    }
    parser->current_token = parser_get_next_token(parser); // Eat ).
    return V;
}

ExprAST* parse_identifier_expr(Parser* parser) {
    char* id_name = parser->current_token.identifier_str;
    parser->current_token = parser_get_next_token(parser); // Eat identifier.

    if (parser->current_token.type != (TokenType)'(') { // Simple variable ref.
        return (ExprAST*)create_VariableExprAST(id_name);
    }

    // Call.
    parser->current_token = parser_get_next_token(parser); // Eat '('.
    ExprAST** args = NULL;
    unsigned int num_args = 0;

    if (parser->current_token.type != (TokenType)')') {
        while (true) {
            args = (ExprAST**)realloc(args, (num_args + 1) * sizeof(ExprAST*));
            if (!args) {
                perror("Failed to reallocate args array");
                // Need to free previously allocated args and return NULL
                for (unsigned int i = 0; i < num_args; ++i) {
                    destroy_ExprAST(args[i]);
                }
                return NULL;
            }
            args[num_args] = parse_expression(parser);
            if (!args[num_args]) {
                fprintf(stderr, "Error: Failed to parse argument in function call.\n");
                // Free args already allocated before returning NULL
                for (unsigned int i = 0; i <= num_args; ++i) {
                    destroy_ExprAST(args[i]);
                }
                free(args);
                return NULL;
            }
            num_args++;

            if (parser->current_token.type == (TokenType)')') {
                break;
            }

            if (parser->current_token.type != (TokenType)',') {
                fprintf(stderr, "Error: Expected ')' or ',' but got token type %d (%s)\n",
                        parser->current_token.type, get_token_type_string(parser->current_token.type));
                // Free args already allocated before returning NULL
                for (unsigned int i = 0; i < num_args; ++i) {
                    destroy_ExprAST(args[i]);
                }
                free(args);
                return NULL; // Expected ')' or ','
            }
            parser->current_token = parser_get_next_token(parser);
        }
    }

    parser->current_token = parser_get_next_token(parser); // Eat ')'.

    return (ExprAST*)create_CallExprAST(id_name, args, num_args);
}

ExprAST* parse_primary(Parser* parser) {
    if (parser->current_token.type == IDENTIFIER) {
        return parse_identifier_expr(parser);
    } else if (parser->current_token.type == NUMBER) {
        return parse_number_expr(parser);
    } else if (parser->current_token.type == (TokenType)'(') {
        return parse_paren_expr(parser);
    } else {
        fprintf(stderr, "Error: Unknown token when expecting an expression. Got token type %d (%s)\n",
                parser->current_token.type, get_token_type_string(parser->current_token.type));
        return NULL; // Unknown token when expecting an expression
    }
}

ExprAST* parse_binary_op_rhs(Parser* parser, int expr_prec, ExprAST* lhs) {
    while (true) {
        TokenType bin_op_type = parser->current_token.type;
        int token_prec = getTokenPrecedence(bin_op_type);

        if (token_prec < expr_prec)
            return lhs;

        parser->current_token = parser_get_next_token(parser); // Eat binop

        ExprAST* rhs = parse_primary(parser);
        if (!rhs) {
            fprintf(stderr, "Error: Failed to parse right-hand side of binary operation.\n");
            return NULL;
        }

        TokenType next_bin_op_type = parser->current_token.type;
        int next_token_prec = getTokenPrecedence(next_bin_op_type);
        if (token_prec < next_token_prec) {
            rhs = parse_binary_op_rhs(parser, token_prec + 1, rhs);
            if (!rhs) {
                fprintf(stderr, "Error: Failed to parse nested binary operation.\n");
                return NULL;
            }
        }

        lhs = (ExprAST*)create_BinaryExprAST((char)bin_op_type, lhs, rhs);
    }
}

ExprAST* parse_let_expr(Parser* parser) {
    parser->current_token = parser_get_next_token(parser); // Eat 'let'
    if (parser->current_token.type != IDENTIFIER) {
        fprintf(stderr, "Error: Expected IDENTIFIER after 'let' but got token type %d (%s)\n",
                parser->current_token.type, get_token_type_string(parser->current_token.type));
        return NULL; // Expected identifier after 'let'
    }
    char* var_name = parser->current_token.identifier_str;
    parser->current_token = parser_get_next_token(parser); // Eat identifier

    if (parser->current_token.type != (TokenType)'=') {
        fprintf(stderr, "Error: Expected '=' after identifier but got token type %d (%s)\n",
                parser->current_token.type, get_token_type_string(parser->current_token.type));
        return NULL; // Expected '=' after identifier
    }
    parser->current_token = parser_get_next_token(parser); // Eat '='

    ExprAST* expr = parse_expression(parser);
    if (!expr) {
        fprintf(stderr, "Error: Failed to parse expression for 'let' statement.\n");
        return NULL;
    }

    // Consume the semicolon after a let statement
    if (parser->current_token.type == (TokenType)';') {
        parser->current_token = parser_get_next_token(parser); // Eat semicolon
    } else {
        fprintf(stderr, "Error: Expected semicolon after 'let' statement but got token type %d (%s)\n",
                parser->current_token.type, get_token_type_string(parser->current_token.type));
        destroy_ExprAST(expr);
        return NULL;
    }

    // For simplicity, we'll represent 'let' as a variable assignment.
    // In a real compiler, this would involve symbol table management.
    // For now, we'll just return the expression which assigns to the variable.
    // This is a simplification and might need refinement for full language features.
    return (ExprAST*)create_BinaryExprAST('=', (ExprAST*)create_VariableExprAST(var_name), expr);
}

ExprAST* parse_print_expr(Parser* parser) {
    parser->current_token = parser_get_next_token(parser); // Eat 'print'
    ExprAST* expr = parse_expression(parser);
    if (!expr) {
        fprintf(stderr, "Error: Failed to parse expression for 'print' statement.\n");
        return NULL;
    }

    // Consume the semicolon after a print statement
    if (parser->current_token.type == (TokenType)';') {
        parser->current_token = parser_get_next_token(parser); // Eat semicolon
    } else {
        fprintf(stderr, "Error: Expected semicolon after 'print' statement but got token type %d (%s)\n",
                parser->current_token.type, get_token_type_string(parser->current_token.type));
        destroy_ExprAST(expr);
        return NULL;
    }

    // For simplicity, we'll represent 'print' as a special function call.
    ExprAST** print_args = (ExprAST**)malloc(sizeof(ExprAST*));
    if (!print_args) {
        perror("Failed to allocate print_args");
        return NULL;
    }
    print_args[0] = expr;
    return (ExprAST*)create_CallExprAST("print", print_args, 1);
}

ProgramAST* parse_program(Parser* parser) { // Renamed from parse_top_level to parse_program
    ExprAST** expressions = NULL;
    unsigned int num_expressions = 0;

    // Top-level parsing loop
    // Top-level parsing loop
    while (parser->current_token.type != EOF_TOKEN) {
        ExprAST* expr = NULL;
        if (parser->current_token.type == (TokenType)';') {
            parser->current_token = parser_get_next_token(parser); // Eat semicolon
            continue; // Continue to next token
        } else if (parser->current_token.type == LET) {
            expr = parse_let_expr(parser);
        } else if (parser->current_token.type == PRINT) {
            expr = parse_print_expr(parser);
        } else { // Handle general expressions at top-level
            expr = parse_expression(parser);
            // Consume the semicolon after a general expression
            if (expr && parser->current_token.type == (TokenType)';') {
                parser->current_token = parser_get_next_token(parser); // Eat semicolon
            } else if (expr && parser->current_token.type != EOF_TOKEN) {
                fprintf(stderr, "Error: Expected semicolon after expression but got token type %d (%s)\n",
                        parser->current_token.type, get_token_type_string(parser->current_token.type));
                destroy_ExprAST(expr);
                return NULL;
            }
        }

        if (expr) {
            expressions = (ExprAST**)realloc(expressions, (num_expressions + 1) * sizeof(ExprAST*));
            if (!expressions) {
                perror("Failed to reallocate expressions array for ProgramAST");
                // Clean up already parsed expressions
                for (unsigned int i = 0; i < num_expressions; ++i) {
                    destroy_ExprAST(expressions[i]);
                }
                free(expressions);
                return NULL;
            }
            expressions[num_expressions++] = expr;
        } else {
            // Error already reported by specific parse_* function,
            // or if it's an unexpected token at top level
            if (parser->current_token.type != EOF_TOKEN) { // Only log if not EOF
                fprintf(stderr, "Error: Failed to parse statement at top-level. Unexpected token type %d (%s)\n",
                        parser->current_token.type, get_token_type_string(parser->current_token.type));
            }
            // Attempt to recover by skipping current token, or return NULL if parsing fails consistently
            // In a real compiler, more robust error recovery would be needed.
            for (unsigned int i = 0; i < num_expressions; ++i) {
                destroy_ExprAST(expressions[i]);
            }
            free(expressions);
            return NULL;
        }
    }
    return create_ProgramAST(expressions, num_expressions);
}