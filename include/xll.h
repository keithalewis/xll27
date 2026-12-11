// xll.h - Excel add-in header file
#pragma once
#include <array>
#include <stdexcept>
#include <string_view>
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
	inline HMODULE hModule;
	// GetModuleFileNameW(hModule, path, size) returns the full path to the DLL.
	// Add constants XLL_PATH() and XLL_NAME() to get the path and name of the DLL.
	//std::filesystem::path XLL_PATH();

	// Simple RAII for types returned from Excel.
	struct XLOPERX : public XLOPER12 {
		constexpr XLOPERX()
			: XLOPER12{ .xltype = xltypeNil }
		{}
		constexpr XLOPERX(const XLOPER12& x)
			: XLOPER12(x)
		{}
		explicit constexpr XLOPERX(double num)
			: XLOPER12{ .val{ .num = num }, .xltype = xltypeNum }
		{}
		explicit constexpr XLOPERX(bool xbool)
			: XLOPER12{ .val{ .xbool = xbool }, .xltype = xltypeBool }
		{}
		constexpr XLOPERX(const std::basic_string_view<XCHAR> str)
		{
			std::size_t n = str.length();
			std::basic_string<XCHAR> s(str);

			// Evaluate "=\"str\"" get get Excel allocated memory.
			s.insert(0, L"=\"").append(L"\"");
			s.insert(0, 1, static_cast<XCHAR>(n + 3)); // count

			XLOPER12 xArg = { .val { .str = s.data() }, .xltype = xltypeStr };
			int ret = Excel12(xlfEvaluate, this, 1, &xArg);
			ensure(ret == xlretSuccess);
		}
		constexpr XLOPERX(const XCHAR* str)
			: XLOPERX(std::basic_string_view(str))
		{}	
		XLOPERX(const XLOPERX&) = delete;
		XLOPERX(XLOPERX&& x) noexcept
		{
			val = x.val;
			xltype = x.xltype;
			x.xltype = xltypeNil;
		}
		XLOPERX& operator=(const XLOPERX&) = delete;
		XLOPERX& operator=(XLOPERX&&) = delete;
		~XLOPERX()
		{
			if (!(xltype & xlbitXLFree)) {
				int ret;
				XLOPER12 xRet;
				ret = Excel12(xlFree, &xRet, 1, this);
				// check ret and xRet
			}
		}
	};
	//static_assert(XLOPERX(1.23).xltype == xltypeNum);

} // namespace xll
