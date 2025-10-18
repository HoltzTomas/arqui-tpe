#include <time.h>
#include <lib.h>
#include <interrupts.h>

static uint64_t tick_counter = 0;

static uint8_t bcd_to_binary(uint8_t bcd) {
    return ((bcd >> 4) * 10) + (bcd & 0x0F);
}

void timer_handler(void) {
    tick_counter++;
}

uint64_t get_ticks(void) {
    return tick_counter;
}

void sleep_ticks(uint64_t ticks) {
    uint64_t start = tick_counter;
    while (tick_counter < start + ticks) {
        _hlt();
    }
}

void sleep_ms(uint32_t ms) {
    uint64_t ticks = (ms * TICKS_PER_SECOND) / 1000;
    if (ticks == 0) ticks = 1;
    sleep_ticks(ticks);
}

uint8_t get_seconds(void) {
    return bcd_to_binary(getSecond());
}

uint8_t get_minutes(void) {
    return bcd_to_binary(getMinute());
}

uint8_t get_hours(void) {
    return bcd_to_binary(getHour());
}
