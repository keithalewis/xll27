// xlauto.cpp - Excel add-in xlAutoXXX functions
#include <stdexcept>
#include "xll.h"

#define XLL_TRACE

using namespace xll;

int test_Multi()
{
	{
		Multi m;
		ensure(rows(m) == 1 && columns(m) == 1);
		ensure(m[0] == Nil);
		ensure(m(0, 0) == Nil);
		ensure(m == m);
		ensure(!(m != m));
		Multi m2{ m };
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
		test_Multi();
		XLOPER12 wstr = Str(L"abc");
		XLOPER12 str = Str("abc");
		ensure(wstr == str);
		OPER o1(L"abc");
		OPER o2(o1);
		ensure(o1 == o2);
		o1 = o2;
		ensure(!(o1 != o2));
		//OPER o3(std::move(o2));
		// look up add-ins and register
		OPER n1(1.23);
		ensure(n1.val.num == 1.23);
		ensure(Num(n1) == 1.23);
		Num(n1) = 4.56;
		ensure(n1.val.num == 4.56);
		ensure(Num(n1) == 4.56);

		OPER name;
		int ret;
		ret = Excel12(xlGetName, &name, 0);
		OPER name2 = Excel(xlGetName);
		ensure(name == name2);

		name2 = Excel(xlfLen, name2);
		ensure(name2.xltype == xltypeNum);
		ensure(Num(name2) == name.val.str[0]);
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
