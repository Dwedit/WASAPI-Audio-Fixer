#define _CRT_SECURE_NO_WARNINGS 1
#include <Windows.h>
#include <Strsafe.h>

extern void after_init();
extern void at_dll_load();
extern void at_dll_unload();

#define globvar static
#define internalfn static

typedef DWORD u32;
typedef WORD  u16;
typedef BYTE  u8;
typedef BOOL  b32;

//globvar char dllname[MAX_PATH];
globvar HMODULE hthis = 0;
globvar HMODULE hdll = 0;
FARPROC original_funcs[240];

//internalfn void die(char const* title);

/* call this at the start of every hook */
internalfn void wait_init(); 

/* ------------------------------------------------------------- */

/* hooks go here */

/* ------------------------------------------------------------- */

__declspec (align(8)) volatile LONG initdone = 0;

void wait_init()
{
    LONG val;

spinlock:
    val = InterlockedCompareExchange(&initdone, 0, 0);

    if (val) {
        return;
    }

    _mm_pause();
    goto spinlock;
}

internalfn
void init()
{
    FARPROC* p = original_funcs;
    char buf[MAX_PATH];
    GetSystemDirectoryA(buf,MAX_PATH);
    strcat(buf,"\\" TARGETNAME ".dll");
    hdll = LoadLibraryA(buf);
    //if (!hdll) {
    //    die(dllname);
    //}

#   define g(i, x) p[i] = GetProcAddress(hdll, x)
    g(0, "DbgHelpCreateUserDump");
    g(1, "DbgHelpCreateUserDumpW");
    g(2, "EnumDirTree");
    g(3, "EnumDirTreeW");
    g(4, "EnumerateLoadedModules");
    g(5, "EnumerateLoadedModules64");
    g(6, "EnumerateLoadedModulesEx");
    g(7, "EnumerateLoadedModulesExW");
    g(8, "EnumerateLoadedModulesW64");
    g(9, "ExtensionApiVersion");
    g(10, "FindDebugInfoFile");
    g(11, "FindDebugInfoFileEx");
    g(12, "FindDebugInfoFileExW");
    g(13, "FindExecutableImage");
    g(14, "FindExecutableImageEx");
    g(15, "FindExecutableImageExW");
    g(16, "FindFileInPath");
    g(17, "FindFileInSearchPath");
    g(18, "GetSymLoadError");
    g(19, "GetTimestampForLoadedLibrary");
    g(20, "ImageDirectoryEntryToData");
    g(21, "ImageDirectoryEntryToDataEx");
    g(22, "ImageNtHeader");
    g(23, "ImageRvaToSection");
    g(24, "ImageRvaToVa");
    g(25, "ImagehlpApiVersion");
    g(26, "ImagehlpApiVersionEx");
    g(27, "MakeSureDirectoryPathExists");
    g(28, "MapDebugInformation");
    g(29, "MiniDumpReadDumpStream");
    g(30, "MiniDumpWriteDump");
    g(31, "RangeMapAddPeImageSections");
    g(32, "RangeMapCreate");
    g(33, "RangeMapFree");
    g(34, "RangeMapRead");
    g(35, "RangeMapRemove");
    g(36, "RangeMapWrite");
    g(37, "RemoveInvalidModuleList");
    g(38, "ReportSymbolLoadSummary");
    g(39, "SearchTreeForFile");
    g(40, "SearchTreeForFileW");
    g(41, "SetCheckUserInterruptShared");
    g(42, "SetSymLoadError");
    g(43, "StackWalk");
    g(44, "StackWalk64");
    g(45, "StackWalkEx");
    g(46, "SymAddSourceStream");
    g(47, "SymAddSourceStreamA");
    g(48, "SymAddSourceStreamW");
    g(49, "SymAddSymbol");
    g(50, "SymAddSymbolW");
    g(51, "SymAddrIncludeInlineTrace");
    g(52, "SymAllocDiaString");
    g(53, "SymCleanup");
    g(54, "SymCompareInlineTrace");
    g(55, "SymDeleteSymbol");
    g(56, "SymDeleteSymbolW");
    g(57, "SymEnumLines");
    g(58, "SymEnumLinesW");
    g(59, "SymEnumProcesses");
    g(60, "SymEnumSourceFileTokens");
    g(61, "SymEnumSourceFiles");
    g(62, "SymEnumSourceFilesW");
    g(63, "SymEnumSourceLines");
    g(64, "SymEnumSourceLinesW");
    g(65, "SymEnumSym");
    g(66, "SymEnumSymbols");
    g(67, "SymEnumSymbolsEx");
    g(68, "SymEnumSymbolsExW");
    g(69, "SymEnumSymbolsForAddr");
    g(70, "SymEnumSymbolsForAddrW");
    g(71, "SymEnumSymbolsW");
    g(72, "SymEnumTypes");
    g(73, "SymEnumTypesByName");
    g(74, "SymEnumTypesByNameW");
    g(75, "SymEnumTypesW");
    g(76, "SymEnumerateModules");
    g(77, "SymEnumerateModules64");
    g(78, "SymEnumerateModulesW64");
    g(79, "SymEnumerateSymbols");
    g(80, "SymEnumerateSymbols64");
    g(81, "SymEnumerateSymbolsW");
    g(82, "SymEnumerateSymbolsW64");
    g(83, "SymFindDebugInfoFile");
    g(84, "SymFindDebugInfoFileW");
    g(85, "SymFindExecutableImage");
    g(86, "SymFindExecutableImageW");
    g(87, "SymFindFileInPath");
    g(88, "SymFindFileInPathW");
    g(89, "SymFreeDiaString");
    g(90, "SymFromAddr");
    g(91, "SymFromAddrW");
    g(92, "SymFromIndex");
    g(93, "SymFromIndexW");
    g(94, "SymFromInlineContext");
    g(95, "SymFromInlineContextW");
    g(96, "SymFromName");
    g(97, "SymFromNameW");
    g(98, "SymFromToken");
    g(99, "SymFromTokenW");
    g(100, "SymFunctionTableAccess");
    g(101, "SymFunctionTableAccess64");
    g(102, "SymFunctionTableAccess64AccessRoutines");
    g(103, "SymGetDiaSession");
    g(104, "SymGetExtendedOption");
    g(105, "SymGetFileLineOffsets64");
    g(106, "SymGetHomeDirectory");
    g(107, "SymGetHomeDirectoryW");
    g(108, "SymGetLineFromAddr");
    g(109, "SymGetLineFromAddr64");
    g(110, "SymGetLineFromAddrW64");
    g(111, "SymGetLineFromInlineContext");
    g(112, "SymGetLineFromInlineContextW");
    g(113, "SymGetLineFromName");
    g(114, "SymGetLineFromName64");
    g(115, "SymGetLineFromNameW64");
    g(116, "SymGetLineNext");
    g(117, "SymGetLineNext64");
    g(118, "SymGetLineNextW64");
    g(119, "SymGetLinePrev");
    g(120, "SymGetLinePrev64");
    g(121, "SymGetLinePrevW64");
    g(122, "SymGetModuleBase");
    g(123, "SymGetModuleBase64");
    g(124, "SymGetModuleInfo");
    g(125, "SymGetModuleInfo64");
    g(126, "SymGetModuleInfoW");
    g(127, "SymGetModuleInfoW64");
    g(128, "SymGetOmapBlockBase");
    g(129, "SymGetOmaps");
    g(130, "SymGetOptions");
    g(131, "SymGetScope");
    g(132, "SymGetScopeW");
    g(133, "SymGetSearchPath");
    g(134, "SymGetSearchPathW");
    g(135, "SymGetSourceFile");
    g(136, "SymGetSourceFileChecksum");
    g(137, "SymGetSourceFileChecksumW");
    g(138, "SymGetSourceFileFromToken");
    g(139, "SymGetSourceFileFromTokenW");
    g(140, "SymGetSourceFileToken");
    g(141, "SymGetSourceFileTokenW");
    g(142, "SymGetSourceFileW");
    g(143, "SymGetSourceVarFromToken");
    g(144, "SymGetSourceVarFromTokenW");
    g(145, "SymGetSymFromAddr");
    g(146, "SymGetSymFromAddr64");
    g(147, "SymGetSymFromName");
    g(148, "SymGetSymFromName64");
    g(149, "SymGetSymNext");
    g(150, "SymGetSymNext64");
    g(151, "SymGetSymPrev");
    g(152, "SymGetSymPrev64");
    g(153, "SymGetSymbolFile");
    g(154, "SymGetSymbolFileW");
    g(155, "SymGetTypeFromName");
    g(156, "SymGetTypeFromNameW");
    g(157, "SymGetTypeInfo");
    g(158, "SymGetTypeInfoEx");
    g(159, "SymGetUnwindInfo");
    g(160, "SymInitialize");
    g(161, "SymInitializeW");
    g(162, "SymLoadModule");
    g(163, "SymLoadModule64");
    g(164, "SymLoadModuleEx");
    g(165, "SymLoadModuleExW");
    g(166, "SymMatchFileName");
    g(167, "SymMatchFileNameW");
    g(168, "SymMatchString");
    g(169, "SymMatchStringA");
    g(170, "SymMatchStringW");
    g(171, "SymNext");
    g(172, "SymNextW");
    g(173, "SymPrev");
    g(174, "SymPrevW");
    g(175, "SymQueryInlineTrace");
    g(176, "SymRefreshModuleList");
    g(177, "SymRegisterCallback");
    g(178, "SymRegisterCallback64");
    g(179, "SymRegisterCallbackW64");
    g(180, "SymRegisterFunctionEntryCallback");
    g(181, "SymRegisterFunctionEntryCallback64");
    g(182, "SymSearch");
    g(183, "SymSearchW");
    g(184, "SymSetContext");
    g(185, "SymSetDiaSession");
    g(186, "SymSetExtendedOption");
    g(187, "SymSetHomeDirectory");
    g(188, "SymSetHomeDirectoryW");
    g(189, "SymSetOptions");
    g(190, "SymSetParentWindow");
    g(191, "SymSetScopeFromAddr");
    g(192, "SymSetScopeFromIndex");
    g(193, "SymSetScopeFromInlineContext");
    g(194, "SymSetSearchPath");
    g(195, "SymSetSearchPathW");
    g(196, "SymSrvDeltaName");
    g(197, "SymSrvDeltaNameW");
    g(198, "SymSrvGetFileIndexInfo");
    g(199, "SymSrvGetFileIndexInfoW");
    g(200, "SymSrvGetFileIndexString");
    g(201, "SymSrvGetFileIndexStringW");
    g(202, "SymSrvGetFileIndexes");
    g(203, "SymSrvGetFileIndexesW");
    g(204, "SymSrvGetSupplement");
    g(205, "SymSrvGetSupplementW");
    g(206, "SymSrvIsStore");
    g(207, "SymSrvIsStoreW");
    g(208, "SymSrvStoreFile");
    g(209, "SymSrvStoreFileW");
    g(210, "SymSrvStoreSupplement");
    g(211, "SymSrvStoreSupplementW");
    g(212, "SymUnDName");
    g(213, "SymUnDName64");
    g(214, "SymUnloadModule");
    g(215, "SymUnloadModule64");
    g(216, "UnDecorateSymbolName");
    g(217, "UnDecorateSymbolNameW");
    g(218, "UnmapDebugInformation");
    g(219, "WinDbgExtensionDllInit");
    g(220, "_EFN_DumpImage");
    g(221, "block");
    g(222, "chksym");
    g(223, "dbghelp");
    g(224, "dh");
    g(225, "fptr");
    g(226, "homedir");
    g(227, "inlinedbg");
    g(228, "itoldyouso");
    g(229, "lmi");
    g(230, "lminfo");
    g(231, "omap");
    g(232, "optdbgdump");
    g(233, "optdbgdumpaddr");
    g(234, "srcfiles");
    g(235, "stack_force_ebp");
    g(236, "stackdbg");
    g(237, "sym");
    g(238, "symsrv");
    g(239, "vc7fpo");
#   undef g

    InterlockedIncrement(&initdone);
    after_init();
}

//internalfn
//void die(char const* title)
//{
//    char const* buf = 0;
//    u32 nchars =
//        FormatMessageA(
//            FORMAT_MESSAGE_ALLOCATE_BUFFER |
//            FORMAT_MESSAGE_FROM_SYSTEM |
//            FORMAT_MESSAGE_IGNORE_INSERTS,
//            0, GetLastError(),
//            MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
//            (char*)&buf, 0, 0
//        );
//
//    if (!nchars) {
//        buf = "(could not format error)";
//    }
//
//    MessageBoxA(0, buf, title, MB_OK | MB_ICONERROR);
//    TerminateProcess(GetCurrentProcess(), 1);
//}

b32 APIENTRY DllMain(
    HMODULE hmodule,
    u32 reason,
    void* res)
{
    (void)res;

    DisableThreadLibraryCalls(hmodule);
    hthis = hmodule;

    switch (reason)
    {
        case DLL_PROCESS_ATTACH:
            CreateThread(
                0, 0,
                (LPTHREAD_START_ROUTINE)init,
                0, 0, 0
            );
            at_dll_load();
            break;

        case DLL_PROCESS_DETACH:
            if (hdll) {
                FreeLibrary(hdll);
            }
            at_dll_unload();
    }

    return 1;
}
