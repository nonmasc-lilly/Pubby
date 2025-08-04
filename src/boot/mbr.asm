use16

include "boot.inc"

org 0x7C00

; first things first set segregs and load the rest of this sector into 0x00:0x600
cli
xor ax, ax
mov es, ax
mov ds, ax
mov ss, ax
mov sp, 0x7C00

mov si, at_600h
mov di, 0x0600
mov cx, 0x200 - (at_600h - 0x7C00)
rep movsb

jmp far 0x00:0x0600

at_600h:
org 0x0600

sti
mov byte [drive], dl
; Get the correct partition
mov si, part_one - sizeof.Partition
mov cx, 5 ; we want to move one past part_four in the case that it fails
next_part:
    add si, sizeof.Partition
    test byte [si], 0x80
    loopz next_part
; si = active part
cmp word [si], 0xAA55
mov ax, no_part.string
je error ; on error

push si
; read bootsector from partition
mov ax, 0x0201
mov dl, byte [drive]
mov dh, byte [si+(PARTITION.start_chs)]
mov cx, word [si+(PARTITION.start_chs+1)]
mov bx, 0x7C00
int 0x13
mov ax, no_read.string
jc error

pop si
mov dl, byte [drive]
jmp far 0x00:0x7C00

halt:
    hlt
    jmp halt

error: ; ax = string
    mov si, ax
    call print
    jmp halt

print: ; (si = string)
    lodsw
    mov cx, ax
    mov ah, 0x0E
    .loop:
        lodsb
        int 0x10
    loop .loop
    ret

strdef no_part.string, "No active partition!"
strdef no_read.string, "Could not read drive!"
drive db 0x00

display "MBR code size: "
display_n ($-$$) + (at_600h-0x7C00), 4
display "h", 0x0D, 0x0A

times 0x1B8 - ($-$$) - (at_600h - 0x7C00) db 0x00
dd ?
dw 0x0000
;                    ATTR  S_H   S_CS    TYPE  E_H   E_CS    LBA         LENGTH
part_one   Partition 0x80, 0x00, 0x0002, 0x00, 0x08, 0x000A, 0x00000001, 0x00000200 ; YOU MUST CHANGE THE MAKEFILE IF YOU ALTER THIS ISTFG
part_two   Partition 0x00, 0x00, 0x0000, 0x00, 0x00, 0x0000, 0x00000000, 0x00000000
part_three Partition 0x00, 0x00, 0x0000, 0x00, 0x00, 0x0000, 0x00000000, 0x00000000
part_four  Partition 0x00, 0x00, 0x0000, 0x00, 0x00, 0x0000, 0x00000000, 0x00000000
dw 0xAA55
