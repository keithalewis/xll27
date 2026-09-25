// xloper.h - XLOPER/XLOPER12 functions
#pragma once
#include "xlref.h"

namespace xll {

	// Size in cells of XLOPER/XLREF
	constexpr xloper_traits<XLOPER>::row_t rows(const XLOPER& x)
	{
		switch (xltype(x)) {
		case xltypeMissing: case xltypeNil:
			return 0;
		case xltypeMulti:
			return x.val.array.rows;
		case xltypeSRef:
			return rows(x.val.sref.ref);
		default:
			return 1;
		}
	}	
	constexpr xloper_traits<XLOPER12>::row_t rows(const XLOPER12& x)
	{
		switch (xltype(x)) {
		case xltypeMissing: case xltypeNil:
			return 0;
		case xltypeMulti:
			return x.val.array.rows;
		case xltypeSRef:
			return rows(x.val.sref.ref);
		default:
			return 1;
		}
	}
	constexpr xloper_traits<XLOPER>::column_t columns(const XLOPER& x)
	{
		switch (xltype(x)) {
		case xltypeMissing: case xltypeNil:
			return 0;
			// case xltypeRef: return 1;
		case xltypeMulti:
			return x.val.array.columns;
		case xltypeSRef:
			return columns(x.val.sref.ref);
		default:
			return 1;
		}
	}
	constexpr xloper_traits<XLOPER12>::column_t columns(const XLOPER12& x)
	{
		switch (xltype(x)) {
		case xltypeMissing: case xltypeNil:
			return 0;
			// case xltypeRef: return 1;
		case xltypeMulti:
			return x.val.array.columns;
		case xltypeSRef:
			return columns(x.val.sref.ref);
		default:
			return 1;
		}
	}
	// Size in cells
	constexpr auto size(const XLOPER& x)
	{
		return rows(x) * columns(x);
	}
	constexpr auto size(const XLOPER12& x)
	{
		return rows(x) * columns(x);
	}

	// STL friendly begin/end for XLOPER/XLREF
	template<is_xloper_t X>
	constexpr const X* begin(const X& x)
	{
		return xltype(x) == xltypeMulti ? x.val.array : &x;
	}
	template<is_xloper_t X>
	constexpr const X* end(const X& x)
	{
		return xltype(x) == xltypeMulti ? x.val.array + size(x) : &x + 1;
	}

	template<is_xloper_t X>
	constexpr xloper_traits<X>::ref_t& sref(const X& x)
	{
		return x.val.sref;
	}
	template<is_xloper_t X>
	constexpr xloper_traits<X>::mref_t& mref(const X& x)
	{
		return *(x.val.ref.mref->lpmref);
	}

	template<is_xloper_t X>
	constexpr bool equal(const X& lhs, const X& rhs)
	{
		if (xltype(lhs) != xltype(rhs)) {
			return false;
		}
		switch (xltype(lhs)) {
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

	template<is_xloper_t X>
	constexpr std::partial_ordering compare(const X& lhs, const X& rhs)
	{
		if (xltype(lhs) != xltype(rhs)) {
			return xltype(lhs) <=> xltype(rhs);
		}
		switch (xltype(lhs)) {
		case xltypeNum:
			return lhs.val.num <=> rhs.val.num;
		case xltypeStr:
			return std::lexicographical_compare_three_way(
				lhs.val.str + 1, lhs.val.str + 1 + lhs.val.str[0],
				rhs.val.str + 1, rhs.val.str + 1 + rhs.val.str[0]);
		case xltypeBool:
			return lhs.val.xbool <=> rhs.val.xbool;
		case xltypeErr:
			return lhs.val.err <=> rhs.val.err;
		case xltypeMissing: case xltypeNil:
			return std::partial_ordering::equivalent;
		case xltypeInt:
			return lhs.val.w <=> rhs.val.w;
		default:
			return std::partial_ordering::unordered;
		}
	}

	// Str allocates


} // namespace xll

constexpr auto operator==(const XLOPER& lhs, const XLOPER& rhs)
{
	return xll::equal<XLOPER>(lhs, rhs);
}
constexpr auto operator==(const XLOPER12& lhs, const XLOPER12& rhs)
{
	return xll::equal(lhs, rhs);
}

constexpr auto operator<=>(const XLOPER& lhs, const XLOPER& rhs)
{
	return xll::compare(lhs, rhs);
}
constexpr auto operator<=>(const XLOPER12& lhs, const XLOPER12& rhs)
{
	return xll::compare(lhs, rhs);
}
