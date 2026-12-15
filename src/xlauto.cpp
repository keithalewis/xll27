// xlauto.cpp - Excel add-in xlAutoXXX functions
// Copyright (c) KALX, LLC. All rights reserved. No warranty is made.

#include <cassert>
#include <filesystem>
#include <stdexcept>
#include "xll.h"
#include "xltest.h"

#define XLL_TRACE

using namespace xll;

#ifdef _DEBUG
static int test = test_All();
#endif // _DEBUG

// https://learn.microsoft.com/en-us/office/client-developer/excel/xlautoopen
// Called by Excel when the xll is opened.
extern "C" int __declspec(dllexport) WINAPI
xlAutoOpen(void)
{
	XLL_TRACE;
	try {
		// register add-in functions with Excel
		// the AddIn class defines a name having all the information needed to register a function with Excel.
		// GetName ... then register
		OPER path = Excel(xlGetName);
		OPER stem(std::filesystem::path(StrView(path)).stem().wstring());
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
