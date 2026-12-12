#include <Windows.h>
#include "Detours/detours.h"
#include <dsound.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include "SafeRelease.h"
#include "MMDeviceEnumeratorWrapper.h"
#include <intrin.h>
#include <psapi.h>

#pragma comment (lib,"dsound.lib")

extern DWORD tlsSlot;

#if _WIN64
#pragma comment (lib,"MMDevAPI_x86.lib"
#else
#pragma comment (lib,"MMDevAPI_x64.lib")
#endif

typedef HRESULT(WINAPI* DllGetClassObject_Func)(REFCLSID rclsid, REFIID riid, LPVOID* ppv);
DllGetClassObject_Func RealDllGetClassObject = NULL;

typedef HRESULT(WINAPI* DirectSoundCreate8_Func)(_In_opt_ LPCGUID pcGuidDevice, _Outptr_ LPDIRECTSOUND8* ppDS8, _Pre_null_ LPUNKNOWN pUnkOuter);
DirectSoundCreate8_Func RealDirectSoundCreate8 = DirectSoundCreate8;

typedef HRESULT(WINAPI* DirectSoundCreate_Func)(_In_opt_ LPCGUID pcGuidDevice, _Outptr_ LPDIRECTSOUND* ppDS, _Pre_null_ LPUNKNOWN pUnkOuter);
DirectSoundCreate_Func RealDirectSoundCreate = DirectSoundCreate;

const GUID DSDEVID_DefaultVoicePlayback = { 0xdef00002,0x9c6d,0x47ed,{0xaa,0xf1,0x4d,0xda,0x8f,0x2b,0x5c,0x03} };

HRESULT WINAPI DirectSoundCreate8_Detour(_In_opt_ LPCGUID pcGuidDevice, _Outptr_ LPDIRECTSOUND8* ppDS8, _Pre_null_ LPUNKNOWN pUnkOuter)
{
    //replace the device GUID with NULL to get a device which auto-switches, except for voice playback device
    if (pcGuidDevice == NULL || *pcGuidDevice != DSDEVID_DefaultVoicePlayback)
    {
        pcGuidDevice = NULL;
    }
    return RealDirectSoundCreate8(pcGuidDevice, ppDS8, pUnkOuter);
}

HRESULT WINAPI DirectSoundCreate_Detour(_In_opt_ LPCGUID pcGuidDevice, _Outptr_ LPDIRECTSOUND* ppDS, _Pre_null_ LPUNKNOWN pUnkOuter)
{
    //replace the device GUID with NULL to get a device which auto-switches, except for voice playback device
    if (pcGuidDevice == NULL || *pcGuidDevice != DSDEVID_DefaultVoicePlayback)
    {
        pcGuidDevice = NULL;
    }
    return RealDirectSoundCreate(pcGuidDevice, ppDS, pUnkOuter);
}

void GetMessage_Detour_Common(LPMSG lpMsg)
{
    if (lpMsg->message >= WM_USER && lpMsg->message <= WM_USER + 5)
    {
        if (lpMsg->wParam == 0xBABE ||
            lpMsg->wParam < 0x4000 ||
            IsBadReadPtr((const void*)(lpMsg->wParam), 4) || 
            (lpMsg->message != WM_USER + 5 && IsBadReadPtr((const void*)(lpMsg->lParam), 4)))
        {
            *lpMsg = {};
        }
    }
}
BOOL WINAPI GetMessageA_Detour(_Out_ LPMSG lpMsg, _In_opt_ HWND hWnd, _In_ UINT wMsgFilterMin, _In_ UINT wMsgFilterMax)
{
    BOOL returnValue = GetMessageA(lpMsg, hWnd, wMsgFilterMin, wMsgFilterMax);
    GetMessage_Detour_Common(lpMsg);
    return returnValue;
}
BOOL WINAPI GetMessageW_Detour(_Out_ LPMSG lpMsg, _In_opt_ HWND hWnd, _In_ UINT wMsgFilterMin, _In_ UINT wMsgFilterMax)
{
    BOOL returnValue = GetMessageW(lpMsg, hWnd, wMsgFilterMin, wMsgFilterMax);
    GetMessage_Detour_Common(lpMsg);
    return returnValue;
}
bool haveRunOpenALCheck = false;

void* memmem(const void* buffer, size_t bufferSize, const void* lookFor, size_t lookForSize)
{
    if (!lookForSize) return NULL;
    if (bufferSize < lookForSize) return NULL;

    unsigned char firstChar = *(const unsigned char*)lookFor;
    const unsigned char* currentPosition = (const unsigned char*)buffer;
    size_t remainingBytes = bufferSize;

    while (lookForSize <= remainingBytes)
    {
        currentPosition = (const unsigned char*)memchr(currentPosition, firstChar, remainingBytes - lookForSize + 1);
        if (currentPosition == NULL)
        {
            break;
        }
        if (memcmp(currentPosition, lookFor, lookForSize) == 0)
        {
            return (void*)currentPosition;
        }
        currentPosition++;
        remainingBytes = bufferSize - (size_t)(currentPosition - (const unsigned char*)buffer);
    }
    return NULL;
}

