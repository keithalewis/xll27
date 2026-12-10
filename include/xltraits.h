// xltraits.h - Specialize pre and post 2007 Excel data types
// Top level include.
#pragma once
#define WINDOWS_LEAN_AND_MEAN                   
#include <Windows.h>
#include "XLCALL.H"	
#include <concepts>
#include <type_traits>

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
		using ref_t = R;
		using rw_t = typename decltype(R::rwFirst);
		using col_t = typename decltype(R::colFirst);
	};

	// Specialize for XLOPER/XLOPER12
	template<is_xloper_t X>
	struct oper_traits {
		using xloper_t = X;
		using xltype_t = typename decltype(X::xltype);
		using str_t = typename decltype(X::val.str);
		using char_t = decltype(*X::val.str);
		using int_t = typename decltype(X::val.w);
		using err_t = typename decltype(X::val.err);
		using row_t = typename decltype(X::val.array.rows);
		using column_t = typename decltype(X::val.array.columns);
		using sref_t = typename decltype(X::val.sref);
		using mref_t = typename decltype(*(X::val.mref.lpmref));
	};
	template<>
	struct oper_traits<XLOPER> {
		using Excel = typename decltype(&Excel4);
		using Excelv = typename decltype(&Excel4v);
	};
	template<>
	struct oper_traits<XLOPER12> {
		using Excel = typename decltype(&Excel12);
		using Excelv = typename decltype(&Excel12v);
	};
#ifdef _DEBUG
	//static_assert(std::same_as<oper_traits<XLOPER>::mref_t, XLMREF>);
#endif // _DEBUG
	
	// XLOPER memory management flags. 
	// https://learn.microsoft.com/en-us/office/client-developer/excel/memory-management-in-excel
	constexpr WORD xlbitFree = xlbitXLFree | xlbitDLLFree;

	// Remove xlbit flags from type.
	constexpr auto xltype(const XLOPER& x)
	{
		return x.xltype & ~(xlbitFree);
	}
	constexpr auto xltype(const XLOPER12& x)
	{
		return x.xltype & ~(xlbitFree);
	}
#ifdef _DEBUG
	static_assert(xltype(XLOPER{ .val{.num = 0 }, .xltype = xltypeNum | xlbitXLFree }) == xltypeNum, "xltype() failed for XLOPER");
	static_assert(xltype(XLOPER12{ .val{.num = 0 }, .xltype = xltypeNum | xlbitDLLFree }) == xltypeNum, "xltype() failed for XLOPER12");
#endif // _DEBUG

	// Types not involving allocation.
	constexpr int xltypeScalar = xltypeNum | xltypeBool | xltypeErr
		| xltypeMissing | xltypeNil | xltypeSRef | xltypeInt;

	template<is_xloper_t X>
	constexpr bool isScalar(const X& x)
	{
		// xltypeBigData is xltypeStr | xltypeInt, but is not a scalar type.
		return xltype(x) == xltypeBigData ? false : (xltype(x) & xltypeScalar);
	}
#ifdef _DEBUG
	static_assert(isScalar(XLOPER{ .val{ .num = 0 }, .xltype = xltypeNum }), "isScalar failed for XLOPER");
	static_assert(!isScalar(XLOPER12{ .val{ .num = 0 }, .xltype = xltypeBigData }), "isScalar failed for XLOPER12");
#endif // _DEBUG

} // namespace xll
