section .multiboot_header
align 8
header_start:
    dd 0xe85250d6
    dd 0
    dd header_end - header_start
    dd 0x100000000 - (0xe85250d6 + 0 + (header_end - header_start))
    ; framebuffer tag - type 5, size 24 (20 + 4 padding)
    dw 5
    dw 0
    dd 24
    dd 1024
    dd 768
    dd 32
    dd 0
    ; end tag
    dw 0
    dw 0
    dd 8
header_end:
section .bss
align 16
stack_bottom:
    resb 32768
stack_top:
section .text
global _start
extern kernel_main
_start:
    cli
    mov esp, stack_top
    push ebx
    push eax
    call kernel_main
    cli
.hang:
    hlt
    jmp .hang
