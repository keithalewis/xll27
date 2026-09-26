// xlbits.h - A header file for Excel memory management.
#pragma once
#include "xltraits.h"

namespace xll {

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
	static_assert(xltype(XLOPER{ .val{ .num = 0 }, .xltype = xltypeNum | xlbitXLFree }) == xltypeNum, "xltype() failed for XLOPER");
	static_assert(xltype(XLOPER12{ .val{ .num = 0 }, .xltype = xltypeNum | xlbitDLLFree }) == xltypeNum, "xltype() failed for XLOPER12");
#endif // _DEBUG

	// `return XLFree(x);` in thread-safe functions if x is owned by Excel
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
