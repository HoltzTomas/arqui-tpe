#ifndef LIB_H
#define LIB_H

#include <stdint.h>

void * memset(void * destination, int32_t character, uint64_t length);
void * memcpy(void * destination, const void * source, uint64_t length);

char *cpuVendor(char *result);

uint8_t readKeyboardPort(void);

uint8_t getSecond(void);
uint8_t getMinute(void);
uint8_t getHour(void);

#endif