void TryPatchOpenAL()
{
    if (haveRunOpenALCheck)
    {
        return;
    }
    haveRunOpenALCheck = true;
    PVOID backtrace[62];
    int stackCount = CaptureStackBackTrace(0, ARRAYSIZE(backtrace), &backtrace[0], NULL);
    for (int i = 0; i < stackCount; i++)
    {
        HMODULE module = NULL;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCWSTR)backtrace[i], &module);
        if (module != NULL)
        {
            typedef const char* (__cdecl* alGetString_Func)(int);
            alGetString_Func _alGetString = (alGetString_Func)GetProcAddress(module, "alGetString");
            if (_alGetString != NULL)
            {
                MODULEINFO moduleInfo;
                BOOL moduleInformationOkay = GetModuleInformation(GetCurrentProcess(), module, &moduleInfo, sizeof(moduleInfo));
                if (moduleInformationOkay)
                {
                    const char lookFor[] = "1.1 ALSOFT 1.1";
                    void* foundAt = memmem(module, moduleInfo.SizeOfImage, lookFor, ARRAYSIZE(lookFor) - 1);
                    if (foundAt != NULL)
                    {
                        //buggy version founnd, patch export address for GetMessage
                        void ReplaceImport(LPCSTR dllNameToMatch, LPCSTR functionNameToMatch, HMODULE targetModule, FARPROC replacement);
                        ReplaceImport("USER32.dll", "GetMessageA", module, (FARPROC)GetMessageA_Detour);
                        ReplaceImport("USER32.dll", "GetMessageW", module, (FARPROC)GetMessageW_Detour);
                        return;
                    }
                }
            }
        }
    }
}

HRESULT WINAPI DllGetClassObject_Detour(REFCLSID rclsid, REFIID riid, LPVOID* ppv)
{
    if (rclsid == CLSID_MMDeviceEnumerator && riid == IID_IClassFactory && ppv != NULL)
    {
        //workaround for openal_soft bugs in versions before 1.20.0
        TryPatchOpenAL();
        ClassFactoryWrapper* classFactoryWrapper = GetClassFactoryWrapper(NULL);
        if (classFactoryWrapper != NULL)
        {
            *ppv = classFactoryWrapper;
            return S_OK;
        }
    }
    HRESULT hr;
    hr = RealDllGetClassObject(rclsid, riid, ppv);
    if (SUCCEEDED(hr) && rclsid == CLSID_MMDeviceEnumerator && riid == IID_IClassFactory)
    {
        *ppv = GetClassFactoryWrapper(*(IClassFactory**)ppv);
    }
    return hr;
}

void InstallDetours()
{
    LONG value;
    HMODULE hModule;
	
	//For DLLS still delay loading, chatgpt suggested looking at the export address instead of calling the functions
	hModule = GetModuleHandleA("dsound.dll");
	RealDirectSoundCreate = (DirectSoundCreate_Func)GetProcAddress(hModule, "DirectSoundCreate");
	RealDirectSoundCreate8 = (DirectSoundCreate8_Func)GetProcAddress(hModule, "DirectSoundCreate8");
    hModule = GetModuleHandleA("MMDevApi.dll");
    RealDllGetClassObject = (DllGetClassObject_Func)GetProcAddress(hModule, "DllGetClassObject");
	value = DetourUpdateThread(GetCurrentThread());
    value = DetourTransactionBegin();
    value = DetourAttach(&(PVOID&)RealDllGetClassObject, DllGetClassObject_Detour);
    value = DetourAttach(&(PVOID&)RealDirectSoundCreate, DirectSoundCreate_Detour);
    value = DetourAttach(&(PVOID&)RealDirectSoundCreate8, DirectSoundCreate8_Detour);
    value = DetourTransactionCommit();
}

void RemoveDetours()
{
    LONG value;
    value = DetourUpdateThread(GetCurrentThread());
    value = DetourTransactionBegin();
    value = DetourDetach(&(PVOID&)RealDllGetClassObject, DllGetClassObject_Detour);
    value = DetourDetach(&(PVOID&)RealDirectSoundCreate, DirectSoundCreate_Detour);
    value = DetourDetach(&(PVOID&)RealDirectSoundCreate8, DirectSoundCreate8_Detour);
    value = DetourTransactionCommit();

    //CleanupWrappers();
}
