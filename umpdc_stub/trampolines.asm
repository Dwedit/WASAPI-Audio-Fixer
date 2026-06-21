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

PdcAcquireRwLockExclusive_stub PROC
asm_wait_init
jmp [original_funcs + 0 * PTR_SIZE]
PdcAcquireRwLockExclusive_stub ENDP

PdcActivationClientActivityRequest_stub PROC
asm_wait_init
jmp [original_funcs + 1 * PTR_SIZE]
PdcActivationClientActivityRequest_stub ENDP

PdcActivationClientRegister_stub PROC
asm_wait_init
jmp [original_funcs + 2 * PTR_SIZE]
PdcActivationClientRegister_stub ENDP

PdcActivationClientUnregister_stub PROC
asm_wait_init
jmp [original_funcs + 3 * PTR_SIZE]
PdcActivationClientUnregister_stub ENDP

PdcAllocate_stub PROC
asm_wait_init
jmp [original_funcs + 4 * PTR_SIZE]
PdcAllocate_stub ENDP

PdcFree_stub PROC
asm_wait_init
jmp [original_funcs + 5 * PTR_SIZE]
PdcFree_stub ENDP

PdcNotificationClientAcknowledge_stub PROC
asm_wait_init
jmp [original_funcs + 6 * PTR_SIZE]
PdcNotificationClientAcknowledge_stub ENDP

PdcNotificationClientRegister_stub PROC
asm_wait_init
jmp [original_funcs + 7 * PTR_SIZE]
PdcNotificationClientRegister_stub ENDP

PdcNotificationClientUnregister_stub PROC
asm_wait_init
jmp [original_funcs + 8 * PTR_SIZE]
PdcNotificationClientUnregister_stub ENDP

PdcPortClose_stub PROC
asm_wait_init
jmp [original_funcs + 9 * PTR_SIZE]
PdcPortClose_stub ENDP

PdcPortOpen_stub PROC
asm_wait_init
jmp [original_funcs + 10 * PTR_SIZE]
PdcPortOpen_stub ENDP

PdcPortSendMessage_stub PROC
asm_wait_init
jmp [original_funcs + 11 * PTR_SIZE]
PdcPortSendMessage_stub ENDP

PdcPortSendMessageSynchronously_stub PROC
asm_wait_init
jmp [original_funcs + 12 * PTR_SIZE]
PdcPortSendMessageSynchronously_stub ENDP

PdcPpmProfileClientRegister_stub PROC
asm_wait_init
jmp [original_funcs + 13 * PTR_SIZE]
PdcPpmProfileClientRegister_stub ENDP

PdcPpmProfileClientUnregister_stub PROC
asm_wait_init
jmp [original_funcs + 14 * PTR_SIZE]
PdcPpmProfileClientUnregister_stub ENDP

PdcPpmProfileDisable_stub PROC
asm_wait_init
jmp [original_funcs + 15 * PTR_SIZE]
PdcPpmProfileDisable_stub ENDP

PdcPpmProfileEnable_stub PROC
asm_wait_init
jmp [original_funcs + 16 * PTR_SIZE]
PdcPpmProfileEnable_stub ENDP

PdcReleaseRwLockExclusive_stub PROC
asm_wait_init
jmp [original_funcs + 17 * PTR_SIZE]
PdcReleaseRwLockExclusive_stub ENDP

PdcResiliencyClientAcknowledge_stub PROC
asm_wait_init
jmp [original_funcs + 18 * PTR_SIZE]
PdcResiliencyClientAcknowledge_stub ENDP

PdcResiliencyClientRegister_stub PROC
asm_wait_init
jmp [original_funcs + 19 * PTR_SIZE]
PdcResiliencyClientRegister_stub ENDP

PdcResiliencyClientUnregister_stub PROC
asm_wait_init
jmp [original_funcs + 20 * PTR_SIZE]
PdcResiliencyClientUnregister_stub ENDP

PdcRwLockInitialize_stub PROC
asm_wait_init
jmp [original_funcs + 21 * PTR_SIZE]
PdcRwLockInitialize_stub ENDP

PdcSignalClientPulse_stub PROC
asm_wait_init
jmp [original_funcs + 22 * PTR_SIZE]
PdcSignalClientPulse_stub ENDP

PdcSignalClientRegister_stub PROC
asm_wait_init
jmp [original_funcs + 23 * PTR_SIZE]
PdcSignalClientRegister_stub ENDP

PdcSignalClientSetActive_stub PROC
asm_wait_init
jmp [original_funcs + 24 * PTR_SIZE]
PdcSignalClientSetActive_stub ENDP

