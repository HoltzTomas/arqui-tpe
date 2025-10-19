#include <string.h>

int strlen(const char *s) {
    int len = 0;
    while (s[len])
        len++;
    return len;
}

int strcmp(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(unsigned char *)s1 - *(unsigned char *)s2;
}

void strcpy(char *dest, const char *src) {
    while (*src) {
        *dest++ = *src++;
    }
    *dest = '\0';
}

void strcat(char *dest, const char *src) {
    while (*dest)
        dest++;
    while (*src) {
        *dest++ = *src++;
    }
    *dest = '\0';
}
