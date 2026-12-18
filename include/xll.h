// xll.h - Excel add-in header file
// Copyright (c) KALX, LLC. All rights reserved. No warranty is made.
#pragma once
#include <map>
#include <vector>
#include "xladdin.h"
#include "xlexport.h"
#include "xlauto.h"

namespace xll {

	inline OPER addin; // The add-in name.
	inline std::map<OPER, std::vector<OPER>> addins; // The add-in name and its registered functions.

} // namespace xll
