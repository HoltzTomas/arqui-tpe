#include <keyboard.h>
#include <lib.h>
#include <fonts.h>
#include <interrupts.h>

#define BUFFER_SIZE 256

static char buffer[BUFFER_SIZE];
static int head = 0;
static int tail = 0;

static struct {
    uint8_t shift;
    uint8_t caps;
    uint8_t ctrl;
} state = {0, 0, 0};

static const char scan_table[128][2] = {
    [0x1E] = {'a', 'A'}, [0x30] = {'b', 'B'}, [0x2E] = {'c', 'C'},
    [0x20] = {'d', 'D'}, [0x12] = {'e', 'E'}, [0x21] = {'f', 'F'},
    [0x22] = {'g', 'G'}, [0x23] = {'h', 'H'}, [0x17] = {'i', 'I'},
    [0x24] = {'j', 'J'}, [0x25] = {'k', 'K'}, [0x26] = {'l', 'L'},
    [0x32] = {'m', 'M'}, [0x31] = {'n', 'N'}, [0x18] = {'o', 'O'},
    [0x19] = {'p', 'P'}, [0x10] = {'q', 'Q'}, [0x13] = {'r', 'R'},
    [0x1F] = {'s', 'S'}, [0x14] = {'t', 'T'}, [0x16] = {'u', 'U'},
    [0x2F] = {'v', 'V'}, [0x11] = {'w', 'W'}, [0x2D] = {'x', 'X'},
    [0x15] = {'y', 'Y'}, [0x2C] = {'z', 'Z'},

    [0x02] = {'1', '!'}, [0x03] = {'2', '@'}, [0x04] = {'3', '#'},
    [0x05] = {'4', '$'}, [0x06] = {'5', '%'}, [0x07] = {'6', '^'},
    [0x08] = {'7', '&'}, [0x09] = {'8', '*'}, [0x0A] = {'9', '('},
    [0x0B] = {'0', ')'},

    [0x0C] = {'-', '_'}, [0x0D] = {'=', '+'},
    [0x1A] = {'[', '{'}, [0x1B] = {']', '}'},
    [0x27] = {';', ':'}, [0x28] = {'\'', '"'},
    [0x29] = {'`', '~'}, [0x2B] = {'\\', '|'},
    [0x33] = {',', '<'}, [0x34] = {'.', '>'},
    [0x35] = {'/', '?'},

    [0x39] = {' ', ' '},
    [0x1C] = {'\n', '\n'},
};

static void put_buffer(char c) {
    int next = (head + 1) % BUFFER_SIZE;
    if (next != tail) {
        buffer[head] = c;
        head = next;
    }
}

static char get_buffer_nowait() {
    if (head == tail) return 0;
    char c = buffer[tail];
    tail = (tail + 1) % BUFFER_SIZE;
    return c;
}

int keyboard_has_input() {
    return head != tail;
}

char keyboard_read_char() {
    while (!keyboard_has_input()) {
        _hlt();
    }
    return get_buffer_nowait();
}

char keyboard_read_char_nonblocking() {
    if (!keyboard_has_input()) {
        return 0;
    }
    return get_buffer_nowait();
}

static char convert_scan(uint8_t scan) {
    if (scan >= 128) return 0;

    int shift_idx = state.shift ? 1 : 0;
    char c = scan_table[scan][shift_idx];

    if (c >= 'a' && c <= 'z') {
        if (state.caps) c = c - 'a' + 'A';
    }

    return c;
}

void keyboard_handler() {
    uint8_t scan = readKeyboardPort();

    if (scan & 0x80) {
        scan &= 0x7F;
        if (scan == SHIFT_L || scan == SHIFT_R) state.shift = 0;
        if (scan == CTRL_L) state.ctrl = 0;
        return;
    }

    if (scan == SHIFT_L || scan == SHIFT_R) {
        state.shift = 1;
        return;
    }
    if (scan == CTRL_L) {
        state.ctrl = 1;
        return;
    }
    if (scan == CAPS_LOCK) {
        state.caps = !state.caps;
        return;
    }

    if (scan == BACKSPACE) {
        if (head != tail) {
            head = (head - 1 + BUFFER_SIZE) % BUFFER_SIZE;
            clearPreviousCharacter();
        }
        return;
    }

    char c = convert_scan(scan);
    if (c) {
        put_buffer(c);
        putChar(c);
    }
}
