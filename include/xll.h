// xll.h - Excel add-in header file
#pragma once
#include <algorithm>
#include <array>
#include <compare>
#include <concepts>
#include <filesystem>
#include <string_view>
#include <Windows.h>
#include "XLCALL.H"
//#include "xlscalar.h"

namespace xll {
	// Handle to the DLL module. Used to get the path to the DLL.
	HMODULE hModule;
	// GetModuleFileNameW(hModule, path, size) returns the full path to the DLL.
	// Add constants XLL_PATH() and XLL_NAME() to get the path and name of the DLL.
	//std::filesystem::path XLL_PATH();

	template<typename T>
	concept is_xloper_t = std::same_as<T, XLOPER> || std::same_as<T, XLOPER12>;
	template<typename T>
	concept is_char_t = std::same_as<T, CHAR> || std::same_as<T, XCHAR>;

	template<is_xloper_t T>
	struct traits {

	};
	template<>
	struct traits<XLOPER> {
		using xltype_t = XLOPER;
		using char_t = CHAR;
		using row_t = WORD;
		using column_t = WORD;
	};
	template<>
	struct traits<XLOPER12> {
		using xltype_t = XLOPER12;
		using char_t = XCHAR;
		using row_t = DWORD;
		using column_t = DWORD;
	};
	// ??? slicing ???
	template<is_xloper_t T>
	class Str : public T {
		using char_t = typename traits<T>::char_t;
		std::basic_string<char_t> str_;
	public:
		constexpr explicit Str(const char_t* s) : str_(s)
		{
			str_.insert(0, 1, static_cast<char_t>(str_.size()));
			this->val.str = const_cast<char_t*>(str_.c_str());
			this->xltype = xltypeStr;
		}
		constexpr const char_t* c_str() const
		{
			return str_.c_str();
		}
	};

	class Multi : public XLOPER {
		std::vector<XLOPER> array_;
	public:
		constexpr Multi(WORD rows, WORD columns) : array_(rows * columns)
		{
			val.array.rows = rows;
			val.array.columns = columns;
			val.array.lparray = array_.data();
			xltype = xltypeMulti;
		}

	};

} // namespace xll
