#pragma once
#include <windows.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <combaseapi.h>

class MMDeviceEnumeratorWrapper : public IMMDeviceEnumerator
{
    ULONG refCount;
    IMMDeviceEnumerator* enumerator;
public:
    ~MMDeviceEnumeratorWrapper();
    MMDeviceEnumeratorWrapper(IMMDeviceEnumerator* enumerator);

    virtual ULONG WINAPI AddRef();
    virtual ULONG WINAPI Release();
    virtual HRESULT WINAPI QueryInterface(REFIID riid, _COM_Outptr_ void __RPC_FAR* __RPC_FAR* ppvObject);
    virtual HRESULT WINAPI EnumAudioEndpoints(_In_ EDataFlow dataFlow, _In_  DWORD dwStateMask, _Out_  IMMDeviceCollection** ppDevices);
    virtual HRESULT WINAPI GetDefaultAudioEndpoint(_In_  EDataFlow dataFlow, ERole role, _Out_ IMMDevice** ppEndpoint);
    virtual HRESULT WINAPI GetDevice(_In_  LPCWSTR pwstrId, _Out_  IMMDevice** ppDevice);
    virtual HRESULT WINAPI RegisterEndpointNotificationCallback(_In_  IMMNotificationClient* pClient);
    virtual HRESULT WINAPI UnregisterEndpointNotificationCallback(_In_  IMMNotificationClient* pClient);
};

class MMDeviceCollectionWrapper : public IMMDeviceCollection
{
    ULONG refCount;
    IMMDeviceCollection* collection;
public:
    ~MMDeviceCollectionWrapper();
    MMDeviceCollectionWrapper(IMMDeviceCollection* collection);

    virtual ULONG WINAPI AddRef();
    virtual ULONG WINAPI Release();
    virtual HRESULT WINAPI QueryInterface(REFIID riid, _COM_Outptr_ void __RPC_FAR* __RPC_FAR* ppvObject);

    virtual HRESULT WINAPI GetCount(_Out_  UINT* pcDevices);
    virtual HRESULT WINAPI Item(_In_  UINT nDevice, _Out_  IMMDevice** ppDevice);
};

class MMDeviceWrapper : public IMMDevice
{
    ULONG refCount;
    IMMDevice* device;
public:
    ~MMDeviceWrapper();
    MMDeviceWrapper(IMMDevice* device);
    virtual ULONG WINAPI AddRef();
    virtual ULONG WINAPI Release();
    virtual HRESULT WINAPI QueryInterface(REFIID riid, _COM_Outptr_ void __RPC_FAR* __RPC_FAR* ppvObject);

    virtual HRESULT WINAPI Activate(_In_  REFIID iid, _In_  DWORD dwClsCtx, _In_opt_  PROPVARIANT* pActivationParams, _Out_  void** ppInterface);
    virtual HRESULT WINAPI OpenPropertyStore(_In_  DWORD stgmAccess, _Out_  IPropertyStore** ppProperties);
    virtual HRESULT WINAPI GetId(_Outptr_  LPWSTR* ppstrId);
    virtual HRESULT WINAPI GetState(_Out_  DWORD* pdwState);
};

HRESULT WINAPI CreateDefaultAudioClient(IAudioClient** audioClient);
HRESULT WINAPI CreateDeviceEnumeratorWrapper(MMDeviceEnumeratorWrapper** deviceEnumeratorWrapper);
MMDeviceWrapper* CreateDeviceWrapper(IMMDevice* device);
MMDeviceCollectionWrapper* CreateDeviceCollectionWrapper(IMMDeviceCollection* collection);
