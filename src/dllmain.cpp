// dllmain.cpp : Defines the entry point for the DLL application.
// Copyright (c) KALX, LLC. All rights reserved. No warranty is made.

#define WINDOWS_LEAN_AND_MEAN                   
#include <Windows.h>

BOOL APIENTRY DllMain(HMODULE, DWORD  dwReason, LPVOID)
{
	switch (dwReason)
	{
	case DLL_PROCESS_ATTACH:
	case DLL_THREAD_ATTACH:
	case DLL_THREAD_DETACH:
	case DLL_PROCESS_DETACH:
		break;
	}
	return TRUE;
}

