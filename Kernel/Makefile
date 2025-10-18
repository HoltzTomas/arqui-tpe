include Makefile.inc

KERNEL=kernel.bin
SOURCES=$(wildcard *.c ./drivers/*.c ./idt/*.c)
SOURCES_ASM=$(wildcard asm/*.asm)
HOT_OBJECTS=fonts.o  # Compiled with -O3 for performance (hot path functions)
OBJECTS=$(SOURCES:.c=.o)
OBJECTS_ASM=$(SOURCES_ASM:.asm=.o)
LOADERSRC=loader.asm

LOADEROBJECT=$(LOADERSRC:.asm=.o)
STATICLIBS=

all: $(KERNEL)

$(KERNEL): $(LOADEROBJECT) $(OBJECTS) $(STATICLIBS) $(OBJECTS_ASM)
	$(LD) $(LDFLAGS) -T kernel.ld -o $(KERNEL) $(LOADEROBJECT) $(OBJECTS) $(OBJECTS_ASM) $(STATICLIBS)

# Hot path objects compiled with -O3 optimization
$(HOT_OBJECTS): %.o: %.c
	$(GCC) -O3 $(GCCFLAGS) -I./include -c $< -o $@

# Regular objects compiled with standard flags (static pattern rule)
$(filter-out $(HOT_OBJECTS),$(OBJECTS)): %.o: %.c
	$(GCC) $(GCCFLAGS) -I./include -c $< -o $@

# Assembly objects (static pattern rule)
$(OBJECTS_ASM): %.o: %.asm
	$(ASM) $(ASMFLAGS) $< -o $@

$(LOADEROBJECT):
	$(ASM) $(ASMFLAGS) $(LOADERSRC) -o $(LOADEROBJECT)

clean:
	rm -rf */*.o *.o *.bin

.PHONY: all clean

debug:
	@echo "SOURCES: $(SOURCES)"
	@echo "OBJECTS: $(OBJECTS)"
	@echo "HOT_OBJECTS: $(HOT_OBJECTS)"
	@echo "FILTER: $(filter-out $(HOT_OBJECTS),$(OBJECTS))"
