[bits 32]
global _start
extern kernel_init
_start:
    ; xchg bx, bx
    call kernel_init
    jmp $