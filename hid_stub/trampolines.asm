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

HidD_FlushQueue_stub PROC
asm_wait_init
jmp [original_funcs + 0 * PTR_SIZE]
HidD_FlushQueue_stub ENDP

HidD_FreePreparsedData_stub PROC
asm_wait_init
jmp [original_funcs + 1 * PTR_SIZE]
HidD_FreePreparsedData_stub ENDP

HidD_GetAttributes_stub PROC
asm_wait_init
jmp [original_funcs + 2 * PTR_SIZE]
HidD_GetAttributes_stub ENDP

HidD_GetConfiguration_stub PROC
asm_wait_init
jmp [original_funcs + 3 * PTR_SIZE]
HidD_GetConfiguration_stub ENDP

HidD_GetFeature_stub PROC
asm_wait_init
jmp [original_funcs + 4 * PTR_SIZE]
HidD_GetFeature_stub ENDP

HidD_GetHidGuid_stub PROC
asm_wait_init
jmp [original_funcs + 5 * PTR_SIZE]
HidD_GetHidGuid_stub ENDP

HidD_GetIndexedString_stub PROC
asm_wait_init
jmp [original_funcs + 6 * PTR_SIZE]
HidD_GetIndexedString_stub ENDP

HidD_GetInputReport_stub PROC
asm_wait_init
jmp [original_funcs + 7 * PTR_SIZE]
HidD_GetInputReport_stub ENDP

HidD_GetManufacturerString_stub PROC
asm_wait_init
jmp [original_funcs + 8 * PTR_SIZE]
HidD_GetManufacturerString_stub ENDP

HidD_GetMsGenreDescriptor_stub PROC
asm_wait_init
jmp [original_funcs + 9 * PTR_SIZE]
HidD_GetMsGenreDescriptor_stub ENDP

HidD_GetNumInputBuffers_stub PROC
asm_wait_init
jmp [original_funcs + 10 * PTR_SIZE]
HidD_GetNumInputBuffers_stub ENDP

HidD_GetPhysicalDescriptor_stub PROC
asm_wait_init
jmp [original_funcs + 11 * PTR_SIZE]
HidD_GetPhysicalDescriptor_stub ENDP

HidD_GetPreparsedData_stub PROC
asm_wait_init
jmp [original_funcs + 12 * PTR_SIZE]
HidD_GetPreparsedData_stub ENDP

HidD_GetProductString_stub PROC
asm_wait_init
jmp [original_funcs + 13 * PTR_SIZE]
HidD_GetProductString_stub ENDP

HidD_GetSerialNumberString_stub PROC
asm_wait_init
jmp [original_funcs + 14 * PTR_SIZE]
HidD_GetSerialNumberString_stub ENDP

HidD_Hello_stub PROC
asm_wait_init
jmp [original_funcs + 15 * PTR_SIZE]
HidD_Hello_stub ENDP

HidD_SetConfiguration_stub PROC
asm_wait_init
jmp [original_funcs + 16 * PTR_SIZE]
HidD_SetConfiguration_stub ENDP

HidD_SetFeature_stub PROC
asm_wait_init
jmp [original_funcs + 17 * PTR_SIZE]
HidD_SetFeature_stub ENDP

HidD_SetNumInputBuffers_stub PROC
asm_wait_init
jmp [original_funcs + 18 * PTR_SIZE]
HidD_SetNumInputBuffers_stub ENDP

HidD_SetOutputReport_stub PROC
asm_wait_init
jmp [original_funcs + 19 * PTR_SIZE]
HidD_SetOutputReport_stub ENDP

HidP_GetButtonCaps_stub PROC
asm_wait_init
jmp [original_funcs + 20 * PTR_SIZE]
HidP_GetButtonCaps_stub ENDP

HidP_GetCaps_stub PROC
asm_wait_init
jmp [original_funcs + 21 * PTR_SIZE]
HidP_GetCaps_stub ENDP

