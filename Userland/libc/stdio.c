#include <stdio.h>
#include <syscalls.h>
#include <string.h>
#include <stdlib.h>

void putchar(char c) {
    sys_putchar(c);
}

char getchar(void) {
    return sys_get_char();
}

void puts(const char *s) {
    while (*s) {
        putchar(*s++);
    }
    putchar('\n');
}

static void print_str(const char *s) {
    while (*s) {
        putchar(*s++);
    }
}

static void print_num(int n, int base) {
    char buf[32];
    itoa(n, buf, base);
    print_str(buf);
}

void printf(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);

    while (*fmt) {
        if (*fmt == '%') {
            fmt++;
            switch (*fmt) {
                case 'd':
                    print_num(va_arg(args, int), 10);
                    break;
                case 'x':
                    print_num(va_arg(args, int), 16);
                    break;
                case 's':
                    print_str(va_arg(args, char *));
                    break;
                case 'c':
                    putchar((char)va_arg(args, int));
                    break;
                case '%':
                    putchar('%');
                    break;
            }
        } else {
            putchar(*fmt);
        }
        fmt++;
    }

    va_end(args);
}
