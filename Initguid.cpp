#include <initguid.h>
#include <windows.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <combaseapi.h>
#include <functiondiscoverykeys_devpkey.h>

const IID IID_IActivateAudioInterfaceCompletionHandler = __uuidof(IActivateAudioInterfaceCompletionHandler);
const IID IID_IMMDeviceEnumerator = __uuidof(IMMDeviceEnumerator);
const CLSID CLSID_MMDeviceEnumerator = __uuidof(MMDeviceEnumerator);
const IID IID_IMMDeviceCollection = __uuidof(IMMDeviceCollection);
const IID IID_IMMDevice = __uuidof(IMMDevice);
const IID IID_IAudioClient = __uuidof(IAudioClient);
const IID IID_IAudioClient2 = __uuidof(IAudioClient2);
const IID IID_IAudioClient3 = __uuidof(IAudioClient3);
