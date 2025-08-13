// ast.c
#include "ast.h"
#include <stdio.h> // For perror, printf
#include <stdlib.h> // For malloc, free
#include "utils.h" // For safe_strdup

// Constructor-like functions
NumberExprAST* create_NumberExprAST(double val) {
    NumberExprAST* node = (NumberExprAST*)malloc(sizeof(NumberExprAST));
    if (!node) {
        perror("Failed to allocate NumberExprAST");
        return NULL;
    }
    node->type = AST_NUMBER;
    node->val = val;
    return node;
}

VariableExprAST* create_VariableExprAST(const char* name) {
    VariableExprAST* node = (VariableExprAST*)malloc(sizeof(VariableExprAST));
    if (!node) {
        perror("Failed to allocate VariableExprAST");
        return NULL;
    }
    node->type = AST_VARIABLE;
    node->name = safe_strdup(name);
    if (!node->name) {
        perror("Failed to duplicate variable name");
        free(node);
        return NULL;
    }
    return node;
}

BinaryExprAST* create_BinaryExprAST(char op, ExprAST* lhs, ExprAST* rhs) {
    BinaryExprAST* node = (BinaryExprAST*)malloc(sizeof(BinaryExprAST));
    if (!node) {
        perror("Failed to allocate BinaryExprAST");
        return NULL;
    }
    node->type = AST_BINARY;
    node->op = op;
    node->lhs = lhs;
    node->rhs = rhs;
    return node;
}

CallExprAST* create_CallExprAST(const char* callee, ExprAST** args, unsigned int num_args) {
    CallExprAST* node = (CallExprAST*)malloc(sizeof(CallExprAST));
    if (!node) {
        perror("Failed to allocate CallExprAST");
        return NULL;
    }
    node->type = AST_CALL;
    node->callee = safe_strdup(callee);
    if (!node->callee) {
        perror("Failed to duplicate callee name");
        free(node);
        return NULL;
    }
    node->args = (ExprAST**)malloc(num_args * sizeof(ExprAST*));
    if (!node->args && num_args > 0) { // Only error if num_args > 0
        perror("Failed to allocate CallExprAST arguments array");
        free(node->callee);
        free(node);
        return NULL;
    }
    for (unsigned int i = 0; i < num_args; ++i) {
        node->args[i] = args[i];
    }
    node->num_args = num_args;
    return node;
}

PrototypeAST* create_PrototypeAST(const char* name, char** args, unsigned int num_args) {
    PrototypeAST* node = (PrototypeAST*)malloc(sizeof(PrototypeAST));
    if (!node) {
        perror("Failed to allocate PrototypeAST");
        return NULL;
    }
    node->type = AST_PROTOTYPE;
    node->name = safe_strdup(name);
    if (!node->name) {
        perror("Failed to duplicate prototype name");
        free(node);
        return NULL;
    }
    node->args = (char**)malloc(num_args * sizeof(char*));
    if (!node->args && num_args > 0) {
        perror("Failed to allocate PrototypeAST arguments array");
        free(node->name);
        free(node);
        return NULL;
    }
    for (unsigned int i = 0; i < num_args; ++i) {
        node->args[i] = safe_strdup(args[i]);
        if (!node->args[i]) {
            perror("Failed to duplicate prototype argument name");
            for (unsigned int j = 0; j < i; ++j) {
                free(node->args[j]);
            }
            free(node->args);
            free(node->name);
            free(node);
            return NULL;
        }
    }
    node->num_args = num_args;
    return node;
}

FunctionAST* create_FunctionAST(PrototypeAST* proto, ExprAST* body) {
    FunctionAST* node = (FunctionAST*)malloc(sizeof(FunctionAST));
    if (!node) {
        perror("Failed to allocate FunctionAST");
        return NULL;
    }
    node->type = AST_FUNCTION;
    node->proto = proto;
    node->body = body;
    return node;
}

// Destructor-like functions
void destroy_NumberExprAST(NumberExprAST* expr) {
    if (expr) {
        free(expr);
    }
}

void destroy_VariableExprAST(VariableExprAST* expr) {
    if (expr) {
        free(expr->name);
        free(expr);
    }
}

void destroy_BinaryExprAST(BinaryExprAST* expr) {
    if (expr) {
        destroy_ExprAST(expr->lhs);
        destroy_ExprAST(expr->rhs);
        free(expr);
    }
}

void destroy_CallExprAST(CallExprAST* expr) {
    if (expr) {
        free(expr->callee);
        for (unsigned int i = 0; i < expr->num_args; ++i) {
            destroy_ExprAST(expr->args[i]);
        }
        free(expr->args);
        free(expr);
    }
}

