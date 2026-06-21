EXTERN initdone:DWORD

asm_wait_init MACRO
    LOCAL loop

    push REGA
    push REGD

loop:
    xor edx,edx
    xor eax,eax
    lock cmpxchg initdone,edx
    jnz short initialized
    pause
    jmp short loop

initialized:
    pop REGD
    pop REGA
ENDM

_TEXT SEGMENT

SystemFunction001_stub PROC
asm_wait_init
jmp [original_funcs + 0 * PTR_SIZE]
SystemFunction001_stub ENDP

SystemFunction002_stub PROC
asm_wait_init
jmp [original_funcs + 1 * PTR_SIZE]
SystemFunction002_stub ENDP

SystemFunction003_stub PROC
asm_wait_init
jmp [original_funcs + 2 * PTR_SIZE]
SystemFunction003_stub ENDP

SystemFunction004_stub PROC
asm_wait_init
jmp [original_funcs + 3 * PTR_SIZE]
SystemFunction004_stub ENDP

SystemFunction005_stub PROC
asm_wait_init
jmp [original_funcs + 4 * PTR_SIZE]
SystemFunction005_stub ENDP

SystemFunction028_stub PROC
asm_wait_init
jmp [original_funcs + 5 * PTR_SIZE]
SystemFunction028_stub ENDP

SystemFunction029_stub PROC
asm_wait_init
jmp [original_funcs + 6 * PTR_SIZE]
SystemFunction029_stub ENDP

SystemFunction034_stub PROC
asm_wait_init
jmp [original_funcs + 7 * PTR_SIZE]
SystemFunction034_stub ENDP

SystemFunction036_stub PROC
asm_wait_init
jmp [original_funcs + 8 * PTR_SIZE]
SystemFunction036_stub ENDP

SystemFunction040_stub PROC
asm_wait_init
jmp [original_funcs + 9 * PTR_SIZE]
SystemFunction040_stub ENDP

SystemFunction041_stub PROC
asm_wait_init
jmp [original_funcs + 10 * PTR_SIZE]
SystemFunction041_stub ENDP

_TEXT ENDS
END
