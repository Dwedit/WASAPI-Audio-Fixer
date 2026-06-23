#include <windows.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include "MMDeviceEnumeratorWrapper.h"
#include "SafeRelease.h"

#pragma comment(lib, "Mmdevapi.lib")
#if _WIN64
#pragma comment (lib,"MMDevAPI_x86.lib"
#else
#pragma comment (lib,"MMDevAPI_x64.lib")
#endif

UINT_PTR classFactoryWrapperMem[(sizeof(ClassFactoryWrapper) + sizeof(UINT_PTR) - 1) / sizeof(UINT_PTR)];
UINT_PTR mmDeviceEnumeratorWrapperMem[(sizeof(MMDeviceCollectionWrapper) + sizeof(UINT_PTR) - 1) / sizeof(UINT_PTR)];
ClassFactoryWrapper *classFactoryWrapperInstance;
MMDeviceEnumeratorWrapper *mmDeviceEnumeratorWrapperInstance;

extern DWORD tlsSlot;

//inline void* operator new(size_t size) noexcept
//{
//    return HeapAlloc(GetProcessHeap(), 0, size);
//}
//
inline void* operator new(size_t _Size, _Writable_bytes_(_Size) void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}
//
//void operator delete(void* _Block) noexcept
//{
//    HeapFree(GetProcessHeap(), 0, _Block);
//}

ClassFactoryWrapper::~ClassFactoryWrapper()
{
    SafeRelease(classFactory);
}

ClassFactoryWrapper::ClassFactoryWrapper(IClassFactory* classFactory)
{
    this->refCount = 1;
    this->classFactory = classFactory;
}

//ClassFactoryWrapper* CreateClassFactoryWrapper(IClassFactory* classFactory)
//{
//    if (classFactory == NULL) return NULL;
//    LPVOID mem = HeapAlloc(GetProcessHeap(), 0, sizeof(ClassFactoryWrapper));
//    ClassFactoryWrapper* pWrapper = new (mem) ClassFactoryWrapper(classFactory);
//    return pWrapper;
//}

ClassFactoryWrapper* GetClassFactoryWrapper(IClassFactory* classFactory)
{
    if (classFactoryWrapperInstance == NULL)
    {
        if (classFactory == NULL) return NULL;
        LPVOID mem = classFactoryWrapperMem;
        classFactoryWrapperInstance = new (mem) ClassFactoryWrapper(classFactory);
    }
    classFactoryWrapperInstance->AddRef();
    return classFactoryWrapperInstance;
}

ULONG WINAPI ClassFactoryWrapper::AddRef()
{
    return InterlockedIncrement(&refCount);
}

ULONG WINAPI ClassFactoryWrapper::Release()
{
    ULONG val = InterlockedDecrement(&refCount);
    if (val == 0)
    {
        this->~ClassFactoryWrapper();
        classFactoryWrapperInstance = NULL;
        //HeapFree(GetProcessHeap(), 0, this);
    }
    return val;
}

HRESULT WINAPI ClassFactoryWrapper::QueryInterface(REFIID riid, _COM_Outptr_ void __RPC_FAR* __RPC_FAR* ppvObject)
{
    if (riid == IID_IUnknown || riid == IID_IClassFactory)
    {
        *ppvObject = this;
        AddRef();
        return S_OK;
    }
    else
    {
        return classFactory->QueryInterface(riid, ppvObject);
    }
    *ppvObject = NULL;
    return E_NOINTERFACE;
}

HRESULT WINAPI ClassFactoryWrapper::CreateInstance(_In_opt_  IUnknown* pUnkOuter, _In_  REFIID riid, _COM_Outptr_  void** ppvObject)
{
    if (riid == IID_IMMDeviceEnumerator && ppvObject != NULL)
    {
        MMDeviceEnumeratorWrapper* wrapper = GetMMDeviceEnumeratorWrapper(NULL);
        if (wrapper != NULL)
        {
            *ppvObject = wrapper;
            return S_OK;
        }
    }
    HRESULT hr = this->classFactory->CreateInstance(pUnkOuter, riid, ppvObject);
    if (SUCCEEDED(hr))
    {
        if (riid == IID_IMMDeviceEnumerator)
        {
            MMDeviceEnumeratorWrapper* wrapper = GetMMDeviceEnumeratorWrapper(*(IMMDeviceEnumerator**)ppvObject);
            *ppvObject = wrapper;
        }
    }
    return hr;
}
HRESULT WINAPI ClassFactoryWrapper::LockServer(BOOL fLock)
{
    return this->classFactory->LockServer(fLock);
}

