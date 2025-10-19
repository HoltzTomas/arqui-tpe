#include <system.h>
#include <syscalls.h>

void clear_screen(void) {
    sys_clear_screen();
}

void set_font_size(uint8_t size) {
    sys_set_font_size(size);
}

void set_text_color(uint32_t color) {
    sys_set_text_color(color);
}

uint64_t get_ticks(void) {
    return sys_get_ticks();
}

void sleep_ms(uint32_t ms) {
    sys_sleep(ms);
}

int read_input(char *buf, int count) {
    return sys_read(0, buf, count);
}
