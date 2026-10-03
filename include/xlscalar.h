// xlscalar.h - Num, Bool, Err, Missing, Nil, SRef, Int
#pragma once
#include <limits>
#include "xloper.h"

namespace xll {

	// Num (xltypeNum = 1)
	template<is_xloper_t X>
	struct NumX : public X {
		constexpr NumX(double num = std::numeric_limits<double>::quiet_NaN())
			: X{.val{.num = num}, .xltype = xltypeNum}
		{ }
		constexpr operator double& () { return this->val.num; }
		constexpr operator double () const { return this->val.num; }
	};
	using Num4 = NumX<XLOPER>;
	using Num = NumX<XLOPER12>;
#ifdef _DEBUG
	static_assert(xltype(Num4(1)) == xltypeNum, "Num4() failed");
	static_assert(xltype(Num(1)) == xltypeNum, "Num() failed");
	static_assert(Num(1.23) == 1.23);
#endif // _DEBUG
	/*
	// Bool (xltype == 4)
	template<is_xloper_t X>
	struct BoolX : public X {
		constexpr explicit BoolX(bool b)
			: X{ .val{.xbool = b}, .xltype = xltypeBool }
		{}
		constexpr operator bool() const
		{
			return this.val.xbool == 1;
		}
	};
	using Bool4 = BoolX<XLOPER>;
	using Bool = BoolX<XLOPER12>;
#ifdef _DEBUG
	static_assert(xltype(Bool4(true)) == xltypeBool, "Bool4() failed");
	static_assert(xltype(Bool(true)) == xltypeBool, "Bool() failed");
	static_assert(equal(Bool4(true), Bool4(true)) == 0, "Bool4() failed");
	static_assert(equal(Bool(true), Bool(true)) == 0, "Bool() failed");
	static_assert(compare(Bool4(false), Bool4(true)) < 0, "Bool4() failed");
	static_assert(compare(Bool(false), Bool(true)) < 0, "Bool() failed");
	static_assert(compare(Bool4(true), Bool4(false)) > 0, "Bool4() failed");
	static_assert(compare(Bool(true), Bool(false)) > 0, "Bool() failed");
#endif // _DEBUG
*/
	template<is_xloper_t X>
	constexpr X ErrX(typename xloper_traits<X>::err_t err)
	{
		return X{ .val { .err = err }, .xltype = xltypeErr };
	}
	constexpr XLOPER Err4(WORD err)
	{
		return ErrX<XLOPER>(err);
	}
	constexpr XLOPER12 Err(int err)
	{
		return ErrX<XLOPER12>(err);
	}

	template<is_xloper_t X>
	constexpr X MissingX()
	{
		return X{ .val { .num = 0 }, .xltype = xltypeMissing };
	}
	constexpr XLOPER Missing4 = MissingX<XLOPER>();
	constexpr XLOPER12 Missing = MissingX<XLOPER12>();
#ifdef _DEBUG
	static_assert(xltype(Missing4) == xltypeMissing, "Missing4() failed");
	static_assert(xltype(Missing) == xltypeMissing, "Missing() failed");
#endif // _DEBUG

	template<is_xloper_t X>
	constexpr X NilX()
	{
		return X{ .val { .num = 0 }, .xltype = xltypeNil };
	}
	constexpr XLOPER Nil4 = NilX<XLOPER>();
	constexpr XLOPER12 Nil = NilX<XLOPER12>();
#ifdef _DEBUG
	static_assert(xltype(Nil4) == xltypeNil, "Nil4() failed");
	static_assert(xltype(Nil) == xltypeNil, "Nil() failed");
#endif // _DEBUG



} // namespace xll