include ../Makefile.inc

MODULE=shell.bin
SOURCES=$(wildcard [^_]*.c)

all: $(MODULE)

$(MODULE): $(SOURCES)
	$(GCC) $(GCCFLAGS) -I../include -T shellModule.ld _loader.c $(SOURCES) -L../ -l:libc.a -l:libsys.a -o ../$(MODULE)

clean:
	rm -f *.o

.PHONY: all clean
