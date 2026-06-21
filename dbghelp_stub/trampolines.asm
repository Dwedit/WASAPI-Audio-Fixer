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

DbgHelpCreateUserDump_stub PROC
asm_wait_init
jmp [original_funcs + 0 * PTR_SIZE]
DbgHelpCreateUserDump_stub ENDP

DbgHelpCreateUserDumpW_stub PROC
asm_wait_init
jmp [original_funcs + 1 * PTR_SIZE]
DbgHelpCreateUserDumpW_stub ENDP

EnumDirTree_stub PROC
asm_wait_init
jmp [original_funcs + 2 * PTR_SIZE]
EnumDirTree_stub ENDP

EnumDirTreeW_stub PROC
asm_wait_init
jmp [original_funcs + 3 * PTR_SIZE]
EnumDirTreeW_stub ENDP

EnumerateLoadedModules_stub PROC
asm_wait_init
jmp [original_funcs + 4 * PTR_SIZE]
EnumerateLoadedModules_stub ENDP

EnumerateLoadedModules64_stub PROC
asm_wait_init
jmp [original_funcs + 5 * PTR_SIZE]
EnumerateLoadedModules64_stub ENDP

EnumerateLoadedModulesEx_stub PROC
asm_wait_init
jmp [original_funcs + 6 * PTR_SIZE]
EnumerateLoadedModulesEx_stub ENDP

EnumerateLoadedModulesExW_stub PROC
asm_wait_init
jmp [original_funcs + 7 * PTR_SIZE]
EnumerateLoadedModulesExW_stub ENDP

EnumerateLoadedModulesW64_stub PROC
asm_wait_init
jmp [original_funcs + 8 * PTR_SIZE]
EnumerateLoadedModulesW64_stub ENDP

ExtensionApiVersion_stub PROC
asm_wait_init
jmp [original_funcs + 9 * PTR_SIZE]
ExtensionApiVersion_stub ENDP

FindDebugInfoFile_stub PROC
asm_wait_init
jmp [original_funcs + 10 * PTR_SIZE]
FindDebugInfoFile_stub ENDP

FindDebugInfoFileEx_stub PROC
asm_wait_init
jmp [original_funcs + 11 * PTR_SIZE]
FindDebugInfoFileEx_stub ENDP

FindDebugInfoFileExW_stub PROC
asm_wait_init
jmp [original_funcs + 12 * PTR_SIZE]
FindDebugInfoFileExW_stub ENDP

FindExecutableImage_stub PROC
asm_wait_init
jmp [original_funcs + 13 * PTR_SIZE]
FindExecutableImage_stub ENDP

FindExecutableImageEx_stub PROC
asm_wait_init
jmp [original_funcs + 14 * PTR_SIZE]
FindExecutableImageEx_stub ENDP

FindExecutableImageExW_stub PROC
asm_wait_init
jmp [original_funcs + 15 * PTR_SIZE]
FindExecutableImageExW_stub ENDP

FindFileInPath_stub PROC
asm_wait_init
jmp [original_funcs + 16 * PTR_SIZE]
FindFileInPath_stub ENDP

FindFileInSearchPath_stub PROC
asm_wait_init
jmp [original_funcs + 17 * PTR_SIZE]
FindFileInSearchPath_stub ENDP

GetSymLoadError_stub PROC
asm_wait_init
jmp [original_funcs + 18 * PTR_SIZE]
GetSymLoadError_stub ENDP

GetTimestampForLoadedLibrary_stub PROC
asm_wait_init
jmp [original_funcs + 19 * PTR_SIZE]
GetTimestampForLoadedLibrary_stub ENDP

ImageDirectoryEntryToData_stub PROC
asm_wait_init
jmp [original_funcs + 20 * PTR_SIZE]
ImageDirectoryEntryToData_stub ENDP

ImageDirectoryEntryToDataEx_stub PROC
asm_wait_init
jmp [original_funcs + 21 * PTR_SIZE]
ImageDirectoryEntryToDataEx_stub ENDP

ImageNtHeader_stub PROC
asm_wait_init
jmp [original_funcs + 22 * PTR_SIZE]
ImageNtHeader_stub ENDP

ImageRvaToSection_stub PROC
asm_wait_init
jmp [original_funcs + 23 * PTR_SIZE]
ImageRvaToSection_stub ENDP

ImageRvaToVa_stub PROC
asm_wait_init
jmp [original_funcs + 24 * PTR_SIZE]
ImageRvaToVa_stub ENDP

ImagehlpApiVersion_stub PROC
asm_wait_init
jmp [original_funcs + 25 * PTR_SIZE]
ImagehlpApiVersion_stub ENDP

ImagehlpApiVersionEx_stub PROC
asm_wait_init
jmp [original_funcs + 26 * PTR_SIZE]
ImagehlpApiVersionEx_stub ENDP

MakeSureDirectoryPathExists_stub PROC
asm_wait_init
jmp [original_funcs + 27 * PTR_SIZE]
MakeSureDirectoryPathExists_stub ENDP

