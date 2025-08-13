// main.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lexer.h"
#include "parser.h"
#include "codegen.h"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    const char* filepath = argv[1];
    printf("Compiling %s\n", filepath);

    // Read file content
    FILE* file = fopen(filepath, "rb"); // Open in binary mode for consistent behavior
    if (!file) {
        fprintf(stderr, "Error: Could not open file %s\n", filepath);
        return 1;
    }

    // Determine file size
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    // Allocate memory for file content
    char* file_content = (char*)malloc(file_size + 1);
    if (!file_content) {
        perror("Error: Failed to allocate memory for file content");
        fclose(file);
        return 1;
    }

    // Read file into buffer
    size_t bytes_read = fread(file_content, 1, file_size, file);
    if (bytes_read != file_size) {
        perror("Error: Failed to read entire file");
        free(file_content);
        fclose(file);
        return 1;
    }
    file_content[file_size] = '\0'; // Null-terminate the string

    fclose(file); // Close the file

    // Lexical Analysis
    printf("Starting Lexical Analysis...\n");
    Lexer* logging_lexer = lexer_create(file_content); // Create a separate lexer for logging
    if (!logging_lexer) {
        fprintf(stderr, "Logging Lexer creation failed.\n");
        free(file_content);
        return 1;
    }
    printf("Tokens generated:\n");
    Token token;
    do {
        token = lexer_get_next_token(logging_lexer);
        printf("  Token Type: %s", get_token_type_string(token.type));
        if (token.type == IDENTIFIER) {
            printf(", Identifier: %s", token.identifier_str);
        } else if (token.type == NUMBER) {
            printf(", Value: %.2f", token.numeric_val);
        }
        printf("\n");
        if (token.type == IDENTIFIER && token.identifier_str) {
             free(token.identifier_str);
        }
    } while (token.type != EOF_TOKEN);
    lexer_destroy(logging_lexer); // Destroy the logging lexer

    printf("Lexical Analysis Passed.\n");

    // Create the actual lexer for parsing
    Lexer* lexer = lexer_create(file_content);
    if (!lexer) {
        fprintf(stderr, "Lexer creation failed for parsing.\n");
        free(file_content);
        return 1;
    }

    // Parsing
    printf("Starting Parsing...\n");
    Parser* parser = parser_create(lexer);
    if (!parser) {
        fprintf(stderr, "Parser creation failed.\n");
        lexer_destroy(lexer);
        return 1;
    }
    ProgramAST* program_ast = (ProgramAST*)parse_program(parser); // Cast to ProgramAST*
    if (program_ast) {
        printf("Parsing Passed. AST created successfully.\n");
        printf("AST Structure:\n");
        print_ast((ExprAST*)program_ast, 0); // Print the AST
    } else {
        // The parser's internal error messages should now provide more detail
        fprintf(stderr, "Parsing Failed. Could not create AST.\n");
        parser_destroy(parser);
        lexer_destroy(lexer);
        return 1;
    }

    // Code Generation
    printf("Starting Code Generation...\n");
    CodeGen* codegen = codegen_create(parser);
    if (!codegen) {
        fprintf(stderr, "CodeGen creation failed.\n");
        destroy_ProgramAST(program_ast); // Clean up AST
        parser_destroy(parser);
        lexer_destroy(lexer);
        return 1;
    }

    // Code Generation (iterate through statements in ProgramAST)
    printf("Starting Code Generation...\n");
    // Call the main code generation function with the entire program AST
    codegen_generate(codegen, program_ast);

    printf("Compilation Passed.\n");

    // Clean up
    codegen_destroy(codegen);
    destroy_ProgramAST(program_ast); // Clean up AST
    parser_destroy(parser);
    lexer_destroy(lexer);

    return 0;
}
