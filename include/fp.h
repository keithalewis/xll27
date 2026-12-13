// Copyright (c) KALX, LLC. All rights reserved. No warranty is made.
#pragma once
#include <cstdint>
#define WINDOWS_LEAN_AND_MEAN                   
#include <Windows.h>
#include "XLCALL.H"	

namespace xll {

	template<INT32 r, INT32 c>
	struct FP12 {
		int rows;
		int columns;
		double array[r*c];
		operator ::FP12() const
		{
			return *this;
		}
	};
}