void destroy_PrototypeAST(PrototypeAST* proto) {
    if (proto) {
        free(proto->name);
        for (unsigned int i = 0; i < proto->num_args; ++i) {
            free(proto->args[i]);
        }
        free(proto->args);
        free(proto);
    }
}

void destroy_FunctionAST(FunctionAST* func) {
    if (func) {
        destroy_PrototypeAST(func->proto);
        destroy_ExprAST(func->body);
        free(func);
    }
}

void destroy_ExprAST(ExprAST* expr) {
    if (expr) {
        switch (expr->type) {
            case AST_NUMBER: destroy_NumberExprAST((NumberExprAST*)expr); break;
            case AST_VARIABLE: destroy_VariableExprAST((VariableExprAST*)expr); break;
            case AST_BINARY: destroy_BinaryExprAST((BinaryExprAST*)expr); break;
            case AST_CALL: destroy_CallExprAST((CallExprAST*)expr); break;
            case AST_PROTOTYPE: destroy_PrototypeAST((PrototypeAST*)expr); break;
            case AST_FUNCTION: destroy_FunctionAST((FunctionAST*)expr); break;
            case AST_PROGRAM: destroy_ProgramAST((ProgramAST*)expr); break; // New case
            default: break;
        }
    }
}

ProgramAST* create_ProgramAST(ExprAST** expressions, unsigned int num_expressions) {
    ProgramAST* node = (ProgramAST*)malloc(sizeof(ProgramAST));
    if (!node) {
        perror("Failed to allocate ProgramAST");
        return NULL;
    }
    node->type = AST_PROGRAM;
    node->expressions = (ExprAST**)malloc(num_expressions * sizeof(ExprAST*));
    if (!node->expressions && num_expressions > 0) {
        perror("Failed to allocate ProgramAST expressions array");
        free(node);
        return NULL;
    }
    for (unsigned int i = 0; i < num_expressions; ++i) {
        node->expressions[i] = expressions[i];
    }
    node->num_expressions = num_expressions;
    return node;
}

void destroy_ProgramAST(ProgramAST* program) {
    if (program) {
        for (unsigned int i = 0; i < program->num_expressions; ++i) {
            destroy_ExprAST(program->expressions[i]);
        }
        free(program->expressions);
        free(program);
    }
}

void print_ast(ExprAST* ast, int indent) {
    if (!ast) return;

    for (int i = 0; i < indent; ++i) {
        printf("  ");
    }

    switch (ast->type) {
        case AST_NUMBER: {
            NumberExprAST* num = (NumberExprAST*)ast;
            printf("Number: %f\n", num->val);
            break;
        }
        case AST_VARIABLE: {
            VariableExprAST* var = (VariableExprAST*)ast;
            printf("Variable: %s\n", var->name);
            break;
        }
        case AST_BINARY: {
            BinaryExprAST* bin = (BinaryExprAST*)ast;
            printf("Binary Op: %c\n", bin->op);
            print_ast(bin->lhs, indent + 1);
            print_ast(bin->rhs, indent + 1);
            break;
        }
        case AST_CALL: {
            CallExprAST* call = (CallExprAST*)ast;
            printf("Call: %s (args: %u)\n", call->callee, call->num_args);
            for (unsigned int i = 0; i < call->num_args; ++i) {
                print_ast(call->args[i], indent + 1);
            }
            break;
        }
        case AST_PROTOTYPE: {
            PrototypeAST* proto = (PrototypeAST*)ast;
            printf("Prototype: %s (args: %u)\n", proto->name, proto->num_args);
            for (unsigned int i = 0; i < proto->num_args; ++i) {
                for (int j = 0; j < indent + 1; ++j) {
                    printf("  ");
                }
                printf("Arg: %s\n", proto->args[i]);
            }
            break;
        }
        case AST_FUNCTION: {
            FunctionAST* func = (FunctionAST*)ast;
            printf("Function:\n");
            print_ast((ExprAST*)func->proto, indent + 1);
            print_ast(func->body, indent + 1);
            break;
        }
        case AST_PROGRAM: {
            ProgramAST* prog = (ProgramAST*)ast;
            printf("Program (expressions: %u):\n", prog->num_expressions);
            for (unsigned int i = 0; i < prog->num_expressions; ++i) {
                print_ast(prog->expressions[i], indent + 1);
            }
            break;
        }
        default:
            printf("Unknown AST Node Type: %d\n", ast->type);
            break;
    }
}