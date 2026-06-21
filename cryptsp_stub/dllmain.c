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
FARPROC original_funcs[65];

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
    g(0, "CheckSignatureInFile");
    g(1, "CryptAcquireContextA");
    g(2, "CryptAcquireContextW");
    g(3, "CryptContextAddRef");
    g(4, "CryptCreateHash");
    g(5, "CryptDecrypt");
    g(6, "CryptDeriveKey");
    g(7, "CryptDestroyHash");
    g(8, "CryptDestroyKey");
    g(9, "CryptDuplicateHash");
    g(10, "CryptDuplicateKey");
    g(11, "CryptEncrypt");
    g(12, "CryptEnumProviderTypesA");
    g(13, "CryptEnumProviderTypesW");
    g(14, "CryptEnumProvidersA");
    g(15, "CryptEnumProvidersW");
    g(16, "CryptExportKey");
    g(17, "CryptGenKey");
    g(18, "CryptGenRandom");
    g(19, "CryptGetDefaultProviderA");
    g(20, "CryptGetDefaultProviderW");
    g(21, "CryptGetHashParam");
    g(22, "CryptGetKeyParam");
    g(23, "CryptGetProvParam");
    g(24, "CryptGetUserKey");
    g(25, "CryptHashData");
    g(26, "CryptHashSessionKey");
    g(27, "CryptImportKey");
    g(28, "CryptReleaseContext");
    g(29, "CryptSetHashParam");
    g(30, "CryptSetKeyParam");
    g(31, "CryptSetProvParam");
    g(32, "CryptSetProviderA");
    g(33, "CryptSetProviderExA");
    g(34, "CryptSetProviderExW");
    g(35, "CryptSetProviderW");
    g(36, "CryptSignHashA");
    g(37, "CryptSignHashW");
    g(38, "CryptVerifySignatureA");
    g(39, "CryptVerifySignatureW");
    g(40, "SystemFunction006");
    g(41, "SystemFunction007");
    g(42, "SystemFunction008");
    g(43, "SystemFunction009");
    g(44, "SystemFunction010");
    g(45, "SystemFunction011");
    g(46, "SystemFunction012");
    g(47, "SystemFunction013");
    g(48, "SystemFunction014");
    g(49, "SystemFunction015");
    g(50, "SystemFunction016");
    g(51, "SystemFunction018");
    g(52, "SystemFunction020");
    g(53, "SystemFunction021");
    g(54, "SystemFunction022");
    g(55, "SystemFunction023");
    g(56, "SystemFunction024");
    g(57, "SystemFunction025");
    g(58, "SystemFunction026");
    g(59, "SystemFunction027");
    g(60, "SystemFunction030");
    g(61, "SystemFunction031");
    g(62, "SystemFunction032");
    g(63, "SystemFunction033");
    g(64, "SystemFunction035");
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