MMDeviceEnumeratorWrapper::~MMDeviceEnumeratorWrapper()
{
    SafeRelease(enumerator);
}

MMDeviceEnumeratorWrapper::MMDeviceEnumeratorWrapper(IMMDeviceEnumerator* enumerator)
{
    this->refCount = 1;
    this->enumerator = enumerator;
}

//MMDeviceEnumeratorWrapper* CreateMMDeviceEnumeratorWrapper(IMMDeviceEnumerator* deviceEnumerator)
//{
//    MMDeviceEnumeratorWrapper* deviceEnumeratorWrapper;
//    LPVOID mem = HeapAlloc(GetProcessHeap(), 0, sizeof(MMDeviceEnumeratorWrapper));
//    deviceEnumeratorWrapper = new (mem) MMDeviceEnumeratorWrapper(deviceEnumerator);
//    return deviceEnumeratorWrapper;
//}

MMDeviceEnumeratorWrapper* GetMMDeviceEnumeratorWrapper(IMMDeviceEnumerator* deviceEnumerator)
{
    if (mmDeviceEnumeratorWrapperInstance == NULL)
    {
        if (deviceEnumerator == NULL) return NULL;
        LPVOID mem = mmDeviceEnumeratorWrapperMem;
        mmDeviceEnumeratorWrapperInstance = new (mem) MMDeviceEnumeratorWrapper(deviceEnumerator);
    }
    mmDeviceEnumeratorWrapperInstance->AddRef();
    return mmDeviceEnumeratorWrapperInstance;
}

ULONG WINAPI MMDeviceEnumeratorWrapper::AddRef()
{
    return InterlockedIncrement(&refCount);
}

ULONG WINAPI MMDeviceEnumeratorWrapper::Release()
{
    ULONG val = InterlockedDecrement(&refCount);
    if (val == 0)
    {
        this->~MMDeviceEnumeratorWrapper();
        mmDeviceEnumeratorWrapperInstance = NULL;
        //HeapFree(GetProcessHeap(), 0, this);
    }
    return val;
}

HRESULT WINAPI MMDeviceEnumeratorWrapper::QueryInterface(REFIID riid, _COM_Outptr_ void __RPC_FAR* __RPC_FAR* ppvObject)
{
    if (riid == IID_IUnknown || riid == IID_IMMDeviceEnumerator)
    {
        *ppvObject = this;
        AddRef();
        return S_OK;
    }
    else
    {
        return enumerator->QueryInterface(riid, ppvObject);
    }
    *ppvObject = NULL;
    return E_NOINTERFACE;
}

HRESULT WINAPI MMDeviceEnumeratorWrapper::EnumAudioEndpoints(_In_ EDataFlow dataFlow, _In_  DWORD dwStateMask, _Out_  IMMDeviceCollection** ppDevices)
{
    if (dataFlow == EDataFlow::eRender)
    {
        IMMDeviceCollection* collection;
        HRESULT hr = enumerator->EnumAudioEndpoints(dataFlow, dwStateMask, &collection);
        if (SUCCEEDED(hr))
        {
            *ppDevices = CreateMMDeviceCollectionWrapper(collection);
        }
        return hr;
    }
    return enumerator->EnumAudioEndpoints(dataFlow, dwStateMask, ppDevices);
}

HRESULT WINAPI MMDeviceEnumeratorWrapper::GetDefaultAudioEndpoint(_In_  EDataFlow dataFlow, ERole role, _Out_ IMMDevice** ppEndpoint)
{
    if (dataFlow == EDataFlow::eRender)
    {
        if (role == ERole::eConsole || role == ERole::eMultimedia)
        {
            IMMDevice* device;
            HRESULT hr = enumerator->GetDefaultAudioEndpoint(dataFlow, role, &device);
            if (SUCCEEDED(hr))
            {
                *ppEndpoint = CreateMMDeviceWrapper(device);
            }
            return hr;
        }
    }
    return enumerator->GetDefaultAudioEndpoint(dataFlow, role, ppEndpoint);
}

