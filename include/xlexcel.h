// xlexcel.h - Excel* functions
#pragma once
#include <span>
#include <vector>
#include "xloper.h"

namespace xll {

	// Add a layer of pointer indirection for the Excel12v function.
	inline OPER Excelv(int fn, std::span<XLOPER12> xs)
	{
		OPER res;

		std::vector<LPXLOPER12> pxs(xs.size());
		for (size_t i = 0; i < xs.size(); ++i) {
			pxs[i] = &xs[i];
		}
		int ret = ::Excel12v(fn, &res, static_cast<int>(pxs.size()), pxs.data());
		ensure(ret == xlretSuccess && "Excel12v return failed");

		return res; // may be xltypeErr
	}

	template<class... Ts>
	inline OPER Excel(int fn, Ts&&... ts)
	{
		std::vector<OPER> os{ OPER(ts)... };
		std::span<XLOPER12, sizeof...(ts)> xs(reinterpret_cast<XLOPER12*>(os.data()), os.size());
		
		return Excelv(fn, xs);
	}

} // namespace xll
