// xlexcel.h - Excel* functions
#pragma once
#include <array>
#include "xloper.h"

namespace xll {

	/*
	inline OPER Excelv(int fn, const XLOPER& os)
	{
		OPER res;
		int ret;
		if (xltype(os) == xltypeMulti) {
			const auto& a = os.val.array;
			std::array<LPXLOPER12, cxloper12Max> pos; // must be native XLOPER12
			for (size_t i = 0; i < a.rows * a.columns; ++i) {
				pos[i] = &a.lparray[i];
			}
			ret = ::Excel12v(fn, &res, a.rows * a.columns, &pos[0]);
		}
		else {
			ret = ::Excel12v(fn, &res, 1, const_cast<LPXLOPER12*>(&os));
		}
		ensure(ret == xlretSuccess && "Excel12v return failed");
		ensure(res.xltype != xltypeErr && "Excel12v result failed");
		return res;
	}
	*/

	template<class... Ts>
	inline OPER Excel(int fn, Ts&&... ts)
	{
		OPER res;
		int ret;

		if constexpr (sizeof...(ts) == 0) {
			ret = ::Excel12v(fn, &res, 0, nullptr);
		}
		else {
			std::array os{ std::move(OPER(ts))... };
			LPXLOPER12 pos[sizeof...(ts)]; // must be native XLOPER12
			for (size_t i = 0; i < os.size(); ++i) {
				pos[i] = &os[i];
			}
			// Heap corruption if OPER address passed for res.
			ret = ::Excel12v(fn, &res, sizeof...(ts), &pos[0]);
		}
		ensure(ret == xlretSuccess && "Excel12v return failed");
		ensure(res.xltype != xltypeErr && "Excel12v result failed");

		return res;
	}

} // namespace xll
