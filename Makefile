AS = nasm
ASMSRC = ./src/boot.asm
OUT = ./out/floppy.img
CC = gcc

all: build ./out/image.bin
	dd if=/dev/zero of=$(OUT) bs=512 count=2880
	mkfs.fat -F 12 $(OUT)
	dd if=./out/image.bin of=$(OUT) bs=512 seek=0

./out/boot.bin: ./src/boot.asm
	$(AS) -f bin -o $@ $<

./out/image.bin: ./out/boot.bin ./out/kernel.bin
	cat $^ > $@

./out/kernel.bin: ./out/main.o ./out/vga.o ./out/time.o ./out./out/interrupt.o
	ld -melf_i386 -Ttext 0x1000 -e main -o $@ $^ --oformat binary

./out/main.o: ./src/main.c
	$(CC) -march=i386 -m32 -fno-pic -fno-stack-protector -ffreestanding -c $^ -o $@

./out/vga.o: ./src/vga.c
	$(CC) -march=i386 -m32 -fno-pic -fno-stack-protector -ffreestanding -c $^ -o $@

./out/time.o: ./src/time.c
	$(CC) -march=i386 -m32 -fno-pic -fno-stack-protector -ffreestanding -c $^ -o $@

./out/interrupt.o: ./src/interrupt.c
	$(CC) -march=i386 -m32 -fno-pic -fno-stack-protector -ffreestanding -c $^ -o $@

./out/isr.o: ./src/isr.asm
	$(AS) 

clean:
	rm -rf out

build:
	if [ ! -d "./out" ]; then mkdir out; fi

.PHONY: clean all build