HRESULT WINAPI MMDeviceEnumeratorWrapper::GetDevice(_In_  LPCWSTR pwstrId, _Out_  IMMDevice** ppDevice)
{
    IMMDevice* device;
    HRESULT hr = enumerator->GetDevice(pwstrId, &device);
    if (SUCCEEDED(hr))
    {
        *ppDevice = CreateMMDeviceWrapper(device);
    }
    return hr;
    //return enumerator->GetDevice(pwstrId, ppDevice);
}

HRESULT WINAPI MMDeviceEnumeratorWrapper::RegisterEndpointNotificationCallback(_In_  IMMNotificationClient* pClient)
{
    return enumerator->RegisterEndpointNotificationCallback(pClient);
}

HRESULT WINAPI MMDeviceEnumeratorWrapper::UnregisterEndpointNotificationCallback(_In_  IMMNotificationClient* pClient)
{
    return enumerator->UnregisterEndpointNotificationCallback(pClient);
}

MMDeviceCollectionWrapper::~MMDeviceCollectionWrapper()
{
    SafeRelease(collection);
}

MMDeviceCollectionWrapper::MMDeviceCollectionWrapper(IMMDeviceCollection* collection)
{
    this->refCount = 1;
    this->collection = collection;
}

MMDeviceCollectionWrapper* CreateMMDeviceCollectionWrapper(IMMDeviceCollection* collection)
{
    if (collection == NULL) return NULL;
    //LPVOID mem = HeapAlloc(GetProcessHeap(), 0, sizeof(MMDeviceCollectionWrapper));
    MMDeviceCollectionWrapper* pWrapper = new MMDeviceCollectionWrapper(collection);
    return pWrapper;
}

ULONG WINAPI MMDeviceCollectionWrapper::AddRef()
{
    return InterlockedIncrement(&refCount);
}

ULONG WINAPI MMDeviceCollectionWrapper::Release()
{
    ULONG val = InterlockedDecrement(&refCount);
    if (val == 0)
    {
        delete this;
        //this->~MMDeviceCollectionWrapper();
        //HeapFree(GetProcessHeap(), 0, this);
    }
    return val;
}

HRESULT WINAPI MMDeviceCollectionWrapper::QueryInterface(REFIID riid, _COM_Outptr_ void __RPC_FAR* __RPC_FAR* ppvObject)
{
    if (riid == IID_IUnknown || riid == IID_IMMDeviceCollection)
    {
        *ppvObject = this;
        AddRef();
        return S_OK;
    }
    else
    {
        return collection->QueryInterface(riid, ppvObject);
    }
    *ppvObject = NULL;
    return E_NOINTERFACE;
}

HRESULT WINAPI MMDeviceCollectionWrapper::GetCount(_Out_  UINT* pcDevices)
{
    return collection->GetCount(pcDevices);
}

HRESULT WINAPI MMDeviceCollectionWrapper::Item(_In_  UINT nDevice, _Out_  IMMDevice** ppDevice)
{
    IMMDevice* device = NULL;
    HRESULT hr = collection->Item(nDevice, &device);
    if (SUCCEEDED(hr))
    {
        *ppDevice = CreateMMDeviceWrapper(device);
    }
    return hr;
}


MMDeviceWrapper::~MMDeviceWrapper()
{
    SafeRelease(device);
}
MMDeviceWrapper::MMDeviceWrapper(IMMDevice* device)
{
    this->refCount = 1;
    this->device = device;
}
MMDeviceWrapper* CreateMMDeviceWrapper(IMMDevice* device)
{
    if (device == NULL) return NULL;
    //LPVOID mem = HeapAlloc(GetProcessHeap(), 0, sizeof(MMDeviceWrapper));
    MMDeviceWrapper* pWrapper = new MMDeviceWrapper(device);
    return pWrapper;
}
ULONG WINAPI MMDeviceWrapper::AddRef()
{
    return InterlockedIncrement(&refCount);
}
ULONG WINAPI MMDeviceWrapper::Release()
{
    ULONG val = InterlockedDecrement(&refCount);
    if (val == 0)
    {
        delete this;
        //this->~MMDeviceWrapper();
        //HeapFree(GetProcessHeap(), 0, this);
    }
    return val;
}

