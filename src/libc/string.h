#pragma once
#include <stddef.h>
size_t strlen(const char* str);
void* memset(void* dest, int val, size_t len);
void* memcpy(void* dest, const void* src, size_t len);
int strcmp(const char* a, const char* b);
