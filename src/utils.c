// src/utils.c
#include "utils.h"
#include <stdlib.h> // For malloc, free
#include <string.h> // For strlen, memcpy
#include <stdio.h> // For perror

// Helper to duplicate strings safely
char* safe_strdup(const char* s) {
    if (s == NULL) return NULL;
    size_t len = strlen(s);
    char* p = (char*)malloc(len + 1);
    if (p) {
        memcpy(p, s, len);
        p[len] = '\0';
    } else {
        perror("Failed to allocate memory for string duplication");
    }
    return p;
}