HRESULT WINAPI MMDeviceWrapper::QueryInterface(REFIID riid, _COM_Outptr_ void __RPC_FAR* __RPC_FAR* ppvObject)
{
    if (riid == IID_IUnknown || riid == IID_IMMDevice)
    {
        *ppvObject = this;
        AddRef();
        return S_OK;
    }
    else
    {
        return device->QueryInterface(riid, ppvObject);
    }
    *ppvObject = NULL;
    return E_NOINTERFACE;
}

HRESULT WINAPI MMDeviceWrapper::Activate(_In_  REFIID iid, _In_  DWORD dwClsCtx, _In_opt_  PROPVARIANT* pActivationParams, _Out_  void** ppInterface)
{
    //if (iid == IID_IAudioClient ||
    //    iid == IID_IAudioClient2 ||
    //    iid == IID_IAudioClient3)
    {
        HRESULT hr = CreateDefaultAudioClient((IAudioClient**)ppInterface, iid, pActivationParams);
        if (SUCCEEDED(hr))
        {
            return hr;
        }
    }
    return device->Activate(iid, dwClsCtx, pActivationParams, ppInterface);
}

HRESULT WINAPI MMDeviceWrapper::OpenPropertyStore(_In_  DWORD stgmAccess, _Out_  IPropertyStore** ppProperties)
{
    return device->OpenPropertyStore(stgmAccess, ppProperties);
}

HRESULT WINAPI MMDeviceWrapper::GetId(_Outptr_  LPWSTR* ppstrId)
{
    return device->GetId(ppstrId);
}

HRESULT WINAPI MMDeviceWrapper::GetState(_Out_  DWORD* pdwState)
{
    return device->GetState(pdwState);
}

//HRESULT WINAPI CreateDeviceEnumeratorWrapper(MMDeviceEnumeratorWrapper** deviceEnumeratorWrapper)
//{
//    IMMDeviceEnumerator* deviceEnumerator = NULL;
//    HRESULT hr;
//    hr = CoCreateInstance(CLSID_MMDeviceEnumerator, NULL, CLSCTX_ALL, IID_IMMDeviceEnumerator, (void**)&deviceEnumerator);
//    if (!SUCCEEDED(hr))
//    {
//        return hr;
//    }
//    *deviceEnumeratorWrapper = CreateDeviceEnumeratorWrapper(deviceEnumerator);
//    return hr;
//}

/*
EXTERN_C_START HRESULT WINAPI CoCreateInstance_Replacement(REFCLSID rclsid, LPUNKNOWN pUnkOuter, DWORD dwClsContext, REFIID riid,
    _COM_Outptr_ _At_(*ppv, _Post_readable_size_(_Inexpressible_(varies))) LPVOID  FAR* ppv)
{
    HRESULT hr;
    if (rclsid == CLSID_MMDeviceEnumerator && pUnkOuter == NULL && riid == IID_IMMDeviceEnumerator && ppv != NULL)
    {
        MMDeviceEnumeratorWrapper* wrapper = NULL;
        hr = CreateDeviceEnumeratorWrapper(&wrapper);
        if (SUCCEEDED(hr))
        {
            *ppv = wrapper;
            return hr;
        }
    }
    hr = CoCreateInstance(rclsid, pUnkOuter, dwClsContext, riid, ppv);
    return hr;
}
EXTERN_C_END
*/

class AudioClientCreatorAndCompletionHandler : public IActivateAudioInterfaceCompletionHandler, IAgileObject
{
    LONG refCount;
    HANDLE completionEvent;
    IAudioClient* audioClient;
    HRESULT hresultFinal;

public:
    AudioClientCreatorAndCompletionHandler() : refCount(1), completionEvent(NULL), audioClient(NULL), hresultFinal(E_FAIL)
    {

    }

