// include/parser.h
#ifndef PARSER_H
#define PARSER_H

#include <stdlib.h> // For malloc, free
#include <stdbool.h> // For bool
#include "lexer.h"
#include "ast.h"

// Forward declaration of Parser struct
struct Parser {
    Lexer* lexer;
    Token current_token;
};

typedef struct Parser Parser;

// Function prototypes for Parser
Parser* parser_create(Lexer* lexer);
void parser_destroy(Parser* parser);
Token parser_get_next_token(Parser* parser);
ExprAST* parse_expression(Parser* parser);
ExprAST* parse_number_expr(Parser* parser);
ExprAST* parse_paren_expr(Parser* parser);
ExprAST* parse_identifier_expr(Parser* parser);
ExprAST* parse_primary(Parser* parser);
ExprAST* parse_binary_op_rhs(Parser* parser, int expr_prec, ExprAST* lhs);
ExprAST* parse_let_expr(Parser* parser);
ExprAST* parse_print_expr(Parser* parser);
ProgramAST* parse_program(Parser* parser);

#endif // PARSER_H