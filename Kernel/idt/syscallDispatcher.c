#include <syscallDispatcher.h>
#include <fonts.h>
#include <stddef.h>
#include <keyboard.h>
#include <videoDriver.h>
#include <time.h>
#include <interrupts.h>

int32_t syscallDispatcher(Registers * regs) {
	int32_t syscall_num = regs->rax;

	switch (syscall_num) {
		case 0x01: return sys_read(regs->rdi, (char *) regs->rsi, regs->rdx);
		case 0x02: return sys_write(regs->rdi, (char *) regs->rsi, regs->rdx);
		case 0x03: return sys_putchar((char) regs->rdi);

		case 0x10: return sys_draw_rect(regs->rdi, regs->rsi, regs->rdx, regs->rcx, regs->r8);
		case 0x11: return sys_put_pixel(regs->rdi, regs->rsi, regs->rdx);
		case 0x12: return sys_get_screen_width();
		case 0x13: return sys_get_screen_height();

		case 0x20: return sys_set_font_size((uint8_t) regs->rdi);
		case 0x21: return sys_set_text_color(regs->rdi);

		case 0x30: return sys_get_ticks();
		case 0x31: return sys_sleep(regs->rdi);

		case 0x40: return sys_clear_screen();
		case 0x41: return sys_get_character_without_display();
		case 0x42: return keyboard_read_char_nonblocking();
		case 0x43: return get_exception_snapshot((uint64_t *) regs->rdi);

		default: return -1;
	}
}

int32_t sys_write(int32_t fd, char * buf, int32_t count) {
	if (fd != 1) return -1;

	for (int i = 0; i < count; i++) {
		putChar(buf[i]);
	}

	return count;
}

int32_t sys_clear_screen(void) {
	clear();
	return 0;
}

int32_t sys_get_character_without_display(void) {
	return keyboard_read_char();
}

int32_t sys_read(int32_t fd, char * buf, int32_t count) {
	if (fd != 0) return -1;

	for (int i = 0; i < count; i++) {
		char c = keyboard_read_char();
		buf[i] = c;
		if (c == '\n') {
			return i + 1;
		}
	}
	return count;
}

int32_t sys_putchar(char c) {
	putChar(c);
	return 0;
}

int32_t sys_draw_rect(uint32_t color, uint32_t width, uint32_t height, uint32_t x, uint32_t y) {
	drawRectangle(color, width, height, x, y);
	return 0;
}

int32_t sys_put_pixel(uint32_t color, uint32_t x, uint32_t y) {
	putPixel(color, x, y);
	return 0;
}

int32_t sys_get_screen_width(void) {
	return getWindowWidth();
}

int32_t sys_get_screen_height(void) {
	return getWindowHeight();
}

int32_t sys_set_font_size(uint8_t size) {
	return setFontSize(size);
}

int32_t sys_set_text_color(uint32_t color) {
	setTextColor(color);
	return 0;
}

int32_t sys_get_ticks(void) {
	return get_ticks();
}

int32_t sys_sleep(uint32_t ms) {
	sleep_ms(ms);
	return 0;
}
