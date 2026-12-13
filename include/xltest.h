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
		}

		return 1;
	}
	inline int test_Str()
	{
		{	// const XCHAR*
			OPER s(L"str");
			ensure(xltype(s) == xltypeStr);
			ensure(Str(s) == L"str");
		}
		{	// const CHAR*
			OPER s("str");
			ensure(xltype(s) == xltypeStr);
			ensure(Str(s) == L"str");
		}

		return 1;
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

		return 1;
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

		return 1;
	}

	inline int test_All()
	{
		test_Num();
		test_Str();
		test_Bool();
		test_OPER();

		return 1;
	}
} // namespace xll
