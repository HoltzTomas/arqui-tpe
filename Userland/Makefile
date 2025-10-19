include Makefile.inc

all: libc libsys shell tron

libc:
	cd libc; make all

libsys:
	cd libsys; make all

shell:
	cd Shell; make

tron:
	cd Tron; make

clean:
	cd libc; make clean
	cd libsys; make clean
	cd Shell; make clean
	cd Tron; make clean
	rm -rf *.bin *.a

.PHONY: libc libsys shell tron all clean
