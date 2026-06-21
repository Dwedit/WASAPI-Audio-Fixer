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
FARPROC original_funcs[44];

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
    g(0, "HidD_FlushQueue");
    g(1, "HidD_FreePreparsedData");
    g(2, "HidD_GetAttributes");
    g(3, "HidD_GetConfiguration");
    g(4, "HidD_GetFeature");
    g(5, "HidD_GetHidGuid");
    g(6, "HidD_GetIndexedString");
    g(7, "HidD_GetInputReport");
    g(8, "HidD_GetManufacturerString");
    g(9, "HidD_GetMsGenreDescriptor");
    g(10, "HidD_GetNumInputBuffers");
    g(11, "HidD_GetPhysicalDescriptor");
    g(12, "HidD_GetPreparsedData");
    g(13, "HidD_GetProductString");
    g(14, "HidD_GetSerialNumberString");
    g(15, "HidD_Hello");
    g(16, "HidD_SetConfiguration");
    g(17, "HidD_SetFeature");
    g(18, "HidD_SetNumInputBuffers");
    g(19, "HidD_SetOutputReport");
    g(20, "HidP_GetButtonCaps");
    g(21, "HidP_GetCaps");
    g(22, "HidP_GetData");
    g(23, "HidP_GetExtendedAttributes");
    g(24, "HidP_GetLinkCollectionNodes");
    g(25, "HidP_GetScaledUsageValue");
    g(26, "HidP_GetSpecificButtonCaps");
    g(27, "HidP_GetSpecificValueCaps");
    g(28, "HidP_GetUsageValue");
    g(29, "HidP_GetUsageValueArray");
    g(30, "HidP_GetUsages");
    g(31, "HidP_GetUsagesEx");
    g(32, "HidP_GetValueCaps");
    g(33, "HidP_InitializeReportForID");
    g(34, "HidP_MaxDataListLength");
    g(35, "HidP_MaxUsageListLength");
    g(36, "HidP_SetData");
    g(37, "HidP_SetScaledUsageValue");
    g(38, "HidP_SetUsageValue");
    g(39, "HidP_SetUsageValueArray");
    g(40, "HidP_SetUsages");
    g(41, "HidP_TranslateUsagesToI8042ScanCodes");
    g(42, "HidP_UnsetUsages");
    g(43, "HidP_UsageListDifference");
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
