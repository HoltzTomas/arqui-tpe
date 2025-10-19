#ifndef SYSCALLS_H
#define SYSCALLS_H

#include <stdint.h>

int32_t sys_read(uint32_t fd, char *buf, uint32_t count);
int32_t sys_write(uint32_t fd, const char *buf, uint32_t count);
int32_t sys_putchar(char c);
int32_t sys_draw_rect(uint32_t color, uint32_t width, uint32_t x, uint32_t y, uint32_t height);
int32_t sys_put_pixel(uint32_t color, uint32_t x, uint32_t y);
int32_t sys_get_screen_width(void);
int32_t sys_get_screen_height(void);
int32_t sys_set_font_size(uint8_t size);
int32_t sys_set_text_color(uint32_t color);
uint64_t sys_get_ticks(void);
int32_t sys_sleep(uint32_t ms);
int32_t sys_clear_screen(void);
char sys_get_char(void);
char sys_get_char_nonblocking(void);
int sys_get_regs(uint64_t *regs);

#endif
