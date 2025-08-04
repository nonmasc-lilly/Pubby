use16

include "boot.inc"

org 0x7C00

jmp _entry

error:
    mov si, ax
    call print
halt:
    hlt
    jmp halt
print: ; si = string
    lodsw
    mov cx, ax
    mov ah, 0x0E
    .loop:
        lodsb
        int 0x10
    loop .loop
    ret

; printn: ; al = number
;     mov ah, 0x0E
;     mov dl, al
;     mov cl, 0x08
;     .loop:
;         mov al, dl
;         and al, 1
;         add al, 0x30
;         int 0x10
;         shr dl, 1
;     loop .loop
;     ret

drive db 0x00
partition dw ?
strdef no_upper_half.string, "Could not load upper half of bootloader!"
strdef no_fs.string, "Could not load ext2 superblock!"
strdef no_sig.string, "Ext2 signature not found!"
strdef no_group_table.string, "Could not load block group descriptor table!"

_entry:
    mov byte [drive], dl
    mov word [partition], si
    
    ; load the second half of this program
    mov ax, 0x0201
    mov dh, byte [si+PARTITION.start_chs]
    mov cx, word [si+PARTITION.start_chs + 1]
    inc cx ; if cl = 63 then i guess i get to go fuck myself :P
    mov bx, 0x7E00
    int 0x13
    mov ax, no_upper_half.string
    jc error
    
    ; load the superblock at 8000h-8400h
    ; dl is pre-set
    mov ax, 0x0202 ; superblock is 2 sectors large
    mov dl, byte [drive]
    mov dh, byte [si+PARTITION.start_chs]
    mov cx, word [si+PARTITION.start_chs + 1]
    add cl, 2 ; if cl = 62 then i guess i get to go fuck myself :P
    mov bx, 0x8000 ; es = 0
    int 0x13
    mov ax, no_fs.string
    jc error
    
    cmp word [0x8000 + EXT_SUPERBLOCK.signature], 0xEF53
    mov ax, no_sig.string
    jne error ; si set from prior error
    
    ; load in the first block of the group descriptor table
    mov ax, 0x0202
    mov cl, byte [0x8000 + EXT_SUPERBLOCK.block_size]
    cmp cl, 0x6
    ja .hopeless_lol
        mov al, 0x02
        shl ax, cl
    .hopeless_lol: ; we cannot load a block that big x3
    mov dl, byte [drive]
    mov dh, byte [si+PARTITION.start_chs]
    mov cx, word [si+PARTITION.start_chs + 1]
    add cl, 4 ; the first sector after the superblock
    mov bx, 0x8400
    int 0x13
    mov ax, no_group_table.string
    jc error
    
    ; Now that we have the superblock we should look for the kernel file [/pubby]
    ; [/] is inode 2, which puts it in blockgroup 0 with a local inode index of 1
    
    ; simply to be compliant (i.e inodes per group = 1) we will do this properly :L
    xor eax, eax
    mov eax, (EXT2_ROOT_INODE - 1)
    div dword [0x8000 + EXT_SUPERBLOCK.group_inode_number]
    mov ebx, eax
    ; ebx = blockgroup, edx = local inode index
    
    ; (ebx * 0x20) + 0x8400 = BGDT
    mov cl, 5               ; * 0x20
    shr ebx, cl
    mov ebx, dword [ebx + 0x8400] ; ebx = block id of inode table

    mov cl, byte [0x8000+EXT_SUPERBLOCK.block_size]
    inc cl
    shl ebx, cl
    
    jmp ._continue

display "Bootloader size: "
display_n $-$$, 4
display "h", 0x0D, 0x0A

times 0x1FE-($-$$) db 0x00
dw 0xAA55
._continue:
    jmp halt
