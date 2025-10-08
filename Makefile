AS = nasm
ASMSRC = ./src/boot.asm
OUT = ./out/floppy.img
CC = gcc
CFLAGS = -march=i386 -m32 -fno-pic -fno-stack-protector -ffreestanding -mgeneral-regs-only -c
OBJECTS = ./out/main.o ./out/vga.o ./out/time.o ./out/interrupt.o ./out/isr.o ./out/pic.o ./out/kbd.o

all: build ./out/image.bin
	dd if=/dev/zero of=$(OUT) bs=512 count=2880
	mkfs.fat -F 12 $(OUT)
	dd if=./out/image.bin of=$(OUT) bs=512 seek=0

./out/boot.bin: ./src/boot.asm
	$(AS) -f bin -o $@ $<

./out/image.bin: ./out/boot.bin ./out/kernel.bin
	cat $^ > $@

./out/kernel.bin: $(OBJECTS)
	ld -melf_i386 -Ttext 0x1000 -e main -o $@ $^ --oformat binary

./out/main.o: ./src/main.c
	$(CC) $(CFLAGS) $^ -o $@

./out/vga.o: ./src/vga.c
	$(CC) $(CFLAGS) $^ -o $@

./out/time.o: ./src/time.c
	$(CC) $(CFLAGS) $^ -o $@

./out/interrupt.o: ./src/interrupt.c
	$(CC) $(CFLAGS) $^ -o $@

./out/pic.o: ./src/pic.c
	$(CC) $(CFLAGS) $^ -o $@

./out/kbd.o: ./src/kbd.c
	$(CC) $(CFLAGS) $^ -o $@

./out/isr.o: ./src/isr.asm
	$(AS) -felf32 -o $@ $^

clean:
	rm -rf out

build:
	if [ ! -d "./out" ]; then mkdir out; fi

.PHONY: clean all build
