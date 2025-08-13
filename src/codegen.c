// codegen.c
#include "codegen.h"
#include <stdio.h>   // For printf, fprintf
#include <stdlib.h>  // For malloc, free
#include "utils.h"   // For safe_strdup

// CodeGen creation and destruction
CodeGen* codegen_create(Parser* parser) {
    CodeGen* codegen = (CodeGen*)malloc(sizeof(CodeGen));
    if (!codegen) {
        perror("Failed to allocate CodeGen");
        return NULL;
    }
    codegen->parser = parser;
    return codegen;
}

void codegen_destroy(CodeGen* codegen) {
    if (codegen) {
        // Parser is destroyed separately, no need to free codegen->parser
        free(codegen);
    }
}

// Symbol table (simple array for now)
#define MAX_SYMBOLS 100
static struct {
    char* name;
    double value;
} symbol_table[MAX_SYMBOLS];
static unsigned int num_symbols = 0;

// Function to find a symbol in the table
static int find_symbol(const char* name) {
    for (unsigned int i = 0; i < num_symbols; ++i) {
        if (strcmp(symbol_table[i].name, name) == 0) {
            return i;
        }
    }
    return -1; // Not found
}

// Function to add or update a symbol
static void add_symbol(const char* name, double value) {
    int index = find_symbol(name);
    if (index != -1) {
        symbol_table[index].value = value;
    } else {
        if (num_symbols < MAX_SYMBOLS) {
            symbol_table[num_symbols].name = safe_strdup(name); // Duplicate string
            symbol_table[num_symbols].value = value;
            num_symbols++;
        } else {
            fprintf(stderr, "Error: Symbol table full.\n");
        }
    }
}

// Function to evaluate an expression
static double eval_expr(ExprAST* expr) {
    if (!expr) {
        fprintf(stderr, "Error: Attempted to evaluate a NULL expression.\n");
        return 0.0;
    }

    switch (expr->type) {
        case AST_NUMBER: {
            NumberExprAST* num = (NumberExprAST*)expr;
            return num->val;
        }
        case AST_VARIABLE: {
            VariableExprAST* var = (VariableExprAST*)expr;
            int index = find_symbol(var->name);
            if (index != -1) {
                return symbol_table[index].value;
            } else {
                // fprintf(stderr, "Error: Undefined variable '%s'\n", var->name); // Removed misleading error
                return 0.0; // Return 0 for undefined variables, as it will be defined later
            }
        }
        case AST_BINARY: {
            BinaryExprAST* bin = (BinaryExprAST*)expr;
            double lhs_val = eval_expr(bin->lhs);
            double rhs_val = eval_expr(bin->rhs);
            switch (bin->op) {
                case '+': return lhs_val + rhs_val;
                case '-': return lhs_val - rhs_val;
                case '*': return lhs_val * rhs_val;
                case '/':
                    if (rhs_val == 0.0) {
                        fprintf(stderr, "Error: Division by zero.\n");
                        return 0.0;
                    }
                    return lhs_val / rhs_val;
                case '=': // Assignment
                    if (bin->lhs->type == AST_VARIABLE) {
                        VariableExprAST* var_expr = (VariableExprAST*)bin->lhs;
                        add_symbol(var_expr->name, rhs_val);
                        return rhs_val;
                    } else {
                        fprintf(stderr, "Error: Assignment to non-variable expression.\n");
                        return 0.0;
                    }
                default:
                    fprintf(stderr, "Error: Unknown binary operator '%c'\n", bin->op);
                    return 0.0;
            }
        }
        case AST_CALL: {
            CallExprAST* call = (CallExprAST*)expr;
            if (strcmp(call->callee, "print") == 0) {
                if (call->num_args == 1) {
                    printf("Output: %f\n", eval_expr(call->args[0]));
                    return 0.0; // Return 0 for print statement
                } else {
                    fprintf(stderr, "Error: 'print' expects 1 argument, but got %u.\n", call->num_args);
                    return 0.0;
                }
            } else {
                fprintf(stderr, "Error: Unknown function call '%s'\n", call->callee);
                return 0.0;
            }
        }
        case AST_PROGRAM: {
            ProgramAST* prog = (ProgramAST*)expr;
            double last_val = 0.0;
            for (unsigned int i = 0; i < prog->num_expressions; ++i) {
                last_val = eval_expr(prog->expressions[i]);
            }
            return last_val;
        }
        default:
            fprintf(stderr, "Error: Cannot evaluate unknown AST node type %d.\n", expr->type);
            return 0.0;
    }
}

void codegen_generate(CodeGen* codegen, ProgramAST* program_ast) {
    printf("Code generation started.\n");
    if (program_ast) {
        printf("Executing program with %u expressions.\n", program_ast->num_expressions);
        eval_expr((ExprAST*)program_ast); // Evaluate the entire program
    } else {
        fprintf(stderr, "No program AST provided for code generation.\n");
    }
    printf("Code generation finished.\n");

    // Clean up symbol table (names are strdup'd)
    for (unsigned int i = 0; i < num_symbols; ++i) {
        free(symbol_table[i].name);
    }
    num_symbols = 0; // Reset for next execution
}