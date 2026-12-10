// xlauto.cpp - Excel add-in xlAutoXXX functions
#include "windows.h"
#include "XLCALL.H"
#include <stdexcept>

#define XLL_TRACE
#define XLL_ERROR(msg) MessageBoxA(NULL, msg, "XLL Error", MB_OK | MB_ICONERROR)

// https://learn.microsoft.com/en-us/office/client-developer/excel/xlautoopen
// Called by Excel when the xll is opened.
extern "C" int __declspec(dllexport) WINAPI
xlAutoOpen(void)
{
	XLL_TRACE;
	try {
		//ensure(Auto<xll::Open>::Call());
		//ensure(Auto<xll::Register>::Call());
		//ensure(Auto<xll::OpenAfter>::Call());
	}
	catch (const std::exception& ex) {
		XLL_ERROR(ex.what());

		return FALSE;
	}
	catch (...) {
		XLL_ERROR(__FUNCTION__ ": unknown exception");

		return FALSE;
	}

	return TRUE;
}
