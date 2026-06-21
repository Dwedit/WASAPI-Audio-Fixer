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

GetFileVersionInfoA_stub PROC
asm_wait_init
jmp [original_funcs + 0 * PTR_SIZE]
GetFileVersionInfoA_stub ENDP

GetFileVersionInfoByHandle_stub PROC
asm_wait_init
jmp [original_funcs + 1 * PTR_SIZE]
GetFileVersionInfoByHandle_stub ENDP

GetFileVersionInfoExA_stub PROC
asm_wait_init
jmp [original_funcs + 2 * PTR_SIZE]
GetFileVersionInfoExA_stub ENDP

GetFileVersionInfoExW_stub PROC
asm_wait_init
jmp [original_funcs + 3 * PTR_SIZE]
GetFileVersionInfoExW_stub ENDP

GetFileVersionInfoSizeA_stub PROC
asm_wait_init
jmp [original_funcs + 4 * PTR_SIZE]
GetFileVersionInfoSizeA_stub ENDP

GetFileVersionInfoSizeExA_stub PROC
asm_wait_init
jmp [original_funcs + 5 * PTR_SIZE]
GetFileVersionInfoSizeExA_stub ENDP

GetFileVersionInfoSizeExW_stub PROC
asm_wait_init
jmp [original_funcs + 6 * PTR_SIZE]
GetFileVersionInfoSizeExW_stub ENDP

GetFileVersionInfoSizeW_stub PROC
asm_wait_init
jmp [original_funcs + 7 * PTR_SIZE]
GetFileVersionInfoSizeW_stub ENDP

GetFileVersionInfoW_stub PROC
asm_wait_init
jmp [original_funcs + 8 * PTR_SIZE]
GetFileVersionInfoW_stub ENDP

VerFindFileA_stub PROC
asm_wait_init
jmp [original_funcs + 9 * PTR_SIZE]
VerFindFileA_stub ENDP

VerFindFileW_stub PROC
asm_wait_init
jmp [original_funcs + 10 * PTR_SIZE]
VerFindFileW_stub ENDP

VerInstallFileA_stub PROC
asm_wait_init
jmp [original_funcs + 11 * PTR_SIZE]
VerInstallFileA_stub ENDP

VerInstallFileW_stub PROC
asm_wait_init
jmp [original_funcs + 12 * PTR_SIZE]
VerInstallFileW_stub ENDP

VerLanguageNameA_stub PROC
asm_wait_init
jmp [original_funcs + 13 * PTR_SIZE]
VerLanguageNameA_stub ENDP

VerLanguageNameW_stub PROC
asm_wait_init
jmp [original_funcs + 14 * PTR_SIZE]
VerLanguageNameW_stub ENDP

VerQueryValueA_stub PROC
asm_wait_init
jmp [original_funcs + 15 * PTR_SIZE]
VerQueryValueA_stub ENDP

VerQueryValueW_stub PROC
asm_wait_init
jmp [original_funcs + 16 * PTR_SIZE]
VerQueryValueW_stub ENDP

_TEXT ENDS
END
