// xlref.h - XLREF/XLREF12
#pragma once
#include "xltraits.h"
#include <compare>

namespace xll {

#pragma region XLREF/XLREF12

	// Simple reference to a range.
	template<is_ref_t R>
	struct SRefR : public R {
		using rw_t = ref_traits<R>::rw_t;
		using col_t = ref_traits<R>::col_t;

		constexpr SRefX(const R& sref)
			: R(sref)
		{ }
		// Upper left corner at (x,y) with width w and height h.
		constexpr SRefX(rw_t x, col_t y, rw_t w, col_t h)
			: R{ x, x + w - 1, y, y + h - 1 }
		{ }

		constexpr bool operator==(const SRefR&) const = default;

		constexpr rw_t rows(const SRefR& sref)
		{
			return static_cast<rw_t>(sref.rwLast - sref.rwFirst + 1);
		}
		constexpr col_t columns(const SRefR& sref)
		{
			return static_cast<col_t>(sref.colLast - sref.colFirst + 1);
		}
		constexpr auto size(const SRefR& sref)
		{
			return rows() * columns();
		}
		constexpr SRefR& translate(rw_t dx, col_t dy)
		{
			rwFirst += dx;
			rwLast += dx;
			colFirst += dy;
			colLast + dy;
			
			return *this;
		}
		constexpr SRefR& resize(rw_t w, col_t h)
		{
			rwLast = rwFirst + w - 1;
			colLast = colFirst + h - 1;
			
			return *this;
		}
	};
	using SRef4 = SRefR<XLREF>;
	using SRef = SRefR<XLREF12>;
#ifdef _DEBUG
	/*
	static_assert(SRef4(1,2,3,4) == SRef4(XLREF{ 1,2,3,6 }));
	//static_assert(XLREF12{ 1,2,3,4 } != XLREF{ 1,2,3,5 });
	static_assert(rows(XLREF{ 1,2,4,8 }) == 2);
	static_assert(columns(XLREF12{ 1,2,4,8 }) == 5);
	static_assert(size(XLREF{ 1,2,4,8 }) == 10);
	static_assert(size(XLREF12{ 1,2,4,8 }) == 10);
	*/
#endif // _DEBUG

#pragma endregion

} // namespace xll

constexpr auto rows(const XLREF& sref)
{
	return static_cast<xll::SRef4>(sref).rows();
}
constexpr auto rows(const XLREF12& sref)
{
	return static_cast<xll::SRef>(sref).rows();
}

#pragma region XLMREF/XLMREF12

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
/*
#ifdef _DEBUG
	static_assert(rows(xll::Ref(1, 2, 3, 4)) == 2);
	static_assert(columns(xll::Ref(1, 2, 3, 4)) == 2);
	static_assert(size(xll::Ref(1, 2, 3, 4)) == 4);
	static_assert(size(xll::Ref(XLREF12{ 1, 4, 2, 6 })) == 20);
	//constexpr auto r = translate(xll::Ref(1, 2, 3, 4), 5, 6) == xll::Ref(6, 8, 7, 10);
	//static_assert(rows(resize(xll::Ref(1, 2), 5, 6)) == 5);
	//static_assert(columns(resize(xll::Ref(1, 2, 3, 4), 5, 6)) == 6);
	static_assert(xll::Ref(1, 2, 3, 4) == xll::Ref(1, 2, 3, 4));
	static_assert(xll::Ref4(1, 2, 3, 4) == XLREF{ 1, 2, 3, 4 });
	static_assert(xll::Ref(1, 2, 3, 4) == XLREF12{ 1, 2, 3, 4 });
#endif // _DEBUG
*/
#pragma endregion