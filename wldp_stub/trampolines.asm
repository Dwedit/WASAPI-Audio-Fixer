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

WldpAddDeveloperCertificateForDynamicCodeTrust_stub PROC
asm_wait_init
jmp [original_funcs + 0 * PTR_SIZE]
WldpAddDeveloperCertificateForDynamicCodeTrust_stub ENDP

WldpCheckDeviceEncryptionNotStarted_stub PROC
asm_wait_init
jmp [original_funcs + 1 * PTR_SIZE]
WldpCheckDeviceEncryptionNotStarted_stub ENDP

WldpCheckRetailConfiguration_stub PROC
asm_wait_init
jmp [original_funcs + 2 * PTR_SIZE]
WldpCheckRetailConfiguration_stub ENDP

WldpCheckSecurityWatermarkState_stub PROC
asm_wait_init
jmp [original_funcs + 3 * PTR_SIZE]
WldpCheckSecurityWatermarkState_stub ENDP

WldpCheckWcosDeviceEncryptionSecure_stub PROC
asm_wait_init
jmp [original_funcs + 4 * PTR_SIZE]
WldpCheckWcosDeviceEncryptionSecure_stub ENDP

WldpDisableDeveloperMode_stub PROC
asm_wait_init
jmp [original_funcs + 5 * PTR_SIZE]
WldpDisableDeveloperMode_stub ENDP

WldpEnableDeveloperMode_stub PROC
asm_wait_init
jmp [original_funcs + 6 * PTR_SIZE]
WldpEnableDeveloperMode_stub ENDP

WldpGetLockdownPolicy_stub PROC
asm_wait_init
jmp [original_funcs + 7 * PTR_SIZE]
WldpGetLockdownPolicy_stub ENDP

WldpIsAllowedEntryPoint_stub PROC
asm_wait_init
jmp [original_funcs + 8 * PTR_SIZE]
WldpIsAllowedEntryPoint_stub ENDP

WldpIsAppApprovedByPolicy_stub PROC
asm_wait_init
jmp [original_funcs + 9 * PTR_SIZE]
WldpIsAppApprovedByPolicy_stub ENDP

WldpIsClassInApprovedList_stub PROC
asm_wait_init
jmp [original_funcs + 10 * PTR_SIZE]
WldpIsClassInApprovedList_stub ENDP

WldpIsDebugAllowed_stub PROC
asm_wait_init
jmp [original_funcs + 11 * PTR_SIZE]
WldpIsDebugAllowed_stub ENDP

WldpIsDynamicCodePolicyEnabled_stub PROC
asm_wait_init
jmp [original_funcs + 12 * PTR_SIZE]
WldpIsDynamicCodePolicyEnabled_stub ENDP

WldpQueryDynamicCodeTrust_stub PROC
asm_wait_init
jmp [original_funcs + 13 * PTR_SIZE]
WldpQueryDynamicCodeTrust_stub ENDP

WldpQuerySecurityPolicy_stub PROC
asm_wait_init
jmp [original_funcs + 14 * PTR_SIZE]
WldpQuerySecurityPolicy_stub ENDP

WldpQueryWindowsLockdownMode_stub PROC
asm_wait_init
jmp [original_funcs + 15 * PTR_SIZE]
WldpQueryWindowsLockdownMode_stub ENDP

WldpQueryWindowsLockdownRestriction_stub PROC
asm_wait_init
jmp [original_funcs + 16 * PTR_SIZE]
WldpQueryWindowsLockdownRestriction_stub ENDP

WldpResetSecurityWatermarkState_stub PROC
asm_wait_init
jmp [original_funcs + 17 * PTR_SIZE]
WldpResetSecurityWatermarkState_stub ENDP

WldpSetDynamicCodeTrust_stub PROC
asm_wait_init
jmp [original_funcs + 18 * PTR_SIZE]
WldpSetDynamicCodeTrust_stub ENDP

WldpSetDynamicCodeTrust2_stub PROC
asm_wait_init
jmp [original_funcs + 19 * PTR_SIZE]
WldpSetDynamicCodeTrust2_stub ENDP

WldpSetWindowsLockdownRestriction_stub PROC
asm_wait_init
jmp [original_funcs + 20 * PTR_SIZE]
WldpSetWindowsLockdownRestriction_stub ENDP

_TEXT ENDS
END
