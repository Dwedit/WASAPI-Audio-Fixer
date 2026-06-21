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
FARPROC original_funcs[21];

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
    g(0, "WldpAddDeveloperCertificateForDynamicCodeTrust");
    g(1, "WldpCheckDeviceEncryptionNotStarted");
    g(2, "WldpCheckRetailConfiguration");
    g(3, "WldpCheckSecurityWatermarkState");
    g(4, "WldpCheckWcosDeviceEncryptionSecure");
    g(5, "WldpDisableDeveloperMode");
    g(6, "WldpEnableDeveloperMode");
    g(7, "WldpGetLockdownPolicy");
    g(8, "WldpIsAllowedEntryPoint");
    g(9, "WldpIsAppApprovedByPolicy");
    g(10, "WldpIsClassInApprovedList");
    g(11, "WldpIsDebugAllowed");
    g(12, "WldpIsDynamicCodePolicyEnabled");
    g(13, "WldpQueryDynamicCodeTrust");
    g(14, "WldpQuerySecurityPolicy");
    g(15, "WldpQueryWindowsLockdownMode");
    g(16, "WldpQueryWindowsLockdownRestriction");
    g(17, "WldpResetSecurityWatermarkState");
    g(18, "WldpSetDynamicCodeTrust");
    g(19, "WldpSetDynamicCodeTrust2");
    g(20, "WldpSetWindowsLockdownRestriction");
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
