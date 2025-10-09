;; Author: Aritra Mondal
;; File: boot.asm
;; Copyright: 2025

[org 0x7c00]                    ; align bootloader to start at 0x7c00
[bits 16]
    jmp start

;; Print using BIOS 0x10 interrupt
print_str:
    pusha
.l1:
    cmp al, 0
    je .eq
    mov ah, 0xe
    mov al, [bx]
    int 0x10
    inc bx
    jmp .l1

.eq:
    mov al, 8
    int 0x10
    popa
    ret

print_hex:
    pusha

    push bx
    mov bx, hex
    call print_str
    pop bx

    mov dx, bx
    mov si, 0xf000
    mov cx, 4
.l2:
    mov di, dx
    and di, si
    shr di, 12
    mov ax, di

    cmp ax, 10
    jl .dec
    jmp .ch

.dec:
    add ax, '0'
    jmp .display

.ch:
    add ax, 'A' - 10

.display:
    mov ah, 0xe
    int 0x10

    shl dx, 4
    loop .l2

    popa
    ret

disk_load:
    pusha
    push cx

    mov ah, 0x2                 ; read disk
    mov al, ch                  ; no. of sectors to read
    mov cl, 0x4                 ; sector number to read from
    mov ch, 0x0                 ; cylinder number
    mov dh, 0                   ; drive number

    int 0x13
    jc .disk_error

    pop cx
    ; push bx

    ; xor bx, bx
    ; mov bl, al
    ; call print_hex
    ; mov bl, ch
    ; call print_hex

    ; pop bx
    cmp al, ch                  ; al stores number of sectors read
    jne .disk_error
    popa
    ret

.disk_error:
    mov bx, [disk_error_msg]
    call print_str
    jmp $

;; Protected mode setup for GDT

gdt:
gdt_null: dq 0

;; code segment
gdt_code:
    dw 0xffff                   ; limit
    dw 0x0                      ; base 16 - 31
    db 0x0                      ; base 32 - 29
    db 0b10011011               ; access byte
    db 0b11001111               ; flags, limit
    db 0x0                      ; base

;; data segment
gdt_data:
    dw 0xffff                   ; limit
    dw 0x0                      ; base 16 - 31
    db 0x0                      ; base 32 - 29
    db 0b10010111               ; access byte
    db 0b11001111               ; flags, limit
    db 0x0                      ; base

gdt_end:

gdtr:
    dw gdt_end - gdt - 1
    dd gdt

    CODE_SEG equ gdt_code - gdt
    DATA_SEG equ gdt_data - gdt

start:
.init_stack:
    mov bp, 0x8000              ; Use stack operations
    mov sp, bp

    mov bx, str
    call print_str
    mov bx, 0x1000
    mov ch, 20
    call disk_load
    mov bx, [0x1000]            ; load disk at 0x1000 for loading kernel main
    call print_hex

;; load GDT and disable interrupts
    cli
    lgdt [gdtr]
    mov eax, cr0
    or eax, 1
    mov cr0, eax
    jmp CODE_SEG:init32

[bits 32]

;; print string on vga display
print_str32:
    pusha

    mov edx, 0xb8000            ; vram start
.l3:
    mov al, [ebx]
    mov ah, 0x0f

    cmp al, 0
    je .eq32

    mov [edx], ax
    inc ebx
    add edx, 2
    jmp .l3

.eq32:
    popa
    ret

;; Start protected mode
init32:
    mov ax, DATA_SEG
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov fs, ax
    mov gs, ax

    mov ebp, 0x90000            ; Update the stack pointer
    mov esp, ebp

    mov ebx, load32
    call print_str32            ; Print protected mode confirmation
    call 0x1000                 ; Load kernel main at 0x1000

    jmp $

str: db "Booting OS...", 13, 10, 0
load32: db "Entered 32 bit protected mode", 0
disk_error_msg: db "Could not read from disk!", 13, 10, 0
hex: db "0x", 0

    times 510 - ($ - $$) db 0
    db 0x55, 0xaa
    times 256 dw 0x2375
    times 256 dw 0x6643