PdcSignalClientUnregister_stub PROC
asm_wait_init
jmp [original_funcs + 25 * PTR_SIZE]
PdcSignalClientUnregister_stub ENDP

PdcSleep_stub PROC
asm_wait_init
jmp [original_funcs + 26 * PTR_SIZE]
PdcSleep_stub ENDP

PdcTaskClientRegister_stub PROC
asm_wait_init
jmp [original_funcs + 27 * PTR_SIZE]
PdcTaskClientRegister_stub ENDP

PdcTaskClientRequest_stub PROC
asm_wait_init
jmp [original_funcs + 28 * PTR_SIZE]
PdcTaskClientRequest_stub ENDP

PdcTaskClientUnregister_stub PROC
asm_wait_init
jmp [original_funcs + 29 * PTR_SIZE]
PdcTaskClientUnregister_stub ENDP

Pdcv2ActivationClientActivate_stub PROC
asm_wait_init
jmp [original_funcs + 30 * PTR_SIZE]
Pdcv2ActivationClientActivate_stub ENDP

Pdcv2ActivationClientDeactivate_stub PROC
asm_wait_init
jmp [original_funcs + 31 * PTR_SIZE]
Pdcv2ActivationClientDeactivate_stub ENDP

Pdcv2ActivationClientRegister_stub PROC
asm_wait_init
jmp [original_funcs + 32 * PTR_SIZE]
Pdcv2ActivationClientRegister_stub ENDP

Pdcv2ActivationClientRenewActivation_stub PROC
asm_wait_init
jmp [original_funcs + 33 * PTR_SIZE]
Pdcv2ActivationClientRenewActivation_stub ENDP

Pdcv2ActivationClientSetBrokeredProcessId_stub PROC
asm_wait_init
jmp [original_funcs + 34 * PTR_SIZE]
Pdcv2ActivationClientSetBrokeredProcessId_stub ENDP

Pdcv2ActivationClientUnregister_stub PROC
asm_wait_init
jmp [original_funcs + 35 * PTR_SIZE]
Pdcv2ActivationClientUnregister_stub ENDP

SleepstudyHelperBlockerActiveDereference_stub PROC
asm_wait_init
jmp [original_funcs + 36 * PTR_SIZE]
SleepstudyHelperBlockerActiveDereference_stub ENDP

SleepstudyHelperBlockerActiveReference_stub PROC
asm_wait_init
jmp [original_funcs + 37 * PTR_SIZE]
SleepstudyHelperBlockerActiveReference_stub ENDP

SleepstudyHelperBuildBlocker_stub PROC
asm_wait_init
jmp [original_funcs + 38 * PTR_SIZE]
SleepstudyHelperBuildBlocker_stub ENDP

SleepstudyHelperCreateBlockerFromGuid_stub PROC
asm_wait_init
jmp [original_funcs + 39 * PTR_SIZE]
SleepstudyHelperCreateBlockerFromGuid_stub ENDP

SleepstudyHelperCreateLibrary_stub PROC
asm_wait_init
jmp [original_funcs + 40 * PTR_SIZE]
SleepstudyHelperCreateLibrary_stub ENDP

SleepstudyHelperDestroyBlocker_stub PROC
asm_wait_init
jmp [original_funcs + 41 * PTR_SIZE]
SleepstudyHelperDestroyBlocker_stub ENDP

SleepstudyHelperDestroyBlockerBuilder_stub PROC
asm_wait_init
jmp [original_funcs + 42 * PTR_SIZE]
SleepstudyHelperDestroyBlockerBuilder_stub ENDP

SleepstudyHelperDestroyLibrary_stub PROC
asm_wait_init
jmp [original_funcs + 43 * PTR_SIZE]
SleepstudyHelperDestroyLibrary_stub ENDP

SleepstudyHelperGetBlockerGuid_stub PROC
asm_wait_init
jmp [original_funcs + 44 * PTR_SIZE]
SleepstudyHelperGetBlockerGuid_stub ENDP

SleepstudyHelperSetBlockerFriendlyName_stub PROC
asm_wait_init
jmp [original_funcs + 45 * PTR_SIZE]
SleepstudyHelperSetBlockerFriendlyName_stub ENDP

SleepstudyHelperSetBlockerParentHandle_stub PROC
asm_wait_init
jmp [original_funcs + 46 * PTR_SIZE]
SleepstudyHelperSetBlockerParentHandle_stub ENDP

SleepstudyHelperSetBlockerVisible_stub PROC
asm_wait_init
jmp [original_funcs + 47 * PTR_SIZE]
SleepstudyHelperSetBlockerVisible_stub ENDP

_TEXT ENDS
END
