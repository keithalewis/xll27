// xll.h - Excel add-in header file
#pragma once
#include "xltraits.h"

// TODO: fix to retrun more infot
#define XLL_HASH_(x) #x
#define XLL_HASH(x) XLL_HASH_(x)
#define ensure(x) if (!(x)) { \
	throw std::runtime_error(__FILE__ ": line: " XLL_HASH(__LINE__) ": failed: " #x); }

// TODO: fix to turn off errors.
#define XLL_ERROR(msg) MessageBoxA(NULL, msg, "XLL Error", MB_OK)

namespace xll {
	// Handle to the DLL module. Used to get the path to the DLL.
	//HMODULE hModule;
	// GetModuleFileNameW(hModule, path, size) returns the full path to the DLL.
	// Add constants XLL_PATH() and XLL_NAME() to get the path and name of the DLL.
	//std::filesystem::path XLL_PATH();

	// Simple RAII for types returned from Excel.
	template<is_xloper_t X>
	struct XLOPERX : public X {
		XLOPERX() 
			: X{ .xltype = xltypeNil } 
		{ }
		XLOPERX(const X& x) 
			: X(x) 
		{ }
		XLOPERX(const XLOPERX&) = delete;
		XLOPERX(XLOPERX&&) = delete;
		XLOPERX& operator=(const XLOPERX&) = delete;
		XLOPERX& operator=(XLOPERX&&) = delete;
		~XLOPERX()
		{
			oper_traits<X>::Excel(xlFree, nullptr, 1, this);
		}
	};

} // namespace xll
