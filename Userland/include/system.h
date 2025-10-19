#ifndef SYSTEM_H
#define SYSTEM_H

#include <stdint.h>

void clear_screen(void);
void set_font_size(uint8_t size);
void set_text_color(uint32_t color);
uint64_t get_ticks(void);
void sleep_ms(uint32_t ms);
int read_input(char *buf, int count);

#endif