MapDebugInformation_stub PROC
asm_wait_init
jmp [original_funcs + 28 * PTR_SIZE]
MapDebugInformation_stub ENDP

MiniDumpReadDumpStream_stub PROC
asm_wait_init
jmp [original_funcs + 29 * PTR_SIZE]
MiniDumpReadDumpStream_stub ENDP

MiniDumpWriteDump_stub PROC
asm_wait_init
jmp [original_funcs + 30 * PTR_SIZE]
MiniDumpWriteDump_stub ENDP

RangeMapAddPeImageSections_stub PROC
asm_wait_init
jmp [original_funcs + 31 * PTR_SIZE]
RangeMapAddPeImageSections_stub ENDP

RangeMapCreate_stub PROC
asm_wait_init
jmp [original_funcs + 32 * PTR_SIZE]
RangeMapCreate_stub ENDP

RangeMapFree_stub PROC
asm_wait_init
jmp [original_funcs + 33 * PTR_SIZE]
RangeMapFree_stub ENDP

RangeMapRead_stub PROC
asm_wait_init
jmp [original_funcs + 34 * PTR_SIZE]
RangeMapRead_stub ENDP

RangeMapRemove_stub PROC
asm_wait_init
jmp [original_funcs + 35 * PTR_SIZE]
RangeMapRemove_stub ENDP

RangeMapWrite_stub PROC
asm_wait_init
jmp [original_funcs + 36 * PTR_SIZE]
RangeMapWrite_stub ENDP

RemoveInvalidModuleList_stub PROC
asm_wait_init
jmp [original_funcs + 37 * PTR_SIZE]
RemoveInvalidModuleList_stub ENDP

ReportSymbolLoadSummary_stub PROC
asm_wait_init
jmp [original_funcs + 38 * PTR_SIZE]
ReportSymbolLoadSummary_stub ENDP

SearchTreeForFile_stub PROC
asm_wait_init
jmp [original_funcs + 39 * PTR_SIZE]
SearchTreeForFile_stub ENDP

SearchTreeForFileW_stub PROC
asm_wait_init
jmp [original_funcs + 40 * PTR_SIZE]
SearchTreeForFileW_stub ENDP

SetCheckUserInterruptShared_stub PROC
asm_wait_init
jmp [original_funcs + 41 * PTR_SIZE]
SetCheckUserInterruptShared_stub ENDP

SetSymLoadError_stub PROC
asm_wait_init
jmp [original_funcs + 42 * PTR_SIZE]
SetSymLoadError_stub ENDP

StackWalk_stub PROC
asm_wait_init
jmp [original_funcs + 43 * PTR_SIZE]
StackWalk_stub ENDP

StackWalk64_stub PROC
asm_wait_init
jmp [original_funcs + 44 * PTR_SIZE]
StackWalk64_stub ENDP

StackWalkEx_stub PROC
asm_wait_init
jmp [original_funcs + 45 * PTR_SIZE]
StackWalkEx_stub ENDP

SymAddSourceStream_stub PROC
asm_wait_init
jmp [original_funcs + 46 * PTR_SIZE]
SymAddSourceStream_stub ENDP

SymAddSourceStreamA_stub PROC
asm_wait_init
jmp [original_funcs + 47 * PTR_SIZE]
SymAddSourceStreamA_stub ENDP

SymAddSourceStreamW_stub PROC
asm_wait_init
jmp [original_funcs + 48 * PTR_SIZE]
SymAddSourceStreamW_stub ENDP

SymAddSymbol_stub PROC
asm_wait_init
jmp [original_funcs + 49 * PTR_SIZE]
SymAddSymbol_stub ENDP

SymAddSymbolW_stub PROC
asm_wait_init
jmp [original_funcs + 50 * PTR_SIZE]
SymAddSymbolW_stub ENDP

SymAddrIncludeInlineTrace_stub PROC
asm_wait_init
jmp [original_funcs + 51 * PTR_SIZE]
SymAddrIncludeInlineTrace_stub ENDP

SymAllocDiaString_stub PROC
asm_wait_init
jmp [original_funcs + 52 * PTR_SIZE]
SymAllocDiaString_stub ENDP

SymCleanup_stub PROC
asm_wait_init
jmp [original_funcs + 53 * PTR_SIZE]
SymCleanup_stub ENDP

SymCompareInlineTrace_stub PROC
asm_wait_init
jmp [original_funcs + 54 * PTR_SIZE]
SymCompareInlineTrace_stub ENDP

SymDeleteSymbol_stub PROC
asm_wait_init
jmp [original_funcs + 55 * PTR_SIZE]
SymDeleteSymbol_stub ENDP

SymDeleteSymbolW_stub PROC
asm_wait_init
jmp [original_funcs + 56 * PTR_SIZE]
SymDeleteSymbolW_stub ENDP

SymEnumLines_stub PROC
asm_wait_init
jmp [original_funcs + 57 * PTR_SIZE]
SymEnumLines_stub ENDP

SymEnumLinesW_stub PROC
asm_wait_init
jmp [original_funcs + 58 * PTR_SIZE]
SymEnumLinesW_stub ENDP

