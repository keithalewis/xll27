// xlref.h - Excel reference types
// Copyright (c) KALX, LLC. All rights reserved. No warranty made.
#pragma once
#include <tuple>
#include "xlbits.h"

namespace xll {

	constexpr bool operator==(const XLREF12& lhs, const XLREF12& rhs)
	{
		return std::tie(lhs.rwFirst, lhs.rwLast, lhs.colFirst, lhs.colLast)
			== std::tie(rhs.rwFirst, rhs.rwLast, rhs.colFirst, rhs.colLast);
	}

	// xltypeSRef
	constexpr RW rows(const XLREF12& ref)
	{
		return ref.rwLast - ref.rwFirst + 1;
	}
	constexpr COL columns(const XLREF12& ref)
	{
		return ref.colLast - ref.colFirst + 1;
	}
	constexpr auto size(const XLREF12& ref)
	{
		return rows(ref) * columns(ref);
	}

	// A simple reference type for working with Excel references.
	struct Ref : public XLREF12 {
		constexpr Ref(const XLREF12& ref) noexcept
			: XLREF12(ref)
		{}
		constexpr Ref(RW first, COL last, RW width, COL height) noexcept
			: XLREF12{ .rwFirst = first, .rwLast = first + width - 1, .colFirst = last, .colLast = last + height - 1 }
		{}
		constexpr Ref& translate(RW rows, COL cols)
		{
			rwFirst += rows;
			rwLast += rows;
			colFirst += cols;
			colLast += cols;
			return *this;
		}
	};
#ifdef _DEBUG
	static_assert(Ref(XLREF12{ .rwFirst = 1, .rwLast = 2, .colFirst = 3, .colLast = 4 }) == Ref(1, 3, 2, 2),
		"Ref constructor failed");
	static_assert(XLREF12{ .rwFirst = 1, .rwLast = 2, .colFirst = 3, .colLast = 4 } == Ref(1, 3, 2, 2),
		"Ref constructor failed");
#endif // _DEBUG

	// Promote XLREF12 to XLOPER12.
	constexpr XLOPER12 SRef(const XLREF12& ref)
	{
		return XLOPER12{ .val{ .sref = { .ref = ref } }, .xltype = xltypeSRef };
	}
	constexpr XLREF12 SRef(const XLOPER12& x)
	{
		// ensure(xltype(x) == xltypeSRef);
		return x.val.sref.ref;
	}

} // namespace xll
