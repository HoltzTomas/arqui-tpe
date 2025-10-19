#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <stdint.h>

#define SHIFT_L 0x2A
#define SHIFT_R 0x36
#define CAPS_LOCK 0x3A
#define CTRL_L 0x1D
#define BACKSPACE 0x0E
#define ENTER 0x1C

void keyboard_handler(void);
char keyboard_read_char(void);
char keyboard_read_char_nonblocking(void);
int keyboard_has_input(void);

#endif
