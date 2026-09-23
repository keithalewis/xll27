// traits.h - Specialize pre and post 2007 Excel data types
// Top level include.
#pragma once
#define WINDOWS_LEAN_AND_MEAN                   
#include <Windows.h>
#include "XLCALL.H"	
#include <compare>
#include <concepts>

namespace xll {

	// Excel character types for xltypeStr.
	template<class C>
	concept is_char_t = std::same_as<C, CHAR> || std::same_as<C, XCHAR>;

	// Single reference to range.
	template<class R>
	concept is_ref_t = std::same_as<R, XLREF> || std::same_as<R, XLREF12>;

	// Multiple range references
	template<class R>
	concept is_mref_t = std::same_as<R, XLMREF> || std::same_as<R, XLMREF12>;

	// Primary Excel data types.
	template<class X>
	concept is_xloper_t = std::same_as<X, XLOPER> || std::same_as<X, XLOPER12>;

	// Specialize for REF/REF12
	template<is_ref_t R>
	struct ref_traits {
		using rw_t = typename decltype(R::rwFirst);
		using col_t = typename decltype(R::colFirst);
	};

	// Specialize for XLOPER/XLOPER12
	template<is_xloper_t X>
	struct xloper_traits {
		using xltype_t = typename decltype(X::xltype);
		using str_t = decltype(X::val.str);
		using char_t = decltype(*X::val.str);
		using int_t = decltype(X::val.w);
		using err_t = decltype(X::val.err); // val.err
		using row_t = decltype(X::val.array.rows);
		using column_t = decltype(X::val.array.columns);
		using ref_t = decltype(X::val.sref);
		using mref_t = decltype(X::val.mref.lpmref[0]);
	};

	// Remove xlbit flags from type.
	constexpr WORD xlbitFree = xlbitXLFree | xlbitDLLFree;

	constexpr xloper_traits<XLOPER>::xltype_t xltype(const XLOPER& x)
	{
		return x.xltype & ~(xlbitFree);
	}
	constexpr xloper_traits<XLOPER12>::xltype_t xltype(const XLOPER12& x)
	{
		return x.xltype & ~(xlbitFree);
	}
#ifdef _DEBUG
	static_assert(xltype(XLOPER{ .val { .num = 0 }, .xltype = xltypeNum | xlbitXLFree}) == xltypeNum, "xltype() failed for XLOPER");
	static_assert(xltype(XLOPER12{ .val{ .num = 0 }, .xltype = xltypeNum | xlbitDLLFree }) == xltypeNum, "xltype() failed for XLOPER12");
#endif // _DEBUG

	// XLOPER types not using allocation.
	constexpr int xltypeScalar = xltypeNum | xltypeBool | xltypeErr
		| xltypeMissing | xltypeNil | xltypeSRef | xltypeInt;

	constexpr bool isScalar(const XLOPER& x)
	{
		// xltypeBigData is xltypeStr | xltypeInt, but is not a scalar type.
		return xltype(x) == xltypeBigData ? false : (xltype(x) & xltypeScalar);
	}
	constexpr bool isScalar(const XLOPER12& x)
	{
		// xltypeBigData is xltypeStr | xltypeInt, but is not a scalar type.
		return xltype(x) == xltypeBigData ? false : (xltype(x) & xltypeScalar);
	}
#ifdef _DEBUG
	static_assert(isScalar(XLOPER{ .val{ .num = 0 }, .xltype = xltypeNum }), "isScalar failed for XLOPER");
	static_assert(!isScalar(XLOPER12{ .val{ .num = 0 }, .xltype = xltypeBigData }), "isScalar failed for XLOPER");
#endif // _DEBUG

	// `return XLFree(x);` in thread-safe functions if x isowned by Excel
	// Freed by Excel when no longer needed.
	constexpr XLOPER* XLFree(XLOPER& x)
	{
		if (xltype(x) == xltypeMulti) {
			x.xltype |= xlbitXLFree;
			// TODO: does this work for xltypeBigData?
		}

		return &x;
	}
	constexpr XLOPER12* XLFree(XLOPER12& x)
	{
		if (xltype(x) == xltypeMulti) {
			x.xltype |= xlbitXLFree;
			// TODO: does this work for xltypeBigData?
		}

		return &x;
	}

	// `return DLLFree(x);` in thread-safe functions if x is owned by you
	//  Freed by xlAutoFree/xlAutoFree12 when no longer needed.
	constexpr XLOPER* DLLFree(XLOPER& x)
	{
		if (xltype(x) == xltypeMulti) {
			x.xltype |= xlbitDLLFree;
		}

		return &x;
	}
	constexpr XLOPER12* DLLFree(XLOPER12& x)
	{
		if (xltype(x) == xltypeMulti) {
			x.xltype |= xlbitDLLFree;
		}

		return &x;
	}

} // namespace xll
