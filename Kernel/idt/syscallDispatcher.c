#include <syscallDispatcher.h>
#include <fonts.h>
#include <stddef.h>
#include <keyboard.h>

int32_t syscallDispatcher(Registers * regs) {
	int32_t syscall_num = regs->rax;

	if (syscall_num == 4) {
		return sys_write(regs->rdi, (char *) regs->rsi, regs->rdx);
	} else if (syscall_num == 0x8000000A) {
		return sys_clear_screen();
	}

	return -1;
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
