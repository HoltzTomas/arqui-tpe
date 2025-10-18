#ifndef TIME_H
#define TIME_H

#include <stdint.h>

#define TICKS_PER_SECOND 18

void timer_handler(void);
uint64_t get_ticks(void);
void sleep_ticks(uint64_t ticks);
void sleep_ms(uint32_t ms);

uint8_t get_seconds(void);
uint8_t get_minutes(void);
uint8_t get_hours(void);

#endif
