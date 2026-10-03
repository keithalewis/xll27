// xloper.h - XLOPER/XLOPER12 functions
#pragma once
#include "xlref.h"

// Put REF in XLOPER
constexpr XLOPER SRef4(const XLREF& sref)
{
	return { .val {.sref{ 1, sref } }, .xltype = xltypeSRef };
}
constexpr XLOPER12 SRef(const XLREF12& sref)
{
	return { .val {.sref{ 1, sref } }, .xltype = xltypeSRef };
}
// Get REF from XLOPER
constexpr XLREF SRef(const XLOPER& x)
{
	return x.val.sref.ref;
}
constexpr XLREF12 SRef(const XLOPER12& x)
{
	return x.val.sref.ref;
}

constexpr const XLMREF& MRef(const XLOPER& x)
{
	return *(x.val.mref.lpmref);
}
constexpr const XLMREF12& MRef(const XLOPER12& x)
{
	return *(x.val.mref.lpmref);
}

// Assume XLMREF has one column.
constexpr xll::xloper_traits<XLOPER>::row_t rows(const XLOPER& x)
{
	switch (xll::xltype(x)) {
	case xltypeMissing: case xltypeNil:
		return 0;
	case xltypeMulti:
		return x.val.array.rows;
	case xltypeSRef:
		return rows(SRef(x));
	case xltypeRef:
		return MRef(x).count;
	default:
		return 1;
	}
}	
constexpr xll::xloper_traits<XLOPER12>::row_t rows(const XLOPER12& x)
{
	switch (xll::xltype(x)) {
	case xltypeMissing: case xltypeNil:
		return 0;
	case xltypeMulti:
		return x.val.array.rows;
	case xltypeSRef:
		return rows(SRef(x));
	case xltypeRef:
		return MRef(x).count;
	default:
		return 1;
	}
}

constexpr xll::xloper_traits<XLOPER>::column_t columns(const XLOPER& x)
{
	switch (xll::xltype(x)) {
	case xltypeMissing: case xltypeNil:
		return 0;
	case xltypeMulti:
		return x.val.array.columns;
	case xltypeSRef:
		return columns(SRef4(x));
		// case xltypeRef: return 1;
	default:
		return 1;
	}
}
constexpr xll::xloper_traits<XLOPER12>::column_t columns(const XLOPER12& x)
{
	switch (xll::xltype(x)) {
	case xltypeMissing: case xltypeNil:
		return 0;
	case xltypeMulti:
		return x.val.array.columns;
	case xltypeSRef:
		return columns(SRef(x));
		// case xltypeRef: return 1;
	default:
		return 1;
	}
}

constexpr auto size(const XLOPER& x)
{
	return rows(x) * columns(x);
}
constexpr auto size(const XLOPER12& x)
{
	return rows(x) * columns(x);
}

// STL friendly begin/end for XLOPER
template<xll::is_xloper_t X>
constexpr const X* begin(const X& x)
{
	return xll::xltype(x) == xltypeMulti ? x.val.array.lparray : &x;
}
template<xll::is_xloper_t X>
constexpr const X* end(const X& x)
{
	return begin(x) + size(x);
}

template<xll::is_xloper_t X>
constexpr bool equal(const X& lhs, const X& rhs)
{
	if (xll::xltype(lhs) != xll::xltype(rhs)) {
		return false;
	}
	switch (xll::xltype(lhs)) {
	case xltypeNum:
		return lhs.val.num == rhs.val.num;
	case xltypeStr:
		return lhs.val.str[0] == rhs.val.str[0] and std::equal(
			lhs.val.str + 1, lhs.val.str + 1 + lhs.val.str[0],
			rhs.val.str + 1, rhs.val.str + 1 + rhs.val.str[0]);
	case xltypeBool:
		return lhs.val.xbool == rhs.val.xbool;
	case xltypeRef:
		return lhs.val.mref.idSheet == rhs.val.mref.idSheet
			//and size(*lpmref->count == rhs.val.mref.lpmref->count
			and std::equal(
				lhs.val.mref.lpmref->reftbl, lhs.val.mref->array + lhs.val.mref->count,
				rhs.val.mref.lpmref, rhs.val.mref->array + rhs.val.mref->count);
	case xltypeErr:
		return lhs.val.err == rhs.val.err;
	case xltypeSRef:
		return lhs.val.sref == rhs.val.sref;
	case xltypeMulti:
		return lhs.val.array.rows == rhs.val.array.rows and
			lhs.val.array.columns == rhs.val.array.columns and
			std::equal(begin(lhs), end(lhs), begin(rhs), end(rhs)); // TODO: compare each element?
	case xltypeMissing: case xltypeNil:
		return true;
	case xltypeSRef:
		return equal(lhs.val.sref, rhs.val.sref);
	case xltypeInt:
		return lhs.val.w == rhs.val.w;
		// BigData???
	default:
		return false;
	}
}

constexpr auto operator==(const XLOPER& lhs, const XLOPER& rhs)
{
	return equal<XLOPER>(lhs, rhs);
}
constexpr auto operator==(const XLOPER12& lhs, const XLOPER12& rhs)
{
	return equal<XLOPER12>(lhs, rhs);
}