SymEnumProcesses_stub PROC
asm_wait_init
jmp [original_funcs + 59 * PTR_SIZE]
SymEnumProcesses_stub ENDP

SymEnumSourceFileTokens_stub PROC
asm_wait_init
jmp [original_funcs + 60 * PTR_SIZE]
SymEnumSourceFileTokens_stub ENDP

SymEnumSourceFiles_stub PROC
asm_wait_init
jmp [original_funcs + 61 * PTR_SIZE]
SymEnumSourceFiles_stub ENDP

SymEnumSourceFilesW_stub PROC
asm_wait_init
jmp [original_funcs + 62 * PTR_SIZE]
SymEnumSourceFilesW_stub ENDP

SymEnumSourceLines_stub PROC
asm_wait_init
jmp [original_funcs + 63 * PTR_SIZE]
SymEnumSourceLines_stub ENDP

SymEnumSourceLinesW_stub PROC
asm_wait_init
jmp [original_funcs + 64 * PTR_SIZE]
SymEnumSourceLinesW_stub ENDP

SymEnumSym_stub PROC
asm_wait_init
jmp [original_funcs + 65 * PTR_SIZE]
SymEnumSym_stub ENDP

SymEnumSymbols_stub PROC
asm_wait_init
jmp [original_funcs + 66 * PTR_SIZE]
SymEnumSymbols_stub ENDP

SymEnumSymbolsEx_stub PROC
asm_wait_init
jmp [original_funcs + 67 * PTR_SIZE]
SymEnumSymbolsEx_stub ENDP

SymEnumSymbolsExW_stub PROC
asm_wait_init
jmp [original_funcs + 68 * PTR_SIZE]
SymEnumSymbolsExW_stub ENDP

SymEnumSymbolsForAddr_stub PROC
asm_wait_init
jmp [original_funcs + 69 * PTR_SIZE]
SymEnumSymbolsForAddr_stub ENDP

SymEnumSymbolsForAddrW_stub PROC
asm_wait_init
jmp [original_funcs + 70 * PTR_SIZE]
SymEnumSymbolsForAddrW_stub ENDP

SymEnumSymbolsW_stub PROC
asm_wait_init
jmp [original_funcs + 71 * PTR_SIZE]
SymEnumSymbolsW_stub ENDP

SymEnumTypes_stub PROC
asm_wait_init
jmp [original_funcs + 72 * PTR_SIZE]
SymEnumTypes_stub ENDP

SymEnumTypesByName_stub PROC
asm_wait_init
jmp [original_funcs + 73 * PTR_SIZE]
SymEnumTypesByName_stub ENDP

SymEnumTypesByNameW_stub PROC
asm_wait_init
jmp [original_funcs + 74 * PTR_SIZE]
SymEnumTypesByNameW_stub ENDP

SymEnumTypesW_stub PROC
asm_wait_init
jmp [original_funcs + 75 * PTR_SIZE]
SymEnumTypesW_stub ENDP

SymEnumerateModules_stub PROC
asm_wait_init
jmp [original_funcs + 76 * PTR_SIZE]
SymEnumerateModules_stub ENDP

SymEnumerateModules64_stub PROC
asm_wait_init
jmp [original_funcs + 77 * PTR_SIZE]
SymEnumerateModules64_stub ENDP

SymEnumerateModulesW64_stub PROC
asm_wait_init
jmp [original_funcs + 78 * PTR_SIZE]
SymEnumerateModulesW64_stub ENDP

SymEnumerateSymbols_stub PROC
asm_wait_init
jmp [original_funcs + 79 * PTR_SIZE]
SymEnumerateSymbols_stub ENDP

SymEnumerateSymbols64_stub PROC
asm_wait_init
jmp [original_funcs + 80 * PTR_SIZE]
SymEnumerateSymbols64_stub ENDP

SymEnumerateSymbolsW_stub PROC
asm_wait_init
jmp [original_funcs + 81 * PTR_SIZE]
SymEnumerateSymbolsW_stub ENDP

SymEnumerateSymbolsW64_stub PROC
asm_wait_init
jmp [original_funcs + 82 * PTR_SIZE]
SymEnumerateSymbolsW64_stub ENDP

SymFindDebugInfoFile_stub PROC
asm_wait_init
jmp [original_funcs + 83 * PTR_SIZE]
SymFindDebugInfoFile_stub ENDP

SymFindDebugInfoFileW_stub PROC
asm_wait_init
jmp [original_funcs + 84 * PTR_SIZE]
SymFindDebugInfoFileW_stub ENDP

SymFindExecutableImage_stub PROC
asm_wait_init
jmp [original_funcs + 85 * PTR_SIZE]
SymFindExecutableImage_stub ENDP

SymFindExecutableImageW_stub PROC
asm_wait_init
jmp [original_funcs + 86 * PTR_SIZE]
SymFindExecutableImageW_stub ENDP

SymFindFileInPath_stub PROC
asm_wait_init
jmp [original_funcs + 87 * PTR_SIZE]
SymFindFileInPath_stub ENDP

