#include <fonts.h>
#include <interrupts.h>
#include <stdint.h>
#include <keyboard.h>

static const char * reg_names[18] = {
	"RAX", "RBX", "RCX", "RDX", "RBP", "RDI", "RSI", "R8", "R9", "R10", "R11", "R12", "R13", "R14", "R15", "RSP", "RIP", "RFLAGS"
};

static uint64_t last_exception_regs[18];
static int has_exception_snapshot = 0;

int get_exception_snapshot(uint64_t * dest) {
	if (!has_exception_snapshot) return 0;

	for (int i = 0; i < 18; i++) {
		dest[i] = last_exception_regs[i];
	}
	return 1;
}

static void save_snapshot(uint64_t * regs) {
	for (int i = 0; i < 18; i++) {
		last_exception_regs[i] = regs[i];
	}
	has_exception_snapshot = 1;
}

static void displayExceptionInfo(int exceptionNum, uint64_t * regs) {
	print("EXCEPTION #");
	printDec(exceptionNum);
	print(" OCCURRED\n\n");

	print("Register dump:\n");
	for (int i = 0; i < 18; i++) {
		print("  ");
		print(reg_names[i]);
		print(" = 0x");
		printHex(regs[i]);
		newLine();
	}

	newLine();
	print("[Press 'r' to return to shell]\n");
}

static void waitForKey(char key) {
	char c;
	picMasterMask(KEYBOARD_PIC_MASTER);
	picSlaveMask(NO_INTERRUPTS);

	while (1) {
		c = keyboard_read_char();
		if (c == key) break;
	}

	picMasterMask(KEYBOARD_PIC_MASTER & TIMER_PIC_MASTER);
	picSlaveMask(NO_INTERRUPTS);
}

void exceptionDispatcher(int exception, uint64_t * registers) {
	save_snapshot(registers);

	clear();

	if (exception == 0) {
		setTextColor(0x00FF3333);
		print("=== DIVIDE BY ZERO ERROR ===\n");
	} else if (exception == 6) {
		setTextColor(0x00FFAA00);
		print("=== INVALID OPCODE ERROR ===\n");
	} else {
		setTextColor(0x00FF0000);
		print("=== UNKNOWN EXCEPTION ===\n");
	}

	newLine();
	displayExceptionInfo(exception, registers);

	waitForKey('r');
	setTextColor(0x00FFFFFF);
	clear();
}
