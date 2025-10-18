#ifndef _SYSCALL_DISPATCHER_H_
#define _SYSCALL_DISPATCHER_H_

#include <stdint.h>

typedef struct {
    int64_t r15;
	int64_t r14;
	int64_t r13;
	int64_t r12;
	int64_t r11;
	int64_t r10;
	int64_t r9;
	int64_t r8;
	int64_t rsi;
	int64_t rdi;
	int64_t rbp;
	int64_t rdx;
	int64_t rcx;
	int64_t rbx;
	int64_t rax;
} Registers;

int32_t syscallDispatcher(Registers * registers);

int32_t sys_read(int32_t fd, char * buf, int32_t count);
int32_t sys_write(int32_t fd, char * buf, int32_t count);
int32_t sys_putchar(char c);

int32_t sys_draw_rect(uint32_t color, uint32_t width, uint32_t height, uint32_t x, uint32_t y);
int32_t sys_put_pixel(uint32_t color, uint32_t x, uint32_t y);
int32_t sys_get_screen_width(void);
int32_t sys_get_screen_height(void);

int32_t sys_set_font_size(uint8_t size);
int32_t sys_set_text_color(uint32_t color);

int32_t sys_get_ticks(void);
int32_t sys_sleep(uint32_t ms);

int32_t sys_clear_screen(void);
int32_t sys_get_character_without_display(void);

#endif
