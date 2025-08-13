# Simplex Compiler

This project implements a simple compiler for the Simplex language.

## Project Folder Layout

```
simplex-compiler/
│
├── CMakeLists.txt
├── src/
│   ├── main.c
│   ├── lexer.c
│   ├── parser.c
│   ├── codegen.c
│   ├── ast.c
│
├── include/
│   ├── lexer.h
│   ├── parser.h
│   ├── codegen.h
│   ├── ast.h
│   ├── tokens.h
│
├── tests/
│   ├── test1.spx
│   ├── test2.spx
│
└── build/   # created by CMake when building
```

## Building & Running in VS Code

1.  **Install VS Code extensions**:
    *   `CMake Tools`
    *   `C/C++` (Microsoft)

2.  **First-time build**:

    ```bash
    cd simplex-compiler
    cmake -S . -B build -G "Ninja" # Or "Visual Studio 16 2019" for MSVC
    cmake --build build
    ```

3.  **Run a test**:

    ```bash
    ./build/simplex.exe tests/test1.spx