SymFindFileInPathW_stub PROC
asm_wait_init
jmp [original_funcs + 88 * PTR_SIZE]
SymFindFileInPathW_stub ENDP

SymFreeDiaString_stub PROC
asm_wait_init
jmp [original_funcs + 89 * PTR_SIZE]
SymFreeDiaString_stub ENDP

SymFromAddr_stub PROC
asm_wait_init
jmp [original_funcs + 90 * PTR_SIZE]
SymFromAddr_stub ENDP

SymFromAddrW_stub PROC
asm_wait_init
jmp [original_funcs + 91 * PTR_SIZE]
SymFromAddrW_stub ENDP

SymFromIndex_stub PROC
asm_wait_init
jmp [original_funcs + 92 * PTR_SIZE]
SymFromIndex_stub ENDP

SymFromIndexW_stub PROC
asm_wait_init
jmp [original_funcs + 93 * PTR_SIZE]
SymFromIndexW_stub ENDP

SymFromInlineContext_stub PROC
asm_wait_init
jmp [original_funcs + 94 * PTR_SIZE]
SymFromInlineContext_stub ENDP

SymFromInlineContextW_stub PROC
asm_wait_init
jmp [original_funcs + 95 * PTR_SIZE]
SymFromInlineContextW_stub ENDP

SymFromName_stub PROC
asm_wait_init
jmp [original_funcs + 96 * PTR_SIZE]
SymFromName_stub ENDP

SymFromNameW_stub PROC
asm_wait_init
jmp [original_funcs + 97 * PTR_SIZE]
SymFromNameW_stub ENDP

SymFromToken_stub PROC
asm_wait_init
jmp [original_funcs + 98 * PTR_SIZE]
SymFromToken_stub ENDP

SymFromTokenW_stub PROC
asm_wait_init
jmp [original_funcs + 99 * PTR_SIZE]
SymFromTokenW_stub ENDP

SymFunctionTableAccess_stub PROC
asm_wait_init
jmp [original_funcs + 100 * PTR_SIZE]
SymFunctionTableAccess_stub ENDP

SymFunctionTableAccess64_stub PROC
asm_wait_init
jmp [original_funcs + 101 * PTR_SIZE]
SymFunctionTableAccess64_stub ENDP

SymFunctionTableAccess64AccessRoutines_stub PROC
asm_wait_init
jmp [original_funcs + 102 * PTR_SIZE]
SymFunctionTableAccess64AccessRoutines_stub ENDP

SymGetDiaSession_stub PROC
asm_wait_init
jmp [original_funcs + 103 * PTR_SIZE]
SymGetDiaSession_stub ENDP

SymGetExtendedOption_stub PROC
asm_wait_init
jmp [original_funcs + 104 * PTR_SIZE]
SymGetExtendedOption_stub ENDP

SymGetFileLineOffsets64_stub PROC
asm_wait_init
jmp [original_funcs + 105 * PTR_SIZE]
SymGetFileLineOffsets64_stub ENDP

SymGetHomeDirectory_stub PROC
asm_wait_init
jmp [original_funcs + 106 * PTR_SIZE]
SymGetHomeDirectory_stub ENDP

SymGetHomeDirectoryW_stub PROC
asm_wait_init
jmp [original_funcs + 107 * PTR_SIZE]
SymGetHomeDirectoryW_stub ENDP

SymGetLineFromAddr_stub PROC
asm_wait_init
jmp [original_funcs + 108 * PTR_SIZE]
SymGetLineFromAddr_stub ENDP

SymGetLineFromAddr64_stub PROC
asm_wait_init
jmp [original_funcs + 109 * PTR_SIZE]
SymGetLineFromAddr64_stub ENDP

SymGetLineFromAddrW64_stub PROC
asm_wait_init
jmp [original_funcs + 110 * PTR_SIZE]
SymGetLineFromAddrW64_stub ENDP

SymGetLineFromInlineContext_stub PROC
asm_wait_init
jmp [original_funcs + 111 * PTR_SIZE]
SymGetLineFromInlineContext_stub ENDP

SymGetLineFromInlineContextW_stub PROC
asm_wait_init
jmp [original_funcs + 112 * PTR_SIZE]
SymGetLineFromInlineContextW_stub ENDP

SymGetLineFromName_stub PROC
asm_wait_init
jmp [original_funcs + 113 * PTR_SIZE]
SymGetLineFromName_stub ENDP

SymGetLineFromName64_stub PROC
asm_wait_init
jmp [original_funcs + 114 * PTR_SIZE]
SymGetLineFromName64_stub ENDP

SymGetLineFromNameW64_stub PROC
asm_wait_init
jmp [original_funcs + 115 * PTR_SIZE]
SymGetLineFromNameW64_stub ENDP

SymGetLineNext_stub PROC
asm_wait_init
jmp [original_funcs + 116 * PTR_SIZE]
SymGetLineNext_stub ENDP

SymGetLineNext64_stub PROC
asm_wait_init
jmp [original_funcs + 117 * PTR_SIZE]
SymGetLineNext64_stub ENDP

