#include <Windows.h>
DWORD tlsSlot;
ATOM atom;
#define ATOM_NAME "WasapiFixerAtom"
void InstallDetours();
void RemoveDetours();

EXTERN_C_START

void after_init()
{
    HMODULE moduleHandle;
    if (atom == 0)
    {
        //Pin the module (keep hooks active if we try to unload the DLL)
        GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN, (LPCSTR)&after_init, &moduleHandle);
    }
}

void at_dll_load()
{
    tlsSlot = TlsAlloc();
    atom = FindAtomA(ATOM_NAME);
    if (atom == 0)
    {
        AddAtomA(ATOM_NAME);
        InstallDetours();
    }
}

void at_dll_unload()
{
	//This is called when the process exits, but we don't really have anything to do
	//if we're pinning the DLL, so there's no need for cleanup.
    //if (atom == 0)
    //{
    //    RemoveDetours();
    //}
}

EXTERN_C_END
