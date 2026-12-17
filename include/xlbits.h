// xlbits.h - Excel bit manipulation functions
// Copyright (c) KALX, LLC. All rights reserved. No warranty made.
#pragma once
#include "xltraits.h"

namespace xll {

	// XLOPER memory management flags. 
	// Use xlbitXLFree for memory allocated by Excel, 
	// and xlbitDLLFree for memory allocated by the DLL.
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
	static_assert(xltype(XLOPER{ .val{ .num = 0 }, .xltype = xltypeNum | xlbitXLFree }) == xltypeNum,
		"xltype() failed for XLOPER");
	static_assert(xltype(XLOPER12{ .val{ .num = 0 }, .xltype = xltypeNum | xlbitDLLFree }) == xltypeNum,
		"xltype() failed for XLOPER12");
#endif // _DEBUG

	// Types not involving allocation.
	constexpr int xltypeScalar = xltypeNum | xltypeBool | xltypeErr
		| xltypeMissing | xltypeNil | xltypeSRef | xltypeInt;

	constexpr bool is_scalar(const XLOPER& x)
	{
		// xltypeBigData is xltypeStr | xltypeInt, but is not a scalar type.
		return xltype(x) == xltypeBigData ? false : (xltype(x) & xltypeScalar);
	}
	constexpr bool is_scalar(const XLOPER12& x)
	{
		// xltypeBigData is xltypeStr | xltypeInt, but is not a scalar type.
		return xltype(x) == xltypeBigData ? false : (xltype(x) & xltypeScalar);
	}
#ifdef _DEBUG
	static_assert(is_scalar(XLOPER{ .val{ .num = 0 }, .xltype = xltypeNum }), "isScalar failed for XLOPER");
	static_assert(!is_scalar(XLOPER12{ .val{ .num = 0 }, .xltype = xltypeBigData }), "isScalar failed for XLOPER12");
#endif // _DEBUG

} // namespace xll
