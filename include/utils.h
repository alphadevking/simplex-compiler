// include/utils.h
#ifndef UTILS_H
#define UTILS_H

#include <stdlib.h> // For size_t
#include <string.h> // For strlen, memcpy

// Helper to duplicate strings safely
char* safe_strdup(const char* s);

#endif // UTILS_H