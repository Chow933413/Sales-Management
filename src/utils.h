#ifndef UTILS_H
#define UTILS_H

#include <stddef.h> // For size_t

// Returns 1 if success or 0 on EOF (Ctrl+D / Ctrl+Z) or error
int get_input(const char *prompt, char *buffer, size_t size);

void get_today_date(char *buffer, size_t size);

#endif
