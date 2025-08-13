// include/ast.h
#ifndef AST_H
#define AST_H

#include <stdlib.h> // For malloc, free
#include <string.h> // For strdup

// Enum for the type of AST node
typedef enum {
    AST_NUMBER,
    AST_VARIABLE,
    AST_BINARY,
    AST_CALL,
    AST_PROTOTYPE,
    AST_FUNCTION,
    AST_PROGRAM // Represents a sequence of top-level expressions/statements
} ASTNodeType;

// Forward declarations of structs
typedef struct ExprAST ExprAST;
typedef struct NumberExprAST NumberExprAST;
typedef struct VariableExprAST VariableExprAST;
typedef struct BinaryExprAST BinaryExprAST;
typedef struct CallExprAST CallExprAST;
typedef struct PrototypeAST PrototypeAST;
typedef struct FunctionAST FunctionAST;
typedef struct ProgramAST ProgramAST; // New: Program AST node

// Base struct for all expression nodes.
struct ExprAST {
    ASTNodeType type;
};

// Struct for numeric literals like "1.0".
struct NumberExprAST {
    ASTNodeType type; // Should be AST_NUMBER
    double val;
};

// Struct for referencing a variable, like "a".
struct VariableExprAST {
    ASTNodeType type; // Should be AST_VARIABLE
    char* name;
};

// Struct for a binary operator.
struct BinaryExprAST {
    ASTNodeType type; // Should be AST_BINARY
    char op;
    ExprAST* lhs;
    ExprAST* rhs;
};

// Struct for function calls.
struct CallExprAST {
    ASTNodeType type; // Should be AST_CALL
    char* callee;
    ExprAST** args; // Array of arguments
    unsigned int num_args; // Number of arguments
};

// This struct represents the "prototype" for a function, which captures its name,
// and its argument names (thus implicitly the number of arguments the function
// takes).
struct PrototypeAST {
    ASTNodeType type; // Should be AST_PROTOTYPE
    char* name;
    char** args; // Array of argument names
    unsigned int num_args; // Number of arguments
};

// This struct represents a function definition itself.
struct FunctionAST {
    ASTNodeType type; // Should be AST_FUNCTION
    PrototypeAST* proto;
    ExprAST* body;
};

// New: Struct for a program (sequence of top-level expressions/statements)
struct ProgramAST {
    ASTNodeType type; // Should be AST_PROGRAM
    ExprAST** expressions; // Array of top-level expressions/statements
    unsigned int num_expressions;
};

// Constructor-like functions
NumberExprAST* create_NumberExprAST(double val);
VariableExprAST* create_VariableExprAST(const char* name);
BinaryExprAST* create_BinaryExprAST(char op, ExprAST* lhs, ExprAST* rhs);
CallExprAST* create_CallExprAST(const char* callee, ExprAST** args, unsigned int num_args);
PrototypeAST* create_PrototypeAST(const char* name, char** args, unsigned int num_args);
FunctionAST* create_FunctionAST(PrototypeAST* proto, ExprAST* body);
ProgramAST* create_ProgramAST(ExprAST** expressions, unsigned int num_expressions); // New constructor

// Destructor-like functions
void destroy_ExprAST(ExprAST* expr);
void destroy_NumberExprAST(NumberExprAST* expr);
void destroy_VariableExprAST(VariableExprAST* expr);
void destroy_BinaryExprAST(BinaryExprAST* expr);
void destroy_CallExprAST(CallExprAST* expr);
void destroy_PrototypeAST(PrototypeAST* proto);
void destroy_FunctionAST(FunctionAST* func);
void destroy_ProgramAST(ProgramAST* program); // New destructor

void print_ast(ExprAST* ast, int indent);

#endif // AST_H