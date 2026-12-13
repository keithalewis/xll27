// xlauto.cpp - Excel add-in xlAutoXXX functions
#include <stdexcept>
#include "xll.h"

#define XLL_TRACE

using namespace xll;

int test_Num()
{
	{	// Num(double)
		XLOPER12 x = Num(1.23);
		ensure(xltype(x) == xltypeNum);
		ensure(Num(x) == 1.23);
		Num(x) = 2.34;
		ensure(Num(x) == 2.34);
	}
	return 1;
}
int test_Str()
{
	{	// Str(const XCHAR*)
		OPER s(L"str");
		ensure(xltype(s) == xltypeStr);
		ensure(Str(s) == L"str");
	}
	{	// Str(const CHAR*)
		OPER s("str");
		ensure(xltype(s) == xltypeStr);
		ensure(Str(s) == L"str");
	}
	return 1;
}
int test_OPER()
{
	{	// default constructor
		OPER o;
		ensure(o == Nil);
		ensure(o != Missing);
		OPER o2{ o };
		ensure(o2 == o);
		o = o2;
		ensure(!(o2 != o));
	}
	{
		OPER m(1,1);
		ensure(rows(m) == 1 && columns(m) == 1);
		ensure(m[0] == Nil);
		ensure(m(0, 0) == Nil);
		ensure(m == m);
		ensure(!(m != m));
		OPER m2{ m };
		ensure(m2 == m);
		m = m2;
		ensure(!(m2 != m));
	}
	{
		/*
		Multi m(1.23, L"str", true, Missing);
		m.reshape(2, 2);
		ensure(rows(m) == 2 && columns(m) == 2);
		ensure(m(0, 0) == OPER(1.23));
		ensure(m(0, 1) == OPER(L"str"));
		ensure(m(1, 0) == OPER(true));
		ensure(m(1, 1) == OPER(Missing));
		*/
	}

	return 1;
}

// https://learn.microsoft.com/en-us/office/client-developer/excel/xlautoopen
// Called by Excel when the xll is opened.
extern "C" int __declspec(dllexport) WINAPI
xlAutoOpen(void)
{
	XLL_TRACE;
	try {
		test_Num();
		test_Str();
		test_OPER();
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
