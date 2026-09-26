// xlref.h - XLREF/XLREF12
#pragma once
#include "xltraits.h"

namespace xll {

	template<is_ref_t X>

	constexpr XLOPER SRef4(XLREF ref)
	{
		return { .val{ .sref{ 1, ref } }, .xltype = xltypeSRef };
	}
	constexpr XLOPER12 SRef(XLREF12 ref)
	{
		return { .val{ .sref{ 1, ref } }, .xltype = xltypeSRef };
	}
	constexpr XLREF Ref4(ref_traits<XLREF>::rw_t rwFirst, ref_traits<XLREF>::rw_t rwLast, ref_traits<XLREF>::col_t colFirst, ref_traits<XLREF>::col_t colLast)
	{
		return { rwFirst, rwLast, colFirst, colLast };
	}

	// XLREF/XLREF12 TODO: remove templates
	template<is_ref_t X>
	constexpr ref_traits<X>::rw_t rows(const X& ref)
	{
		return static_cast<ref_traits<X>::rw_t>(ref.rwLast - ref.rwFirst + 1);
	}
	constexpr ref_traits<XLREF>::rw_t rows(const XLREF& ref)
	{
		return rows<XLREF>(ref);
	}
	constexpr ref_traits<XLREF12>::rw_t rows(const XLREF12& ref)
	{
		return rows<XLREF12>(ref);
	}

	template<is_ref_t X>
	constexpr ref_traits<X>::col_t columns(const X& ref)
	{
		return static_cast<ref_traits<X>::col_t>(ref.colLast - ref.colFirst + 1);
	}
	constexpr ref_traits<XLREF>::col_t columns(const XLREF& ref)
	{
		return columns<XLREF>(ref);;
	}
	constexpr ref_traits<XLREF12>::col_t columns(const XLREF12& ref)
	{
		return columns<XLREF12>(ref);
	}

	template<is_ref_t X>
	constexpr auto size(const X& ref)
	{
		return rows(ref) * columns(ref);
	}
	constexpr auto size(const XLREF& ref)
	{
		return size<XLREF>(ref);
	}
	constexpr auto size(const XLREF12& ref)
	{
		return size<XLREF12>(ref);
	}

	template<is_ref_t X>
	constexpr bool equal(const X& lhs, const X& rhs)
	{
		return  lhs.rwFirst == rhs.rwFirst
			and lhs.rwLast == rhs.rwLast
			and lhs.colFirst == rhs.colFirst
			and lhs.colLast == rhs.colLast;
	}
	constexpr bool equal(const XLREF& lhs, const XLREF& rhs)
	{
		return equal<XLREF>(lhs, rhs);
	}
	constexpr bool equal(const XLREF12& lhs, const XLREF12& rhs)
	{
		return equal<XLREF12>(lhs, rhs);
	}

	template<is_ref_t X, typename rw = ref_traits<X>::rw_t, typename col = ref_traits<X>::col_t>
	constexpr X translate(const X& ref, rw dx, col dy)
	{
		return { static_cast<rw>(ref.rwFirst + dx), static_cast<rw>(ref.rwLast + dx),
			static_cast<col>(ref.colFirst + dy), static_cast<col>(ref.colLast + dy)
		};
	}
	constexpr XLREF translate(const XLREF& ref, typename ref_traits<XLREF>::rw_t dx, typename ref_traits<XLREF>::col_t dy)
	{
		return translate<XLREF>(ref, dx, dy);
	}
	constexpr XLREF12 translate(const XLREF12& ref, ref_traits<XLREF12>::rw_t dx, ref_traits<XLREF12>::col_t dy)
	{
		return translate<XLREF12>(ref, dx, dy);
	}

	template<is_ref_t X, typename rw = ref_traits<X>::rw_t, typename col = ref_traits<X>::col_t>
	constexpr X resize(const X& ref, rw w, col h)
	{
		return { static_cast<rw>(ref.rwFirst), static_cast<rw>(ref.rwFirst + w - 1),
			static_cast<col>(ref.colFirst), static_cast<col>(ref.colFirst + h - 1)
		};
	}
	constexpr XLREF resize(const XLREF& ref, typename ref_traits<XLREF>::rw_t dx, typename ref_traits<XLREF>::col_t dy)
	{
		return resize<XLREF>(ref, dx, dy);
	}
	constexpr XLREF12 resize(const XLREF12& ref, ref_traits<XLREF12>::rw_t dx, ref_traits<XLREF12>::col_t dy)
	{
		return resize<XLREF12>(ref, dx, dy);
	}
	// XLREF/XLREF12
	using Ref4 = XLREF;
	using Ref = XLREF12;

	// XLMREF/XLMREF12
	constexpr auto size(const XLMREF& mref)
	{
		return mref.count;
	}
	constexpr auto size(const XLMREF12& mref)
	{
		return mref.count;
	}
	constexpr const XLREF& begin(const XLMREF& mref)
	{
		return mref.reftbl[0];
	}
	constexpr auto begin(const XLMREF12& mref)
	{
		return mref.reftbl;
	}
	constexpr auto end(const XLMREF& mref)
	{
		return mref.reftbl + mref.count;
	}
	constexpr auto end(const XLMREF12& mref)
	{
		return mref.reftbl + mref.count;
	}

}

constexpr bool operator==(const XLREF& lhs, const XLREF& rhs)
{
	return xll::equal(lhs, rhs);
}

constexpr bool operator==(const XLREF12& lhs, const XLREF12& rhs)
{
	return xll::equal(lhs, rhs);
}

namespace xll {
#ifdef _DEBUG
	static_assert(rows(Ref(1, 2, 3, 4)) == 2);
	static_assert(columns(Ref(1, 2, 3, 4)) == 2);
	static_assert(size(Ref(1, 2, 3, 4)) == 4);
	static_assert(size(Ref(XLREF12{ 1, 4, 2, 6 })) == 20);
	constexpr auto r = translate(Ref(1, 2, 3, 4), 5, 6) == Ref(6, 8, 7, 10);
	static_assert(rows(resize(Ref(1, 2), 5, 6)) == 5);
	static_assert(columns(resize(Ref(1, 2, 3, 4), 5, 6)) == 6);
	static_assert(Ref(1, 2, 3, 4) == Ref(1, 2, 3, 4));
	static_assert(Ref4(1, 2, 3, 4) == XLREF{ 1, 2, 3, 4 });
	static_assert(Ref(1, 2, 3, 4) == XLREF12{ 1, 2, 3, 4 });
#endif // _DEBUG

} // namespace xll