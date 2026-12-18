// xltraits.h - Specialize pre and post 2007 Excel data types
// Copyright (c) KALX, LLC. All rights reserved. No warranty is made.

// Top level include.
#pragma once
#define NOMINMAX
#define WINDOWS_LEAN_AND_MEAN                   
#include <Windows.h>
#include "XLCALL.H"	
#include <concepts>
#include <stdexcept>
#include <type_traits>

// TODO: fix to return more info
#define XLL_HASH_(x) #x
#define XLL_HASH(x) XLL_HASH_(x)
#define ensure(x) if (!(x)) { \
	throw std::runtime_error(__FILE__ ": line: " XLL_HASH(__LINE__) ": failed: " #x); }

// TODO: use Cancel to turn off errors.
// XLL_ERROR(Str(OPER))
inline int XLL_ERROR(LPCSTR msg, LPCSTR title = "XLL Error") {
	return MessageBoxA(NULL, msg, title, MB_OK);
}
inline int XLL_ERROR(LPCWSTR msg, LPCWSTR title = L"XLL Error") {
	return MessageBoxW(NULL, msg, title, MB_OK);
}

namespace xll {

	// Excel character types for xltypeStr.
	template<class C>
	concept is_char_t = std::same_as<C, CHAR> || std::same_as<C, XCHAR>;
#ifdef _DEBUG
	static_assert(is_char_t<CHAR>, "is_char_t failed for CHAR");
	static_assert(is_char_t<XCHAR>, "is_char_t failed for XCHAR");
	static_assert(is_char_t<WCHAR>, "is_char_t failed for WCHAR");
	static_assert(is_char_t<wchar_t>, "is_char_t failed for wchar_t");
	static_assert(!is_char_t<int>, "is_char_t failed for int");
#endif // _DEBUG

	// Single reference to range.
	template<class R>
	concept is_ref_t = std::same_as<R, XLREF> || std::same_as<R, XLREF12>;

	// Multiple range references
	template<class R>
	concept is_mref_t = std::same_as<R, XLMREF> || std::same_as<R, XLMREF12>;

	// Primary Excel data types.
	template<class X>
	concept is_xloper_t = std::same_as<X, XLOPER> || std::same_as<X, XLOPER12>;

	// Specialize for REF/REF12
	template<is_ref_t R>
	struct ref_traits {
		using ref_t = R;
		using rw_t = typename decltype(R::rwFirst);
		using col_t = typename decltype(R::colFirst);
	};

	// Specialize for XLOPER/XLOPER12
	template<is_xloper_t X>
	struct oper_traits {
	};
	template<>
	struct oper_traits<XLOPER> {
		using xltype_t = WORD;
		using xloper_t = XLOPER;
		using str_t = LPSTR;
		using bool_t = WORD;
		using char_t = CHAR;
		using int_t = short int;
		using err_t = WORD;
		using rw_t = WORD;
		using col_t = BYTE;
		using sref_t = XLREF;
		using mref_t = XLMREF;
	};
	template<>
	struct oper_traits<XLOPER12> {
		using xltype_t = DWORD;
		using xloper_t = XLOPER12;
		using str_t = LPWSTR;
		using char_t = XCHAR;
		using bool_t = BOOL;
		using int_t = int;
		using err_t = WORD;
		using rw_t = RW;
		using col_t = COL;
		using sref_t = XLREF12;
		using mref_t = XLMREF12;
	};
#ifdef _DEBUG
	static_assert(std::same_as<oper_traits<XLOPER>::mref_t, XLMREF>);
	static_assert(std::same_as<oper_traits<XLOPER12>::char_t, XCHAR>);
#endif // _DEBUG
	
} // namespace xll
