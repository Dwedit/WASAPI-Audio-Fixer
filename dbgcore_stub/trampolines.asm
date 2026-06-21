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

MiniDumpReadDumpStream_stub PROC
asm_wait_init
jmp [original_funcs + 0 * PTR_SIZE]
MiniDumpReadDumpStream_stub ENDP

MiniDumpWriteDump_stub PROC
asm_wait_init
jmp [original_funcs + 1 * PTR_SIZE]
MiniDumpWriteDump_stub ENDP

_TEXT ENDS
END
