// xlexcel.h - Excel* functions
// Copyright (c) KALX, LLC. All rights reserved. No warranty is made.
#pragma once
#include <span>
#include <utility>
#include <vector>
#include "xloper.h"

// https://learn.microsoft.com/en-us/office/client-developer/excel/calling-into-excel-from-the-dll-or-xll#return-values 
// xlretX, description
#define XLL_RET_TYPE(X)                                                      \
	X(Success,                "success")                                \
	X(Abort,                  "macro halted")                           \
	X(InvXlfn,                "invalid function number")                \
	X(InvCount,               "invalid number of arguments")            \
	X(InvXloper,              "invalid OPER structure")                 \
	X(StackOvfl,              "stack overflow")                         \
	X(Failed,                 "command failed")                         \
	X(Uncalced,               "uncalculated cell")                      \
	X(NotThreadSafe,          "not allowed during multi-threaded calc") \
	X(InvAsynchronousContext, "invalid asynchronous function handle")   \
	X(NotClusterSafe,         "not supported on cluster")               \

namespace xll {

	constexpr const char* xlret_description(int ret) noexcept
	{
#define XLL_RET(a,b) if (ret == xlret##a) return b;
		XLL_RET_TYPE(XLL_RET)
#undef XLL_RET
		return "xlret type unknown";
	}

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
		if (ret != xlretSuccess) {
			throw std::runtime_error(xlret_description(ret));
		}

		try {
			o = res; // might throw
		}
		catch (const std::exception&) {
			if (!is_scalar(res) && xll::size(res) != 0) {
				ret = Excel12(xlFree, nullptr, 1, &res);
				if (ret != xlretSuccess) {
					throw std::runtime_error(xlret_description(ret));
				}
			}
			throw;
		}
		catch (...) {
			if (!is_scalar(res) && xll::size(res) != 0) {
				ret = Excel12(xlFree, nullptr, 1, &res);
				if (ret != xlretSuccess) {
					throw std::runtime_error(xlret_description(ret));
				}
			}
		}
		if (!is_scalar(res) && xll::size(res) != 0) {
			ret = Excel12(xlFree, nullptr, 1, &res);
			if (ret != xlretSuccess) {
				throw std::runtime_error(xlret_description(ret));
			}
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
