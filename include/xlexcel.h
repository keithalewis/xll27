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
		OPER o;
		XLOPER12 res;

		std::vector<LPXLOPER12> pxs(xs.size());
		for (size_t i = 0; i < xs.size(); ++i) {
			pxs[i] = &xs[i];
		}
		int ret = ::Excel12v(fn, &res, static_cast<int>(pxs.size()), pxs.data());
		ensure(ret == xlretSuccess && "Excel12v return failed");

		try {
			o = res;
		}
		catch (const std::exception&) {
			if (!is_scalar(res) && xll::size(res) != 0) {
				ret = Excel12(xlFree, nullptr, 1, &res);
				ensure(ret == xlretSuccess && "Excel12 xlFree failed");
			}
			throw;
		}
		catch (...) {
			if (!is_scalar(res) && xll::size(res) != 0) {
				ret = Excel12(xlFree, nullptr, 1, &res);
				ensure(ret == xlretSuccess && "Excel12 xlFree failed");
			}
			throw std::runtime_error("Unknown error occurred");
		}
		if (!is_scalar(res) && xll::size(res) != 0) {
			ret = Excel12(xlFree, nullptr, 1, &res);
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
