#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <system.h>
#include <syscalls.h>

#define BUFFER_SIZE 512

static char buffer[BUFFER_SIZE];
static int buf_len = 0;

static void * const tronModuleAddress = (void*)0x500000;

int cmd_help(void);
int cmd_clear(void);
int cmd_time(void);
int cmd_echo(void);
int cmd_divzero(void);
int cmd_invalidop(void);
int cmd_fontsize(void);
int cmd_tron(void);
int cmd_regs(void);

typedef struct {
    const char *name;
    int (*func)(void);
} Command;

Command commands[] = {
    {"help", cmd_help},
    {"clear", cmd_clear},
    {"time", cmd_time},
    {"echo", cmd_echo},
    {"divzero", cmd_divzero},
    {"invalidop", cmd_invalidop},
    {"fontsize", cmd_fontsize},
    {"tron", cmd_tron},
    {"regs", cmd_regs},
};

#define CMD_COUNT (sizeof(commands) / sizeof(Command))

static void parse_and_execute(void) {
    if (buf_len == 0)
        return;

    int i;
    for (i = 0; i < CMD_COUNT; i++) {
        int len = strlen(commands[i].name);
        int match = 1;

        for (int j = 0; j < len; j++) {
            if (buffer[j] != commands[i].name[j]) {
                match = 0;
                break;
            }
        }

        if (match && (buffer[len] == ' ' || buffer[len] == '\0')) {
            commands[i].func();
            return;
        }
    }

    printf("Unknown command: ");
    puts(buffer);
}

int main(void) {
    clear_screen();

    printf("Welcome to x64 Shell\n");
    printf("Type 'help' for available commands\n\n");

    while (1) {
        printf("$ ");

        buf_len = 0;
        char c;
        while ((c = getchar()) != '\n' && buf_len < BUFFER_SIZE - 1) {
            buffer[buf_len++] = c;
        }
        buffer[buf_len] = '\0';

        putchar('\n');
        parse_and_execute();
    }

    return 0;
}

int cmd_help(void) {
    printf("Available commands:\n");
    for (int i = 0; i < CMD_COUNT; i++) {
        printf("  %s\n", commands[i].name);
    }
    return 0;
}

int cmd_clear(void) {
    clear_screen();
    return 0;
}

int cmd_time(void) {
    uint64_t ticks = get_ticks();
    printf("System ticks: %d\n", (int)ticks);
    return 0;
}

int cmd_echo(void) {
    int start = 5;
    while (buffer[start] == ' ')
        start++;

    for (int i = start; i < buf_len; i++) {
        putchar(buffer[i]);
    }
    putchar('\n');
    return 0;
}

int cmd_divzero(void) {
    int x = 1;
    int y = 0;
    int z = x / y;
    printf("Result: %d\n", z);
    return 0;
}

int cmd_invalidop(void) {
    __asm__ volatile("ud2");
    return 0;
}

int cmd_fontsize(void) {
    int start = 9;
    while (buffer[start] == ' ')
        start++;

    if (buffer[start] >= '1' && buffer[start] <= '3') {
        uint8_t size = buffer[start] - '0';
        set_font_size(size);
        printf("Font size set to %d\n", size);
    } else {
        printf("Usage: fontsize [1-3]\n");
    }
    return 0;
}

int cmd_tron(void) {
    typedef int (*EntryPoint)();
    ((EntryPoint)tronModuleAddress)();
    clear_screen();
    return 0;
}

int cmd_regs(void) {
    uint64_t regs[18];
    int result = sys_get_regs(regs);

    if (!result) {
        printf("No exception snapshot available\n");
        return 0;
    }

    printf("Exception Register Snapshot:\n");
    printf("RAX: %x\n", (unsigned int)regs[0]);
    printf("RBX: %x\n", (unsigned int)regs[1]);
    printf("RCX: %x\n", (unsigned int)regs[2]);
    printf("RDX: %x\n", (unsigned int)regs[3]);
    printf("RSI: %x\n", (unsigned int)regs[4]);
    printf("RDI: %x\n", (unsigned int)regs[5]);
    printf("RBP: %x\n", (unsigned int)regs[6]);
    printf("RSP: %x\n", (unsigned int)regs[7]);
    printf("R8:  %x\n", (unsigned int)regs[8]);
    printf("R9:  %x\n", (unsigned int)regs[9]);
    printf("R10: %x\n", (unsigned int)regs[10]);
    printf("R11: %x\n", (unsigned int)regs[11]);
    printf("R12: %x\n", (unsigned int)regs[12]);
    printf("R13: %x\n", (unsigned int)regs[13]);
    printf("R14: %x\n", (unsigned int)regs[14]);
    printf("R15: %x\n", (unsigned int)regs[15]);
    printf("RIP: %x\n", (unsigned int)regs[16]);
    printf("RSP: %x\n", (unsigned int)regs[17]);

    return 0;
}
