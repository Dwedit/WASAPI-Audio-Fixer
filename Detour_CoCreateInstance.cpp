#include <Windows.h>
#include "Detours/detours.h"
#include <dsound.h>

#define EXECUTE_DUMMY_CODE 0

#pragma comment (lib,"dsound.lib")

extern DWORD tlsSlot;

typedef HRESULT(WINAPI* CoCreateInstance_Func)(REFCLSID rclsid, LPUNKNOWN pUnkOuter, DWORD dwClsContext, REFIID riid, _COM_Outptr_ _At_(*ppv, _Post_readable_size_(_Inexpressible_(varies))) LPVOID  FAR* ppv);
CoCreateInstance_Func RealCoCreateInstance = &CoCreateInstance;

typedef HRESULT(WINAPI* DirectSoundCreate8_Func)(_In_opt_ LPCGUID pcGuidDevice, _Outptr_ LPDIRECTSOUND8* ppDS8, _Pre_null_ LPUNKNOWN pUnkOuter);
DirectSoundCreate8_Func RealDirectSoundCreate8 = DirectSoundCreate8;

typedef HRESULT(WINAPI* DirectSoundCreate_Func)(_In_opt_ LPCGUID pcGuidDevice, _Outptr_ LPDIRECTSOUND* ppDS, _Pre_null_ LPUNKNOWN pUnkOuter);
DirectSoundCreate_Func RealDirectSoundCreate = DirectSoundCreate;


EXTERN_C HRESULT WINAPI CoCreateInstance_Replacement(REFCLSID rclsid, LPUNKNOWN pUnkOuter, DWORD dwClsContext, REFIID riid, _COM_Outptr_ _At_(*ppv, _Post_readable_size_(_Inexpressible_(varies))) LPVOID  FAR* ppv);

HRESULT WINAPI CoCreateInstance_Detour(REFCLSID rclsid, LPUNKNOWN pUnkOuter, DWORD dwClsContext, REFIID riid,
    _COM_Outptr_ _At_(*ppv, _Post_readable_size_(_Inexpressible_(varies))) LPVOID  FAR* ppv)
{
    //forward to CoCreateInstance_Replacement, but ensure that any nested call goes to the real version
    LPVOID value = TlsGetValue(tlsSlot);
    if (value == 0)
    {
        TlsSetValue(tlsSlot, (LPVOID)1);
        HRESULT hr = CoCreateInstance_Replacement(rclsid, pUnkOuter, dwClsContext, riid, ppv);
        TlsSetValue(tlsSlot, (LPVOID)0);
        return hr;
    }
    else
    {
        return RealCoCreateInstance(rclsid, pUnkOuter, dwClsContext, riid, ppv);
    }
}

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

void InstallDetours()
{
    LONG value;
#if EXECUTE_DUMMY_CODE
    //Force CoCreateInstance to be available (delay loading) by attempting to call it
    __try
    {
        CoCreateInstance(IID_NULL, NULL, 0, IID_NULL, NULL);
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {

    }
    //force DirectSound to be available (delay loading) by attempting to call it
    //Under some circumstances, DirectSound itself might be loading the DLL which calls this.
    //This will cause it to read from a NULL pointer.
    __try
    {
        DirectSoundCreate(&IID_NULL, NULL, NULL);
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {

    }
    __try
    {
        DirectSoundCreate8(&IID_NULL, NULL, NULL);
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {

    }
#else
	//For DLLS still delay loading, chatgpt suggested looking at the export address instead of calling the functions
	HMODULE hModule = GetModuleHandleA("OLE32.DLL");
	RealCoCreateInstance = (CoCreateInstance_Func)GetProcAddress(hModule, "CoCreateInstance");
	hModule = GetModuleHandleA("dsound.dll");
	RealDirectSoundCreate = (DirectSoundCreate_Func)GetProcAddress(hModule, "DirectSoundCreate");
	RealDirectSoundCreate8 = (DirectSoundCreate8_Func)GetProcAddress(hModule, "DirectSoundCreate8");
#endif
	value = DetourUpdateThread(GetCurrentThread());
    value = DetourTransactionBegin();
    value = DetourAttach(&(PVOID&)RealCoCreateInstance, CoCreateInstance_Detour);
    value = DetourAttach(&(PVOID&)RealDirectSoundCreate, DirectSoundCreate_Detour);
    value = DetourAttach(&(PVOID&)RealDirectSoundCreate8, DirectSoundCreate8_Detour);
    value = DetourTransactionCommit();
}

void RemoveDetours()
{
    LONG value;
    value = DetourUpdateThread(GetCurrentThread());
    value = DetourTransactionBegin();
    value = DetourDetach(&(PVOID&)RealCoCreateInstance, CoCreateInstance_Detour);
    value = DetourDetach(&(PVOID&)RealDirectSoundCreate, DirectSoundCreate_Detour);
    value = DetourDetach(&(PVOID&)RealDirectSoundCreate8, DirectSoundCreate8_Detour);
    value = DetourTransactionCommit();
}
