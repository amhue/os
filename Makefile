AS = nasm
ASMSRC = ./src/boot.asm
OUT = ./out/image.img
CC = i386-elf-gcc
LD = i386-elf-ld
CFLAGS = -march=i386 -m32 -fno-pic -fno-stack-protector -ffreestanding -mgeneral-regs-only -c
OBJECTS = ./out/main.o ./out/vga.o ./out/time.o ./out/interrupt.o ./out/isr.o ./out/pic.o ./out/kbd.o
LDFLAGS = -melf_i386 -T linker.ld --oformat binary

all: build ./out/image.bin
	dd if=/dev/zero of=$(OUT) bs=512 count=2880
	mkfs.fat -F 12 $(OUT)
	dd if=$(word 2,$^) of=$(OUT) bs=512 seek=0

./out/boot.bin: ./src/boot.asm
	$(AS) -f bin -o $@ $<

./out/image.bin: ./out/boot.bin ./out/kernel.bin
	cat $^ > $@

./out/kernel.bin: $(OBJECTS) linker.ld
	$(LD) $(LDFLAGS) -o $@ $(OBJECTS)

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
