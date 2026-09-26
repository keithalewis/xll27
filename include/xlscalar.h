// xlscalar.h - Num, Bool, Err, Missing, Nil, SRef, Int
#pragma once
#include <limits>
#include "xloper.h"

namespace xll {

	template<is_xloper_t X>
	struct NumX : public X {
		constexpr NumX(double num = std::numeric_limits<double>::quiet_NaN())
			: X({.val{.num = num}, .xltype = xltypeNum})
		{ }
		constexpr operator double& () { return this->val.num; }
		constexpr operator double () const { return this->val.num; }
	};
	using Num4 = NumX<XLOPER>;
	using Num = NumX<XLOPER12>;
#ifdef _DEBUG
	static_assert(xltype(Num4(1)) == xltypeNum, "Num4() failed");
	static_assert(xltype(Num(1)) == xltypeNum, "Num() failed");
#endif // _DEBUG
	/*
	// Num (xltype = 1) defaults to NaN so that uninitialized XNum is not a valid number.
	constexpr XLOPER Num4(double num)
	{
		return XLOPER{ .val{ .num = num }, .xltype = xltypeNum };
	}
	constexpr double Num4(const XLOPER& x)
	{
		return x.val.num;
	}
	constexpr XLOPER12 Num(double num)
	{
		return XLOPER12{ .val{ .num = num }, .xltype = xltypeNum };
	}
	constexpr double Num(const XLOPER12& x)
	{
		return x.val.num;
	}	
#ifdef _DEBUG
	static_assert(xltype(Num(1)) == xltypeNum, "Num() failed");
	static_assert(Num() != Num(), "Default XNum should be NaN");
	static_assert(Num(1.23).val.num == 1.23, "Num conversion failed");
	static_assert(Num4(1.23).val.num == 1.23, "Num4 conversion failed");
#endif // _DEUBG
	*/
	// Bool (xltype == 4)
	constexpr XLOPER Bool4(bool xbool)
	{
		return { .val{ .xbool = xbool }, .xltype = xltypeBool };
	}
	constexpr XLOPER12 Bool(bool xbool)
	{
		return { .val{ .xbool = xbool }, .xltype = xltypeBool };
	}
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

	template<is_xloper_t X>
	constexpr X ErrX(typename xloper_traits<X>::err_t err)
	{
		return X{ .val{ .err = err }, .xltype = xltypeErr };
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
		return X{ .val{ .num = 0 }, .xltype = xltypeMissing };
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
		return X{ .val{ .num = 0 }, .xltype = xltypeNil };
	}
	constexpr XLOPER Nil4 = NilX<XLOPER>();
	constexpr XLOPER12 Nil = NilX<XLOPER12>();
#ifdef _DEBUG
	static_assert(xltype(Nil4) == xltypeNil, "Nil4() failed");
	static_assert(xltype(Nil) == xltypeNil, "Nil() failed");
#endif // _DEBUG

	// Single cell reference constructor for XLOPER and XLOPER12.
	template<is_xloper_t X>
	constexpr X SRef(typename const xloper_traits<X>::ref_t& ref)
	{
		return X{ X::val.count = 1, X::val.sref = ref, X::xltype = xltypeSRef };
	}

	template<is_xloper_t X>
	constexpr X Int(typename xloper_traits<X>::int_t w)
	{
		return X{ .val{ .w = w }, .xltype = xltypeInt };
	}



} // namespace xll