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

CheckSignatureInFile_stub PROC
asm_wait_init
jmp [original_funcs + 0 * PTR_SIZE]
CheckSignatureInFile_stub ENDP

CryptAcquireContextA_stub PROC
asm_wait_init
jmp [original_funcs + 1 * PTR_SIZE]
CryptAcquireContextA_stub ENDP

CryptAcquireContextW_stub PROC
asm_wait_init
jmp [original_funcs + 2 * PTR_SIZE]
CryptAcquireContextW_stub ENDP

CryptContextAddRef_stub PROC
asm_wait_init
jmp [original_funcs + 3 * PTR_SIZE]
CryptContextAddRef_stub ENDP

CryptCreateHash_stub PROC
asm_wait_init
jmp [original_funcs + 4 * PTR_SIZE]
CryptCreateHash_stub ENDP

CryptDecrypt_stub PROC
asm_wait_init
jmp [original_funcs + 5 * PTR_SIZE]
CryptDecrypt_stub ENDP

CryptDeriveKey_stub PROC
asm_wait_init
jmp [original_funcs + 6 * PTR_SIZE]
CryptDeriveKey_stub ENDP

CryptDestroyHash_stub PROC
asm_wait_init
jmp [original_funcs + 7 * PTR_SIZE]
CryptDestroyHash_stub ENDP

CryptDestroyKey_stub PROC
asm_wait_init
jmp [original_funcs + 8 * PTR_SIZE]
CryptDestroyKey_stub ENDP

CryptDuplicateHash_stub PROC
asm_wait_init
jmp [original_funcs + 9 * PTR_SIZE]
CryptDuplicateHash_stub ENDP

CryptDuplicateKey_stub PROC
asm_wait_init
jmp [original_funcs + 10 * PTR_SIZE]
CryptDuplicateKey_stub ENDP

CryptEncrypt_stub PROC
asm_wait_init
jmp [original_funcs + 11 * PTR_SIZE]
CryptEncrypt_stub ENDP

CryptEnumProviderTypesA_stub PROC
asm_wait_init
jmp [original_funcs + 12 * PTR_SIZE]
CryptEnumProviderTypesA_stub ENDP

CryptEnumProviderTypesW_stub PROC
asm_wait_init
jmp [original_funcs + 13 * PTR_SIZE]
CryptEnumProviderTypesW_stub ENDP

CryptEnumProvidersA_stub PROC
asm_wait_init
jmp [original_funcs + 14 * PTR_SIZE]
CryptEnumProvidersA_stub ENDP

CryptEnumProvidersW_stub PROC
asm_wait_init
jmp [original_funcs + 15 * PTR_SIZE]
CryptEnumProvidersW_stub ENDP

CryptExportKey_stub PROC
asm_wait_init
jmp [original_funcs + 16 * PTR_SIZE]
CryptExportKey_stub ENDP

CryptGenKey_stub PROC
asm_wait_init
jmp [original_funcs + 17 * PTR_SIZE]
CryptGenKey_stub ENDP

CryptGenRandom_stub PROC
asm_wait_init
jmp [original_funcs + 18 * PTR_SIZE]
CryptGenRandom_stub ENDP

CryptGetDefaultProviderA_stub PROC
asm_wait_init
jmp [original_funcs + 19 * PTR_SIZE]
CryptGetDefaultProviderA_stub ENDP

CryptGetDefaultProviderW_stub PROC
asm_wait_init
jmp [original_funcs + 20 * PTR_SIZE]
CryptGetDefaultProviderW_stub ENDP

CryptGetHashParam_stub PROC
asm_wait_init
jmp [original_funcs + 21 * PTR_SIZE]
CryptGetHashParam_stub ENDP

CryptGetKeyParam_stub PROC
asm_wait_init
jmp [original_funcs + 22 * PTR_SIZE]
CryptGetKeyParam_stub ENDP

CryptGetProvParam_stub PROC
asm_wait_init
jmp [original_funcs + 23 * PTR_SIZE]
CryptGetProvParam_stub ENDP

CryptGetUserKey_stub PROC
asm_wait_init
jmp [original_funcs + 24 * PTR_SIZE]
CryptGetUserKey_stub ENDP

CryptHashData_stub PROC
asm_wait_init
jmp [original_funcs + 25 * PTR_SIZE]
CryptHashData_stub ENDP

CryptHashSessionKey_stub PROC
asm_wait_init
jmp [original_funcs + 26 * PTR_SIZE]
CryptHashSessionKey_stub ENDP

CryptImportKey_stub PROC
asm_wait_init
jmp [original_funcs + 27 * PTR_SIZE]
CryptImportKey_stub ENDP

CryptReleaseContext_stub PROC
asm_wait_init
jmp [original_funcs + 28 * PTR_SIZE]
CryptReleaseContext_stub ENDP

CryptSetHashParam_stub PROC
asm_wait_init
jmp [original_funcs + 29 * PTR_SIZE]
CryptSetHashParam_stub ENDP

CryptSetKeyParam_stub PROC
asm_wait_init
jmp [original_funcs + 30 * PTR_SIZE]
CryptSetKeyParam_stub ENDP

CryptSetProvParam_stub PROC
asm_wait_init
jmp [original_funcs + 31 * PTR_SIZE]
CryptSetProvParam_stub ENDP

