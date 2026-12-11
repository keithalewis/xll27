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
		XLOPER12 wstr = Str(L"abc");
		XLOPER12 str = Str("abc");
		ensure(wstr.val.str[0] == str.val.str[0]);
		ensure(wstr.val.str[1] == str.val.str[1]);
		ensure(wstr.val.str[2] == str.val.str[2]);
		ensure(wstr.val.str[3] == str.val.str[3]);
		OPER o1(L"abc");
		OPER o2(o1);
		//OPER o3(std::move(o2));
		// look up add-ins and register
		XLOPER12 name;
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
