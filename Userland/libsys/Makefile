include ../Makefile.inc

LIB=libsys.a
SOURCES_C=$(wildcard *.c)
SOURCES_ASM=$(wildcard *.asm)
OBJECTS_C=$(SOURCES_C:.c=.o)
OBJECTS_ASM=$(SOURCES_ASM:.asm=.o)

all: $(LIB)

$(LIB): $(OBJECTS_C) $(OBJECTS_ASM)
	$(AR) rcs ../$@ $^

%.o: %.c
	$(GCC) $(GCCFLAGS) -I../include -c $< -o $@

%.o: %.asm
	$(ASM) $(ASMFLAGS) $< -o $@

clean:
	rm -f *.o ../$(LIB)

.PHONY: all clean
