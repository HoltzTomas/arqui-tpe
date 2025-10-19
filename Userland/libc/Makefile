include ../Makefile.inc

LIB=libc.a
SOURCES=$(wildcard *.c)
OBJECTS=$(SOURCES:.c=.o)

all: $(LIB)

$(LIB): $(OBJECTS)
	$(AR) rcs ../$@ $^

%.o: %.c
	$(GCC) $(GCCFLAGS) -I../include -c $< -o $@

clean:
	rm -f *.o ../$(LIB)

.PHONY: all clean
