// xlauto.cpp - Excel add-in xlAutoXXX functions
#include <stdexcept>
#include "xll.h"

#define XLL_TRACE

using namespace xll;

// https://learn.microsoft.com/en-us/office/client-developer/excel/xlautoopen
// Called by Excel when the xll is opened.
extern "C" int __declspec(dllexport) WINAPI
xlAutoOpen(void)
{
	XLL_TRACE;
	try {
		XLOPERX str(L"abc");
		// look up add-ins and register
		XLOPERX name;
		int ret;
		ret = Excel12(xlGetName, &name, 0);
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