    HRESULT WINAPI QueryInterface(REFIID iid, void** ppv)
    {
        if (iid == IID_IUnknown || iid == IID_IActivateAudioInterfaceCompletionHandler ||
            iid == IID_IAgileObject)
        {
            *ppv = this;
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }

    ULONG WINAPI AddRef()
    {
        return InterlockedIncrement(&refCount);
    }
    ULONG WINAPI Release()
    {
        ULONG val = InterlockedDecrement(&refCount);
        if (val == 0)
        {
            delete this;
            //this->~AudioClientCreatorAndCompletionHandler();
            //HeapFree(GetProcessHeap(), 0, this);
        }
        return val;
    }

    // Completion handler
    HRESULT WINAPI ActivateCompleted(IActivateAudioInterfaceAsyncOperation* operation)
    {
        HRESULT hr;
        hr = operation->GetActivateResult(&hresultFinal, reinterpret_cast<IUnknown**>(&audioClient));
        SetEvent(completionEvent);
        return hr;
    }

    HRESULT WINAPI WaitAndGetClient(IAudioClient** client)
    {
        return WaitAndGetClient(client, IID_IAudioClient, NULL);
    }

    HRESULT WINAPI WaitAndGetClient(IAudioClient** client, REFIID riid, PROPVARIANT* activationParams)
    {
        HRESULT hr = E_FAIL;
        PWSTR deviceInterfacePath = NULL;
        //typedef HRESULT(WINAPI* ActivateAudioInterfaceAsync_Func)(
        //    _In_ LPCWSTR deviceInterfacePath,
        //    _In_ REFIID riid,
        //    _In_opt_ PROPVARIANT* activationParams,
        //    _In_ IActivateAudioInterfaceCompletionHandler* completionHandler,
        //    _COM_Outptr_ IActivateAudioInterfaceAsyncOperation** activationOperation
        //);
        //ActivateAudioInterfaceAsync_Func _ActivateAudioInterfaceAsync = NULL;

        this->completionEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);
        if (!completionEvent)
        {
            hr = E_FAIL;
            goto failed;
        }

        //Get string representation of the GUID
        hr = StringFromIID(DEVINTERFACE_AUDIO_RENDER, &deviceInterfacePath);
        if (FAILED(hr))
        {
            goto failed;
        }

        //Activate asynchronously
        IActivateAudioInterfaceAsyncOperation* asyncOp;

        //_ActivateAudioInterfaceAsync = (ActivateAudioInterfaceAsync_Func)GetProcAddress(GetModuleHandleA("Mmdevapi.dll"), "ActivateAudioInterfaceAsync");
        //if (_ActivateAudioInterfaceAsync == NULL)
        //{
        //    hr = E_FAIL;
        //    goto failed;
        //}

        hr = ActivateAudioInterfaceAsync(
            deviceInterfacePath,
            riid,
            activationParams,
            this,
            &asyncOp
        );

        CoTaskMemFree(deviceInterfacePath);
        deviceInterfacePath = NULL;

        if (FAILED(hr))
        {
            goto failed;
        }

        // Wait for completion
        WaitForSingleObject(completionEvent, INFINITE);
        asyncOp->Release();
        CloseHandle(completionEvent);
        completionEvent = NULL;

        if (SUCCEEDED(hresultFinal) && audioClient)
        {
            *client = audioClient;
            return S_OK;
        }
        return hresultFinal;
    failed:
        if (completionEvent)
        {
            CloseHandle(completionEvent);
            completionEvent = NULL;
        }
        if (deviceInterfacePath)
        {
            CoTaskMemFree(deviceInterfacePath);
            deviceInterfacePath = NULL;
        }
        return hr;
    }
};

HRESULT STDMETHODCALLTYPE CreateDefaultAudioClient(IAudioClient** audioClient, REFIID riid, PROPVARIANT *activationParams)
{
    //LPVOID mem = HeapAlloc(GetProcessHeap(), 0, sizeof(AudioClientCreatorAndCompletionHandler));
    AudioClientCreatorAndCompletionHandler* handler = new AudioClientCreatorAndCompletionHandler();
    HRESULT hr = handler->WaitAndGetClient(audioClient, riid, activationParams);

    //typedef HRESULT(WINAPI* ActivateAudioInterfaceAsync_Func)(
    //    _In_ LPCWSTR deviceInterfacePath,
    //    _In_ REFIID riid,
    //    _In_opt_ PROPVARIANT* activationParams,
    //    _In_ IActivateAudioInterfaceCompletionHandler* completionHandler,
    //    _COM_Outptr_ IActivateAudioInterfaceAsyncOperation** activationOperation
    //    );


    SafeRelease(handler);
    return hr;
}
