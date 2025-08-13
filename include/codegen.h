// include/codegen.h
#ifndef CODEGEN_H
#define CODEGEN_H

#include <stdlib.h> // For malloc, free
#include "parser.h" // Assuming parser.h defines necessary types for codegen

// Forward declaration of CodeGen struct
typedef struct CodeGen CodeGen;

struct CodeGen {
    Parser* parser;
};

// Function prototypes for CodeGen
CodeGen* codegen_create(Parser* parser);
void codegen_destroy(CodeGen* codegen);
void codegen_generate(CodeGen* codegen, ProgramAST* program_ast); // Main code generation function

#endif // CODEGEN_H