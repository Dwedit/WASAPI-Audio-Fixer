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

DllCanUnloadNow_stub PROC
asm_wait_init
jmp [original_funcs + 0 * PTR_SIZE]
DllCanUnloadNow_stub ENDP

DllGetActivationFactory_stub PROC
asm_wait_init
jmp [original_funcs + 1 * PTR_SIZE]
DllGetActivationFactory_stub ENDP

DllGetClassObject_stub PROC
asm_wait_init
jmp [original_funcs + 2 * PTR_SIZE]
DllGetClassObject_stub ENDP

DllRegisterServer_stub PROC
asm_wait_init
jmp [original_funcs + 3 * PTR_SIZE]
DllRegisterServer_stub ENDP

DllUnregisterServer_stub PROC
asm_wait_init
jmp [original_funcs + 4 * PTR_SIZE]
DllUnregisterServer_stub ENDP

_TEXT ENDS
END
