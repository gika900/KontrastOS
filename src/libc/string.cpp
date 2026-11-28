#include "string.h"
size_t strlen(const char* str) { size_t l=0; while(str[l]) l++; return l; }
void* memset(void* dest, int val, size_t len) { unsigned char* p=(unsigned char*)dest; for(size_t i=0;i<len;i++) p[i]=(unsigned char)val; return dest; }
void* memcpy(void* dest, const void* src, size_t len) { unsigned char* d=(unsigned char*)dest; const unsigned char* s=(const unsigned char*)src; for(size_t i=0;i<len;i++) d[i]=s[i]; return dest; }
int strcmp(const char* a, const char* b) { while(*a && *a==*b){a++;b++;} return (unsigned char)*a - (unsigned char)*b; }