SymGetLineNextW64_stub PROC
asm_wait_init
jmp [original_funcs + 118 * PTR_SIZE]
SymGetLineNextW64_stub ENDP

SymGetLinePrev_stub PROC
asm_wait_init
jmp [original_funcs + 119 * PTR_SIZE]
SymGetLinePrev_stub ENDP

SymGetLinePrev64_stub PROC
asm_wait_init
jmp [original_funcs + 120 * PTR_SIZE]
SymGetLinePrev64_stub ENDP

SymGetLinePrevW64_stub PROC
asm_wait_init
jmp [original_funcs + 121 * PTR_SIZE]
SymGetLinePrevW64_stub ENDP

SymGetModuleBase_stub PROC
asm_wait_init
jmp [original_funcs + 122 * PTR_SIZE]
SymGetModuleBase_stub ENDP

SymGetModuleBase64_stub PROC
asm_wait_init
jmp [original_funcs + 123 * PTR_SIZE]
SymGetModuleBase64_stub ENDP

SymGetModuleInfo_stub PROC
asm_wait_init
jmp [original_funcs + 124 * PTR_SIZE]
SymGetModuleInfo_stub ENDP

SymGetModuleInfo64_stub PROC
asm_wait_init
jmp [original_funcs + 125 * PTR_SIZE]
SymGetModuleInfo64_stub ENDP

SymGetModuleInfoW_stub PROC
asm_wait_init
jmp [original_funcs + 126 * PTR_SIZE]
SymGetModuleInfoW_stub ENDP

SymGetModuleInfoW64_stub PROC
asm_wait_init
jmp [original_funcs + 127 * PTR_SIZE]
SymGetModuleInfoW64_stub ENDP

SymGetOmapBlockBase_stub PROC
asm_wait_init
jmp [original_funcs + 128 * PTR_SIZE]
SymGetOmapBlockBase_stub ENDP

SymGetOmaps_stub PROC
asm_wait_init
jmp [original_funcs + 129 * PTR_SIZE]
SymGetOmaps_stub ENDP

SymGetOptions_stub PROC
asm_wait_init
jmp [original_funcs + 130 * PTR_SIZE]
SymGetOptions_stub ENDP

SymGetScope_stub PROC
asm_wait_init
jmp [original_funcs + 131 * PTR_SIZE]
SymGetScope_stub ENDP

SymGetScopeW_stub PROC
asm_wait_init
jmp [original_funcs + 132 * PTR_SIZE]
SymGetScopeW_stub ENDP

SymGetSearchPath_stub PROC
asm_wait_init
jmp [original_funcs + 133 * PTR_SIZE]
SymGetSearchPath_stub ENDP

SymGetSearchPathW_stub PROC
asm_wait_init
jmp [original_funcs + 134 * PTR_SIZE]
SymGetSearchPathW_stub ENDP

SymGetSourceFile_stub PROC
asm_wait_init
jmp [original_funcs + 135 * PTR_SIZE]
SymGetSourceFile_stub ENDP

SymGetSourceFileChecksum_stub PROC
asm_wait_init
jmp [original_funcs + 136 * PTR_SIZE]
SymGetSourceFileChecksum_stub ENDP

SymGetSourceFileChecksumW_stub PROC
asm_wait_init
jmp [original_funcs + 137 * PTR_SIZE]
SymGetSourceFileChecksumW_stub ENDP

SymGetSourceFileFromToken_stub PROC
asm_wait_init
jmp [original_funcs + 138 * PTR_SIZE]
SymGetSourceFileFromToken_stub ENDP

SymGetSourceFileFromTokenW_stub PROC
asm_wait_init
jmp [original_funcs + 139 * PTR_SIZE]
SymGetSourceFileFromTokenW_stub ENDP

SymGetSourceFileToken_stub PROC
asm_wait_init
jmp [original_funcs + 140 * PTR_SIZE]
SymGetSourceFileToken_stub ENDP

SymGetSourceFileTokenW_stub PROC
asm_wait_init
jmp [original_funcs + 141 * PTR_SIZE]
SymGetSourceFileTokenW_stub ENDP

SymGetSourceFileW_stub PROC
asm_wait_init
jmp [original_funcs + 142 * PTR_SIZE]
SymGetSourceFileW_stub ENDP

SymGetSourceVarFromToken_stub PROC
asm_wait_init
jmp [original_funcs + 143 * PTR_SIZE]
SymGetSourceVarFromToken_stub ENDP

SymGetSourceVarFromTokenW_stub PROC
asm_wait_init
jmp [original_funcs + 144 * PTR_SIZE]
SymGetSourceVarFromTokenW_stub ENDP

SymGetSymFromAddr_stub PROC
asm_wait_init
jmp [original_funcs + 145 * PTR_SIZE]
SymGetSymFromAddr_stub ENDP

SymGetSymFromAddr64_stub PROC
asm_wait_init
jmp [original_funcs + 146 * PTR_SIZE]
SymGetSymFromAddr64_stub ENDP

