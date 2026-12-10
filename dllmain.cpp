// dllmain.cpp : Defines the entry point for the DLL application.
#define WINDOWS_LEAN_AND_MEAN                   
#include <Windows.h>
#include "xll.h"

BOOL APIENTRY DllMain(HMODULE hModule, DWORD  dwReason, LPVOID)
{
    switch (dwReason)
    {
    case DLL_PROCESS_ATTACH:
        hModule = hModule;
        //::hModule = hModule;
        break;
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

