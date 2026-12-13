// xltest.h - Excel add-in test functions
#pragma once
#include "xll.h"

namespace xll {

	inline int test_Num()
	{
		{	// Num(double)
			XLOPER12 x = Num(1.23);
			ensure(xltype(x) == xltypeNum);
			ensure(x.val.num == 1.23);
			ensure(Num(x) == 1.23);
			Num(x) = 2.34;
			ensure(Num(x) == 2.34);

			OPER o(2.34);
			ensure(xltype(o) == xltypeNum);
			ensure(Num(o) == 2.34);
			ensure(o == x);
		}

		return TRUE;
	}
	inline int test_Str()
	{
		{	// const XCHAR*
			OPER s(L"str");
			ensure(xltype(s) == xltypeStr);
			OPER s2{ s };
			ensure(s2 == s);
			s = s2;
			ensure(!(s2 != s));
			ensure(Str(s) == L"str");
			ensure(s == L"str");
			ensure(!(s != "str"));
		}
		{	// const CHAR*
			OPER s("str");
			ensure(xltype(s) == xltypeStr);
			ensure(Str(s) == L"str");
		}

		return TRUE;
	}
	inline int test_Bool()
	{
		{	// Bool(bool)
			XLOPER12 x = Bool(true);
			ensure(xltype(x) == xltypeBool);
			ensure(Bool(x) == true);
		}
		{
			OPER x(false);
			ensure(xltype(x) == xltypeBool);
			ensure(Bool(x) == false);
		}

		return TRUE;
	}
	inline int test_SRef()
	{
		{	// XLREF12
			XLREF12 ref{ 1, 2, 3, 4 };
			ensure(rows(ref) == 2);
			ensure(columns(ref) == 2);
			Ref xref(1, 3, 2, 2);
			ensure(xref == ref);
			Ref xref2{ ref };
			ensure(xref2 == ref);
			xref = xref2;
			ensure(!(xref != xref2));
		}
		return TRUE;
	}
	inline int test_OPER()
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
			OPER m(1, 1);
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

		return TRUE;
	}

	inline int test_All()
	{
		try {
			test_Num();
			test_Str();
			test_Bool();
			test_SRef();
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
} // namespace xll
