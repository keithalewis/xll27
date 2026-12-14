// xlexcel.h - Excel* functions
// Copyright (c) KALX, LLC. All rights reserved. No warranty is made.
#pragma once
#include <span>
#include <utility>
#include <vector>
#include "xloper.h"

namespace xll {

	// Add a layer of pointer indirection for the Excel12v function.
	inline OPER Excelv(int fn, std::span<OPER> xs)
	{
		XLOPER12 res;

		std::vector<LPXLOPER12> pxs(xs.size());
		for (size_t i = 0; i < xs.size(); ++i) {
			pxs[i] = &xs[i];
		}
		int ret = ::Excel12v(fn, &res, static_cast<int>(pxs.size()), pxs.data());
		ensure(ret == xlretSuccess && "Excel12v return failed");
		struct result_guard {
			XLOPER12& value;
			bool active;
			~result_guard()
			{
				if (active && Excel12(xlFree, nullptr, 1, &value) != xlretSuccess)
					XLL_ERROR("Excel12 xlFree failed during result cleanup");
			}
		} guard{ res, !is_scalar(res) };
		OPER o(res);
		if (guard.active) {
			ret = Excel12(xlFree, nullptr, 1, &res);
			guard.active = false;
			ensure(ret == xlretSuccess && "Excel12 xlFree failed");
		}

		return o; // may be xltypeErr
	}

	template<class... Ts>
	inline OPER Excel(int fn, Ts&&... ts)
	{
		std::vector<OPER> os;
		os.reserve(sizeof...(ts));
		(os.emplace_back(std::forward<Ts>(ts)), ...);

		return Excelv(fn, std::span<OPER, sizeof...(ts)>(os.data(), os.size()));
	}

} // namespace xll