SymGetSymFromName_stub PROC
asm_wait_init
jmp [original_funcs + 147 * PTR_SIZE]
SymGetSymFromName_stub ENDP

SymGetSymFromName64_stub PROC
asm_wait_init
jmp [original_funcs + 148 * PTR_SIZE]
SymGetSymFromName64_stub ENDP

SymGetSymNext_stub PROC
asm_wait_init
jmp [original_funcs + 149 * PTR_SIZE]
SymGetSymNext_stub ENDP

SymGetSymNext64_stub PROC
asm_wait_init
jmp [original_funcs + 150 * PTR_SIZE]
SymGetSymNext64_stub ENDP

SymGetSymPrev_stub PROC
asm_wait_init
jmp [original_funcs + 151 * PTR_SIZE]
SymGetSymPrev_stub ENDP

SymGetSymPrev64_stub PROC
asm_wait_init
jmp [original_funcs + 152 * PTR_SIZE]
SymGetSymPrev64_stub ENDP

SymGetSymbolFile_stub PROC
asm_wait_init
jmp [original_funcs + 153 * PTR_SIZE]
SymGetSymbolFile_stub ENDP

SymGetSymbolFileW_stub PROC
asm_wait_init
jmp [original_funcs + 154 * PTR_SIZE]
SymGetSymbolFileW_stub ENDP

SymGetTypeFromName_stub PROC
asm_wait_init
jmp [original_funcs + 155 * PTR_SIZE]
SymGetTypeFromName_stub ENDP

SymGetTypeFromNameW_stub PROC
asm_wait_init
jmp [original_funcs + 156 * PTR_SIZE]
SymGetTypeFromNameW_stub ENDP

SymGetTypeInfo_stub PROC
asm_wait_init
jmp [original_funcs + 157 * PTR_SIZE]
SymGetTypeInfo_stub ENDP

SymGetTypeInfoEx_stub PROC
asm_wait_init
jmp [original_funcs + 158 * PTR_SIZE]
SymGetTypeInfoEx_stub ENDP

SymGetUnwindInfo_stub PROC
asm_wait_init
jmp [original_funcs + 159 * PTR_SIZE]
SymGetUnwindInfo_stub ENDP

SymInitialize_stub PROC
asm_wait_init
jmp [original_funcs + 160 * PTR_SIZE]
SymInitialize_stub ENDP

SymInitializeW_stub PROC
asm_wait_init
jmp [original_funcs + 161 * PTR_SIZE]
SymInitializeW_stub ENDP

SymLoadModule_stub PROC
asm_wait_init
jmp [original_funcs + 162 * PTR_SIZE]
SymLoadModule_stub ENDP

SymLoadModule64_stub PROC
asm_wait_init
jmp [original_funcs + 163 * PTR_SIZE]
SymLoadModule64_stub ENDP

SymLoadModuleEx_stub PROC
asm_wait_init
jmp [original_funcs + 164 * PTR_SIZE]
SymLoadModuleEx_stub ENDP

SymLoadModuleExW_stub PROC
asm_wait_init
jmp [original_funcs + 165 * PTR_SIZE]
SymLoadModuleExW_stub ENDP

SymMatchFileName_stub PROC
asm_wait_init
jmp [original_funcs + 166 * PTR_SIZE]
SymMatchFileName_stub ENDP

SymMatchFileNameW_stub PROC
asm_wait_init
jmp [original_funcs + 167 * PTR_SIZE]
SymMatchFileNameW_stub ENDP

SymMatchString_stub PROC
asm_wait_init
jmp [original_funcs + 168 * PTR_SIZE]
SymMatchString_stub ENDP

SymMatchStringA_stub PROC
asm_wait_init
jmp [original_funcs + 169 * PTR_SIZE]
SymMatchStringA_stub ENDP

SymMatchStringW_stub PROC
asm_wait_init
jmp [original_funcs + 170 * PTR_SIZE]
SymMatchStringW_stub ENDP

SymNext_stub PROC
asm_wait_init
jmp [original_funcs + 171 * PTR_SIZE]
SymNext_stub ENDP

SymNextW_stub PROC
asm_wait_init
jmp [original_funcs + 172 * PTR_SIZE]
SymNextW_stub ENDP

SymPrev_stub PROC
asm_wait_init
jmp [original_funcs + 173 * PTR_SIZE]
SymPrev_stub ENDP

SymPrevW_stub PROC
asm_wait_init
jmp [original_funcs + 174 * PTR_SIZE]
SymPrevW_stub ENDP

SymQueryInlineTrace_stub PROC
asm_wait_init
jmp [original_funcs + 175 * PTR_SIZE]
SymQueryInlineTrace_stub ENDP

SymRefreshModuleList_stub PROC
asm_wait_init
jmp [original_funcs + 176 * PTR_SIZE]
SymRefreshModuleList_stub ENDP

SymRegisterCallback_stub PROC
asm_wait_init
jmp [original_funcs + 177 * PTR_SIZE]
SymRegisterCallback_stub ENDP

