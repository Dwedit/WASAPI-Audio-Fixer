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
FARPROC original_funcs[48];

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
    g(0, "PdcAcquireRwLockExclusive");
    g(1, "PdcActivationClientActivityRequest");
    g(2, "PdcActivationClientRegister");
    g(3, "PdcActivationClientUnregister");
    g(4, "PdcAllocate");
    g(5, "PdcFree");
    g(6, "PdcNotificationClientAcknowledge");
    g(7, "PdcNotificationClientRegister");
    g(8, "PdcNotificationClientUnregister");
    g(9, "PdcPortClose");
    g(10, "PdcPortOpen");
    g(11, "PdcPortSendMessage");
    g(12, "PdcPortSendMessageSynchronously");
    g(13, "PdcPpmProfileClientRegister");
    g(14, "PdcPpmProfileClientUnregister");
    g(15, "PdcPpmProfileDisable");
    g(16, "PdcPpmProfileEnable");
    g(17, "PdcReleaseRwLockExclusive");
    g(18, "PdcResiliencyClientAcknowledge");
    g(19, "PdcResiliencyClientRegister");
    g(20, "PdcResiliencyClientUnregister");
    g(21, "PdcRwLockInitialize");
    g(22, "PdcSignalClientPulse");
    g(23, "PdcSignalClientRegister");
    g(24, "PdcSignalClientSetActive");
    g(25, "PdcSignalClientUnregister");
    g(26, "PdcSleep");
    g(27, "PdcTaskClientRegister");
    g(28, "PdcTaskClientRequest");
    g(29, "PdcTaskClientUnregister");
    g(30, "Pdcv2ActivationClientActivate");
    g(31, "Pdcv2ActivationClientDeactivate");
    g(32, "Pdcv2ActivationClientRegister");
    g(33, "Pdcv2ActivationClientRenewActivation");
    g(34, "Pdcv2ActivationClientSetBrokeredProcessId");
    g(35, "Pdcv2ActivationClientUnregister");
    g(36, "SleepstudyHelperBlockerActiveDereference");
    g(37, "SleepstudyHelperBlockerActiveReference");
    g(38, "SleepstudyHelperBuildBlocker");
    g(39, "SleepstudyHelperCreateBlockerFromGuid");
    g(40, "SleepstudyHelperCreateLibrary");
    g(41, "SleepstudyHelperDestroyBlocker");
    g(42, "SleepstudyHelperDestroyBlockerBuilder");
    g(43, "SleepstudyHelperDestroyLibrary");
    g(44, "SleepstudyHelperGetBlockerGuid");
    g(45, "SleepstudyHelperSetBlockerFriendlyName");
    g(46, "SleepstudyHelperSetBlockerParentHandle");
    g(47, "SleepstudyHelperSetBlockerVisible");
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
