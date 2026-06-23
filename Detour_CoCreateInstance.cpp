#include <Windows.h>
#include "Detours/detours.h"
#include <dsound.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include "SafeRelease.h"
#include "MMDeviceEnumeratorWrapper.h"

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

//CRITICAL_SECTION dllGetClassObjectCriticalSection;
//bool haveHookedMMDevice = false;

HRESULT WINAPI DllGetClassObject_Detour(REFCLSID rclsid, REFIID riid, LPVOID* ppv)
{
    if (rclsid == CLSID_MMDeviceEnumerator && riid == IID_IClassFactory && ppv != NULL)
    {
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
}