SymRegisterCallback64_stub PROC
asm_wait_init
jmp [original_funcs + 178 * PTR_SIZE]
SymRegisterCallback64_stub ENDP

SymRegisterCallbackW64_stub PROC
asm_wait_init
jmp [original_funcs + 179 * PTR_SIZE]
SymRegisterCallbackW64_stub ENDP

SymRegisterFunctionEntryCallback_stub PROC
asm_wait_init
jmp [original_funcs + 180 * PTR_SIZE]
SymRegisterFunctionEntryCallback_stub ENDP

SymRegisterFunctionEntryCallback64_stub PROC
asm_wait_init
jmp [original_funcs + 181 * PTR_SIZE]
SymRegisterFunctionEntryCallback64_stub ENDP

SymSearch_stub PROC
asm_wait_init
jmp [original_funcs + 182 * PTR_SIZE]
SymSearch_stub ENDP

SymSearchW_stub PROC
asm_wait_init
jmp [original_funcs + 183 * PTR_SIZE]
SymSearchW_stub ENDP

SymSetContext_stub PROC
asm_wait_init
jmp [original_funcs + 184 * PTR_SIZE]
SymSetContext_stub ENDP

SymSetDiaSession_stub PROC
asm_wait_init
jmp [original_funcs + 185 * PTR_SIZE]
SymSetDiaSession_stub ENDP

SymSetExtendedOption_stub PROC
asm_wait_init
jmp [original_funcs + 186 * PTR_SIZE]
SymSetExtendedOption_stub ENDP

SymSetHomeDirectory_stub PROC
asm_wait_init
jmp [original_funcs + 187 * PTR_SIZE]
SymSetHomeDirectory_stub ENDP

SymSetHomeDirectoryW_stub PROC
asm_wait_init
jmp [original_funcs + 188 * PTR_SIZE]
SymSetHomeDirectoryW_stub ENDP

SymSetOptions_stub PROC
asm_wait_init
jmp [original_funcs + 189 * PTR_SIZE]
SymSetOptions_stub ENDP

SymSetParentWindow_stub PROC
asm_wait_init
jmp [original_funcs + 190 * PTR_SIZE]
SymSetParentWindow_stub ENDP

SymSetScopeFromAddr_stub PROC
asm_wait_init
jmp [original_funcs + 191 * PTR_SIZE]
SymSetScopeFromAddr_stub ENDP

SymSetScopeFromIndex_stub PROC
asm_wait_init
jmp [original_funcs + 192 * PTR_SIZE]
SymSetScopeFromIndex_stub ENDP

SymSetScopeFromInlineContext_stub PROC
asm_wait_init
jmp [original_funcs + 193 * PTR_SIZE]
SymSetScopeFromInlineContext_stub ENDP

SymSetSearchPath_stub PROC
asm_wait_init
jmp [original_funcs + 194 * PTR_SIZE]
SymSetSearchPath_stub ENDP

SymSetSearchPathW_stub PROC
asm_wait_init
jmp [original_funcs + 195 * PTR_SIZE]
SymSetSearchPathW_stub ENDP

SymSrvDeltaName_stub PROC
asm_wait_init
jmp [original_funcs + 196 * PTR_SIZE]
SymSrvDeltaName_stub ENDP

SymSrvDeltaNameW_stub PROC
asm_wait_init
jmp [original_funcs + 197 * PTR_SIZE]
SymSrvDeltaNameW_stub ENDP

SymSrvGetFileIndexInfo_stub PROC
asm_wait_init
jmp [original_funcs + 198 * PTR_SIZE]
SymSrvGetFileIndexInfo_stub ENDP

SymSrvGetFileIndexInfoW_stub PROC
asm_wait_init
jmp [original_funcs + 199 * PTR_SIZE]
SymSrvGetFileIndexInfoW_stub ENDP

SymSrvGetFileIndexString_stub PROC
asm_wait_init
jmp [original_funcs + 200 * PTR_SIZE]
SymSrvGetFileIndexString_stub ENDP

SymSrvGetFileIndexStringW_stub PROC
asm_wait_init
jmp [original_funcs + 201 * PTR_SIZE]
SymSrvGetFileIndexStringW_stub ENDP

SymSrvGetFileIndexes_stub PROC
asm_wait_init
jmp [original_funcs + 202 * PTR_SIZE]
SymSrvGetFileIndexes_stub ENDP

SymSrvGetFileIndexesW_stub PROC
asm_wait_init
jmp [original_funcs + 203 * PTR_SIZE]
SymSrvGetFileIndexesW_stub ENDP

SymSrvGetSupplement_stub PROC
asm_wait_init
jmp [original_funcs + 204 * PTR_SIZE]
SymSrvGetSupplement_stub ENDP

SymSrvGetSupplementW_stub PROC
asm_wait_init
jmp [original_funcs + 205 * PTR_SIZE]
SymSrvGetSupplementW_stub ENDP

SymSrvIsStore_stub PROC
asm_wait_init
jmp [original_funcs + 206 * PTR_SIZE]
SymSrvIsStore_stub ENDP

