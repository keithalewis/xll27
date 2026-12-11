// xll.h - Excel add-in header file
#pragma once
#include <array>
#include <stdexcept>
#include <string_view>
#include "xlexcel.h"


namespace xll {
	// Handle to the DLL module. Used to get the path to the DLL.
	inline HMODULE hModule;
	// GetModuleFileNameW(hModule, path, size) returns the full path to the DLL.
	// Add constants XLL_PATH() and XLL_NAME() to get the path and name of the DLL.
	//std::filesystem::path XLL_PATH();


} // namespace xll