CryptSetProviderA_stub PROC
asm_wait_init
jmp [original_funcs + 32 * PTR_SIZE]
CryptSetProviderA_stub ENDP

CryptSetProviderExA_stub PROC
asm_wait_init
jmp [original_funcs + 33 * PTR_SIZE]
CryptSetProviderExA_stub ENDP

CryptSetProviderExW_stub PROC
asm_wait_init
jmp [original_funcs + 34 * PTR_SIZE]
CryptSetProviderExW_stub ENDP

CryptSetProviderW_stub PROC
asm_wait_init
jmp [original_funcs + 35 * PTR_SIZE]
CryptSetProviderW_stub ENDP

CryptSignHashA_stub PROC
asm_wait_init
jmp [original_funcs + 36 * PTR_SIZE]
CryptSignHashA_stub ENDP

CryptSignHashW_stub PROC
asm_wait_init
jmp [original_funcs + 37 * PTR_SIZE]
CryptSignHashW_stub ENDP

CryptVerifySignatureA_stub PROC
asm_wait_init
jmp [original_funcs + 38 * PTR_SIZE]
CryptVerifySignatureA_stub ENDP

CryptVerifySignatureW_stub PROC
asm_wait_init
jmp [original_funcs + 39 * PTR_SIZE]
CryptVerifySignatureW_stub ENDP

SystemFunction006_stub PROC
asm_wait_init
jmp [original_funcs + 40 * PTR_SIZE]
SystemFunction006_stub ENDP

SystemFunction007_stub PROC
asm_wait_init
jmp [original_funcs + 41 * PTR_SIZE]
SystemFunction007_stub ENDP

SystemFunction008_stub PROC
asm_wait_init
jmp [original_funcs + 42 * PTR_SIZE]
SystemFunction008_stub ENDP

SystemFunction009_stub PROC
asm_wait_init
jmp [original_funcs + 43 * PTR_SIZE]
SystemFunction009_stub ENDP

SystemFunction010_stub PROC
asm_wait_init
jmp [original_funcs + 44 * PTR_SIZE]
SystemFunction010_stub ENDP

SystemFunction011_stub PROC
asm_wait_init
jmp [original_funcs + 45 * PTR_SIZE]
SystemFunction011_stub ENDP

SystemFunction012_stub PROC
asm_wait_init
jmp [original_funcs + 46 * PTR_SIZE]
SystemFunction012_stub ENDP

SystemFunction013_stub PROC
asm_wait_init
jmp [original_funcs + 47 * PTR_SIZE]
SystemFunction013_stub ENDP

SystemFunction014_stub PROC
asm_wait_init
jmp [original_funcs + 48 * PTR_SIZE]
SystemFunction014_stub ENDP

SystemFunction015_stub PROC
asm_wait_init
jmp [original_funcs + 49 * PTR_SIZE]
SystemFunction015_stub ENDP

SystemFunction016_stub PROC
asm_wait_init
jmp [original_funcs + 50 * PTR_SIZE]
SystemFunction016_stub ENDP

SystemFunction018_stub PROC
asm_wait_init
jmp [original_funcs + 51 * PTR_SIZE]
SystemFunction018_stub ENDP

SystemFunction020_stub PROC
asm_wait_init
jmp [original_funcs + 52 * PTR_SIZE]
SystemFunction020_stub ENDP

SystemFunction021_stub PROC
asm_wait_init
jmp [original_funcs + 53 * PTR_SIZE]
SystemFunction021_stub ENDP

SystemFunction022_stub PROC
asm_wait_init
jmp [original_funcs + 54 * PTR_SIZE]
SystemFunction022_stub ENDP

SystemFunction023_stub PROC
asm_wait_init
jmp [original_funcs + 55 * PTR_SIZE]
SystemFunction023_stub ENDP

SystemFunction024_stub PROC
asm_wait_init
jmp [original_funcs + 56 * PTR_SIZE]
SystemFunction024_stub ENDP

SystemFunction025_stub PROC
asm_wait_init
jmp [original_funcs + 57 * PTR_SIZE]
SystemFunction025_stub ENDP

SystemFunction026_stub PROC
asm_wait_init
jmp [original_funcs + 58 * PTR_SIZE]
SystemFunction026_stub ENDP

SystemFunction027_stub PROC
asm_wait_init
jmp [original_funcs + 59 * PTR_SIZE]
SystemFunction027_stub ENDP

SystemFunction030_stub PROC
asm_wait_init
jmp [original_funcs + 60 * PTR_SIZE]
SystemFunction030_stub ENDP

SystemFunction031_stub PROC
asm_wait_init
jmp [original_funcs + 61 * PTR_SIZE]
SystemFunction031_stub ENDP

SystemFunction032_stub PROC
asm_wait_init
jmp [original_funcs + 62 * PTR_SIZE]
SystemFunction032_stub ENDP

SystemFunction033_stub PROC
asm_wait_init
jmp [original_funcs + 63 * PTR_SIZE]
SystemFunction033_stub ENDP

SystemFunction035_stub PROC
asm_wait_init
jmp [original_funcs + 64 * PTR_SIZE]
SystemFunction035_stub ENDP

_TEXT ENDS
END