SymSrvIsStoreW_stub PROC
asm_wait_init
jmp [original_funcs + 207 * PTR_SIZE]
SymSrvIsStoreW_stub ENDP

SymSrvStoreFile_stub PROC
asm_wait_init
jmp [original_funcs + 208 * PTR_SIZE]
SymSrvStoreFile_stub ENDP

SymSrvStoreFileW_stub PROC
asm_wait_init
jmp [original_funcs + 209 * PTR_SIZE]
SymSrvStoreFileW_stub ENDP

SymSrvStoreSupplement_stub PROC
asm_wait_init
jmp [original_funcs + 210 * PTR_SIZE]
SymSrvStoreSupplement_stub ENDP

SymSrvStoreSupplementW_stub PROC
asm_wait_init
jmp [original_funcs + 211 * PTR_SIZE]
SymSrvStoreSupplementW_stub ENDP

SymUnDName_stub PROC
asm_wait_init
jmp [original_funcs + 212 * PTR_SIZE]
SymUnDName_stub ENDP

SymUnDName64_stub PROC
asm_wait_init
jmp [original_funcs + 213 * PTR_SIZE]
SymUnDName64_stub ENDP

SymUnloadModule_stub PROC
asm_wait_init
jmp [original_funcs + 214 * PTR_SIZE]
SymUnloadModule_stub ENDP

SymUnloadModule64_stub PROC
asm_wait_init
jmp [original_funcs + 215 * PTR_SIZE]
SymUnloadModule64_stub ENDP

UnDecorateSymbolName_stub PROC
asm_wait_init
jmp [original_funcs + 216 * PTR_SIZE]
UnDecorateSymbolName_stub ENDP

UnDecorateSymbolNameW_stub PROC
asm_wait_init
jmp [original_funcs + 217 * PTR_SIZE]
UnDecorateSymbolNameW_stub ENDP

UnmapDebugInformation_stub PROC
asm_wait_init
jmp [original_funcs + 218 * PTR_SIZE]
UnmapDebugInformation_stub ENDP

WinDbgExtensionDllInit_stub PROC
asm_wait_init
jmp [original_funcs + 219 * PTR_SIZE]
WinDbgExtensionDllInit_stub ENDP

_EFN_DumpImage_stub PROC
asm_wait_init
jmp [original_funcs + 220 * PTR_SIZE]
_EFN_DumpImage_stub ENDP

block_stub PROC
asm_wait_init
jmp [original_funcs + 221 * PTR_SIZE]
block_stub ENDP

chksym_stub PROC
asm_wait_init
jmp [original_funcs + 222 * PTR_SIZE]
chksym_stub ENDP

dbghelp_stub PROC
asm_wait_init
jmp [original_funcs + 223 * PTR_SIZE]
dbghelp_stub ENDP

dh_stub PROC
asm_wait_init
jmp [original_funcs + 224 * PTR_SIZE]
dh_stub ENDP

fptr_stub PROC
asm_wait_init
jmp [original_funcs + 225 * PTR_SIZE]
fptr_stub ENDP

homedir_stub PROC
asm_wait_init
jmp [original_funcs + 226 * PTR_SIZE]
homedir_stub ENDP

inlinedbg_stub PROC
asm_wait_init
jmp [original_funcs + 227 * PTR_SIZE]
inlinedbg_stub ENDP

itoldyouso_stub PROC
asm_wait_init
jmp [original_funcs + 228 * PTR_SIZE]
itoldyouso_stub ENDP

lmi_stub PROC
asm_wait_init
jmp [original_funcs + 229 * PTR_SIZE]
lmi_stub ENDP

lminfo_stub PROC
asm_wait_init
jmp [original_funcs + 230 * PTR_SIZE]
lminfo_stub ENDP

omap_stub PROC
asm_wait_init
jmp [original_funcs + 231 * PTR_SIZE]
omap_stub ENDP

optdbgdump_stub PROC
asm_wait_init
jmp [original_funcs + 232 * PTR_SIZE]
optdbgdump_stub ENDP

optdbgdumpaddr_stub PROC
asm_wait_init
jmp [original_funcs + 233 * PTR_SIZE]
optdbgdumpaddr_stub ENDP

srcfiles_stub PROC
asm_wait_init
jmp [original_funcs + 234 * PTR_SIZE]
srcfiles_stub ENDP

stack_force_ebp_stub PROC
asm_wait_init
jmp [original_funcs + 235 * PTR_SIZE]
stack_force_ebp_stub ENDP

stackdbg_stub PROC
asm_wait_init
jmp [original_funcs + 236 * PTR_SIZE]
stackdbg_stub ENDP

sym_stub PROC
asm_wait_init
jmp [original_funcs + 237 * PTR_SIZE]
sym_stub ENDP

symsrv_stub PROC
asm_wait_init
jmp [original_funcs + 238 * PTR_SIZE]
symsrv_stub ENDP

vc7fpo_stub PROC
asm_wait_init
jmp [original_funcs + 239 * PTR_SIZE]
vc7fpo_stub ENDP

_TEXT ENDS
END