HidP_GetData_stub PROC
asm_wait_init
jmp [original_funcs + 22 * PTR_SIZE]
HidP_GetData_stub ENDP

HidP_GetExtendedAttributes_stub PROC
asm_wait_init
jmp [original_funcs + 23 * PTR_SIZE]
HidP_GetExtendedAttributes_stub ENDP

HidP_GetLinkCollectionNodes_stub PROC
asm_wait_init
jmp [original_funcs + 24 * PTR_SIZE]
HidP_GetLinkCollectionNodes_stub ENDP

HidP_GetScaledUsageValue_stub PROC
asm_wait_init
jmp [original_funcs + 25 * PTR_SIZE]
HidP_GetScaledUsageValue_stub ENDP

HidP_GetSpecificButtonCaps_stub PROC
asm_wait_init
jmp [original_funcs + 26 * PTR_SIZE]
HidP_GetSpecificButtonCaps_stub ENDP

HidP_GetSpecificValueCaps_stub PROC
asm_wait_init
jmp [original_funcs + 27 * PTR_SIZE]
HidP_GetSpecificValueCaps_stub ENDP

HidP_GetUsageValue_stub PROC
asm_wait_init
jmp [original_funcs + 28 * PTR_SIZE]
HidP_GetUsageValue_stub ENDP

HidP_GetUsageValueArray_stub PROC
asm_wait_init
jmp [original_funcs + 29 * PTR_SIZE]
HidP_GetUsageValueArray_stub ENDP

HidP_GetUsages_stub PROC
asm_wait_init
jmp [original_funcs + 30 * PTR_SIZE]
HidP_GetUsages_stub ENDP

HidP_GetUsagesEx_stub PROC
asm_wait_init
jmp [original_funcs + 31 * PTR_SIZE]
HidP_GetUsagesEx_stub ENDP

HidP_GetValueCaps_stub PROC
asm_wait_init
jmp [original_funcs + 32 * PTR_SIZE]
HidP_GetValueCaps_stub ENDP

HidP_InitializeReportForID_stub PROC
asm_wait_init
jmp [original_funcs + 33 * PTR_SIZE]
HidP_InitializeReportForID_stub ENDP

HidP_MaxDataListLength_stub PROC
asm_wait_init
jmp [original_funcs + 34 * PTR_SIZE]
HidP_MaxDataListLength_stub ENDP

HidP_MaxUsageListLength_stub PROC
asm_wait_init
jmp [original_funcs + 35 * PTR_SIZE]
HidP_MaxUsageListLength_stub ENDP

HidP_SetData_stub PROC
asm_wait_init
jmp [original_funcs + 36 * PTR_SIZE]
HidP_SetData_stub ENDP

HidP_SetScaledUsageValue_stub PROC
asm_wait_init
jmp [original_funcs + 37 * PTR_SIZE]
HidP_SetScaledUsageValue_stub ENDP

HidP_SetUsageValue_stub PROC
asm_wait_init
jmp [original_funcs + 38 * PTR_SIZE]
HidP_SetUsageValue_stub ENDP

HidP_SetUsageValueArray_stub PROC
asm_wait_init
jmp [original_funcs + 39 * PTR_SIZE]
HidP_SetUsageValueArray_stub ENDP

HidP_SetUsages_stub PROC
asm_wait_init
jmp [original_funcs + 40 * PTR_SIZE]
HidP_SetUsages_stub ENDP

HidP_TranslateUsagesToI8042ScanCodes_stub PROC
asm_wait_init
jmp [original_funcs + 41 * PTR_SIZE]
HidP_TranslateUsagesToI8042ScanCodes_stub ENDP

HidP_UnsetUsages_stub PROC
asm_wait_init
jmp [original_funcs + 42 * PTR_SIZE]
HidP_UnsetUsages_stub ENDP

HidP_UsageListDifference_stub PROC
asm_wait_init
jmp [original_funcs + 43 * PTR_SIZE]
HidP_UsageListDifference_stub ENDP

_TEXT ENDS
END
