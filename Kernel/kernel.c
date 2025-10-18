#include <stdint.h>
#include <string.h>
#include <lib.h>
#include <moduleLoader.h>
#include <naiveConsole.h>
#include <videoDriver.h>
#include <fonts.h>
#include <idtLoader.h>
#include <interrupts.h>
#include <syscallDispatcher.h>
#include <time.h>

extern uint8_t text;
extern uint8_t rodata;
extern uint8_t data;
extern uint8_t bss;
extern uint8_t endOfKernelBinary;
extern uint8_t endOfKernel;

static const uint64_t PageSize = 0x1000;

static void * const sampleCodeModuleAddress = (void*)0x400000;
static void * const sampleDataModuleAddress = (void*)0x500000;

typedef int (*EntryPoint)();


void clearBSS(void * bssAddress, uint64_t bssSize)
{
	memset(bssAddress, 0, bssSize);
}

void * getStackBase()
{
	return (void*)(
		(uint64_t)&endOfKernel
		+ PageSize * 8				//The size of the stack itself, 32KiB
		- sizeof(uint64_t)			//Begin at the top of the stack
	);
}

void * initializeKernelBinary()
{
	char buffer[10];

	ncPrint("[x64BareBones]");
	ncNewline();

	ncPrint("CPU Vendor:");
	ncPrint(cpuVendor(buffer));
	ncNewline();

	ncPrint("[Loading modules]");
	ncNewline();
	void * moduleAddresses[] = {
		sampleCodeModuleAddress,
		sampleDataModuleAddress
	};

	loadModules(&endOfKernelBinary, moduleAddresses);
	ncPrint("[Done]");
	ncNewline();
	ncNewline();

	ncPrint("[Initializing kernel's binary]");
	ncNewline();

	clearBSS(&bss, &endOfKernel - &bss);

	ncPrint("  text: 0x");
	ncPrintHex((uint64_t)&text);
	ncNewline();
	ncPrint("  rodata: 0x");
	ncPrintHex((uint64_t)&rodata);
	ncNewline();
	ncPrint("  data: 0x");
	ncPrintHex((uint64_t)&data);
	ncNewline();
	ncPrint("  bss: 0x");
	ncPrintHex((uint64_t)&bss);
	ncNewline();

	ncPrint("[Done]");
	ncNewline();
	ncNewline();
	return getStackBase();
}

int main()
{
	load_idt();

	clear();

	print("Hello World from x64BareBones!\n");
	print("Phase 2: Bitmap Font System - WORKING!\n");
	newLine();

	print("Testing text rendering:\n");
	print("  - Regular text\n");
	print("  - Numbers: 0123456789\n");
	print("  - Special chars: !@#$%^&*()\n");
	newLine();

	print("Testing color output:\n");
	setTextColor(0x00FF0000); // Red
	print("  RED TEXT\n");
	setTextColor(0x0000FF00); // Green
	print("  GREEN TEXT\n");
	setTextColor(0x000000FF); // Blue
	print("  BLUE TEXT\n");
	setTextColor(0x00FFFFFF); // White
	print("  WHITE TEXT\n");
	newLine();

	print("Testing number printing:\n");
	print("  Decimal: ");
	printDec(12345);
	newLine();
	print("  Hexadecimal: ");
	printHex(0xABCD);
	newLine();
	print("  Binary: ");
	printBin(0b11010101);
	newLine();
	newLine();

	print("Video driver info:\n");
	print("  Resolution: ");
	printDec(getWindowWidth());
	print("x");
	printDec(getWindowHeight());
	newLine();
	newLine();

	print("Phase 3: IDT and Interrupts - COMPLETE!\n");
	print("Phase 4: Keyboard Driver - COMPLETE!\n");
	print("Phase 5: Syscall Interface - COMPLETE!\n");
	print("Phase 6: Time & RTC Driver - COMPLETE!\n");
	newLine();

	print("=== SYSCALL TESTING SUITE ===\n");
	newLine();

	print("Test 1: Screen Dimensions\n");
	print("  Width: ");
	printDec(sys_get_screen_width());
	print(" px\n");
	print("  Height: ");
	printDec(sys_get_screen_height());
	print(" px\n");
	newLine();

	print("Test 2: Video Syscalls\n");
	print("  Drawing red rectangle at (50, 50)...\n");
	sys_draw_rect(0x00FF0000, 100, 50, 50, 50);
	print("  Drawing blue pixel at (200, 100)...\n");
	sys_put_pixel(0x000000FF, 200, 100);
	print("  Done!\n");
	newLine();

	print("Test 3: Font Syscalls\n");
	print("  Original size (2): This is size 2\n");
	sys_set_font_size(3);
	print("  Enlarged (3): BIG TEXT\n");
	sys_set_font_size(1);
	print("  Small (1): tiny text\n");
	sys_set_font_size(2);
	print("  Back to normal (2)\n");
	newLine();

	print("Test 4: Color Syscalls\n");
	sys_set_text_color(0x00FF0000);
	print("  RED ");
	sys_set_text_color(0x0000FF00);
	print("GREEN ");
	sys_set_text_color(0x000000FF);
	print("BLUE\n");
	sys_set_text_color(0x00FFFFFF);
	newLine();

	print("Test 5: I/O Syscalls\n");
	print("  Testing sys_putchar: ");
	sys_putchar('H');
	sys_putchar('i');
	sys_putchar('!');
	sys_putchar('\n');
	newLine();

	print("Test 6: Time & RTC\n");
	print("  Current time: ");
	printDec(get_hours());
	print(":");
	if (get_minutes() < 10) print("0");
	printDec(get_minutes());
	print(":");
	if (get_seconds() < 10) print("0");
	printDec(get_seconds());
	newLine();

	uint64_t ticks_before = get_ticks();
	print("  Ticks: ");
	printDec(ticks_before);
	newLine();

	print("  Sleeping 1 second...\n");
	sleep_ms(1000);

	uint64_t ticks_after = get_ticks();
	print("  Ticks after sleep: ");
	printDec(ticks_after);
	print(" (difference: ");
	printDec(ticks_after - ticks_before);
	print(" ticks, should be ~18)\n");
	newLine();

	print("Test 7: Read Syscall\n");
	print("  Type something and press Enter:\n");
	print("  > ");
	char buffer[64];
	int bytes_read = sys_read(0, buffer, 64);
	print("  You typed ");
	printDec(bytes_read);
	print(" characters: ");
	sys_write(1, buffer, bytes_read);
	newLine();

	print("\n=== ALL SYSCALLS TESTED ===\n");
	print("System ready. Halting...\n");

	while(1) {
		_hlt();
	}

	return 0;
}
