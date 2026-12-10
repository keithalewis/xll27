// xlmulti.h - 2-dimensional array of XLOPERs or XLOPER12s
#pragma once
#include <vector>
#include "xltraits.h"

namespace xll {

	template<is_xloper_t T>
	class Multi : public T {
		using row_t = typename oper_traits<T>::row_t;
		using column_t = typename oper_traits<T>::column_t;
		std::vector<T> array_;
	public:
		constexpr Multi(row_t r, column_t c) : array_(r* c)
		{
			this->val.array.rows = r;
			this->val.array.columns = c;
			this->val.array.lparray = array_.data();
			this->xltype = xltypeMulti;
		}

		constexpr T& operator()(row_t i, column_t j)
		{
			row_t r = this->val.array.rows;
			column_t c = this->val.array.columns;
			return array_[i * c + j];
		}
		constexpr T operator()(row_t i, column_t j) const
		{
			row_t r = this->val.array.rows;
			column_t c = this->val.array.columns;
			return array_[i * c + j];
		}

		// Return row i. Assumes lifetime.
		constexpr const T operator[](row_t i) const
		{
			row_t r = this->val.array.rows;
			column_t c = this->val.array.columns;
			const T* a = array_.data() + i * c;

			return T{ .val = { .array
				= { .lparray = a, .rows = 1, .columns = c } },
				.xltype = xltypeMulti };
		}
	};

} // namespace xll
