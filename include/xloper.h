// xloper.h - XLOPER/XLOPER12 functions
// Copyright (c) KALX, LLC. All rights reserved. No warranty is made.

#pragma once
#include <compare>
#include <span>
#include <string>
#include <string_view>
#include <variant>
#include <vector>
#include "xlref.h"

namespace xll {

	// Compare two XLOPER12 values for equality.
	constexpr bool equal(const XLOPER12& x, const XLOPER12& y)
	{
		auto xtype = xltype(x);
		auto ytype = xltype(y);

		if (xtype != ytype)
			return false;

		switch (xtype) {
		case xltypeNum:
			return x.val.num == y.val.num;
		case xltypeStr:
			return x.val.str[0] == y.val.str[0] && std::wcsncmp(x.val.str, y.val.str, x.val.str[0] + 1) == 0;
		case xltypeBool:
			return x.val.xbool == y.val.xbool;
			// case xltypeRef
		case xltypeErr:
			return x.val.err == y.val.err;
		case xltypeMulti: {
			const auto& xa = x.val.array;
			const auto& ya = y.val.array;
			// Compare the dimensions of the arrays
			if (xa.rows != ya.rows || xa.columns != ya.columns)
				return false;
			// Compare the array elements
			const auto n = xa.rows * xa.columns;
			return std::equal(xa.lparray, xa.lparray + n, ya.lparray, [](const XLOPER12& a, const XLOPER12& b) {
				return equal(a, b); });
		}
		case xltypeMissing:
		case xltypeNil:
			return true;
		case xltypeSRef:
			return x.val.sref.ref == y.val.sref.ref;
		case xltypeInt:
			return x.val.w == y.val.w;
		default:
			return false;
		}
	}

	constexpr bool operator==(const XLOPER12& x, const XLOPER12& y)
	{
		return equal(x, y);
	}

	constexpr RW rows(const XLOPER12& x)
	{
		switch (xltype(x)) {
		case xltypeNil:
		case xltypeMissing:
			return 0;
		case xltypeMulti:
			return x.val.array.rows;
		case xltypeSRef:
			return rows(x.val.sref.ref);
		default:
			return 1;
		}
	}
	constexpr COL columns(const XLOPER12& x)
	{
		switch (xltype(x)) {
		case xltypeNil:
		case xltypeMissing:
			return 0;
		case xltypeMulti:
			return x.val.array.columns;
		case xltypeSRef:
			return columns(x.val.sref.ref);
		default:
			return 1;
		}
	}
	constexpr auto size(const XLOPER12& x)
	{
		return rows(x) * columns(x);
	}

	//
	// xltypeNum(1)
	//
	constexpr XLOPER12 Num(double num)
	{
		return XLOPER12{ .val{ .num = num }, .xltype = xltypeNum };
	}
	static_assert(Num(1.23).xltype == xltypeNum, "Num(doube) failed");
	constexpr double Num(const XLOPER12& x)
	{
		ensure(xltype(x) == xltypeNum);
		return x.val.num;
	}
	// Num(1.23) = 2.34 changes value.
	constexpr double& Num(XLOPER12& x)
	{
		ensure(xltype(x) == xltypeNum);
		return x.val.num;
	}
	static_assert(Num(Num(1.23)) == 1.23, "Num(XLOPER) failed");

	//
	// xltypeStr(2)
	// 
	constexpr std::basic_string_view<XCHAR> Str(const XLOPER12& x)
	{
		ensure(xltype(x) == xltypeStr);
		return std::basic_string_view<XCHAR>(x.val.str + 1, x.val.str[0]);
	}
	// Promote CHAR's to XCHAR's
	constexpr std::basic_string<XCHAR> Str(const std::basic_string_view<CHAR> str)
	{
		return std::basic_string<XCHAR>(str.begin(), str.end());
	}
	// 
	// xltypeBool(4)
	//
	constexpr XLOPER12 Bool(bool xbool)
	{
		return XLOPER12({ .val{ .xbool = xbool }, .xltype = xltypeBool });
	}
	constexpr bool Bool(const XLOPER12& x)
	{
		ensure(xltype(x) == xltypeBool);
		return x.val.xbool;
	}

	//
	// xltypeErr(16)
	// 
	// https://learn.microsoft.com/en-us/office/client-developer/excel/excel-worksheet-and-expression-evaluation#returning-errors
	// xlerrX, Excel error string, error description
#define XLL_TYPE_ERR(X)                                                     \
	X(Null,  "#NULL!",  "intersection of two ranges that do not intersect") \
	X(Div0,  "#DIV/0!", "formula divides by zero")                          \
	X(Value, "#VALUE!", "variable in formula has wrong type")               \
	X(Ref,   "#REF!",   "formula contains an invalid cell reference")       \
	X(Name,  "#NAME?",  "unrecognized formula name or text")                \
	X(Num,   "#NUM!",   "invalid number")                                   \
	X(NA,    "#N/A",    "value not available to a formula.")                \

	// ErrNull, ..., ErrNA are constexpr XLOPER12 values for the Excel error types.
#define XLL_ERR(a, b, c) \
	constexpr XLOPER12 Err##a { .val = {.err = xlerr##a}, .xltype = xltypeErr };

	XLL_TYPE_ERR(XLL_ERR)
#undef XLL_ERR
#ifdef _DEBUG
#define XLL_ERR(a, b, c) \
	static_assert(Err##a.val.err == xlerr##a); \
	static_assert(Err##a.xltype == xltypeErr);

		XLL_TYPE_ERR(XLL_ERR)
#undef XLL_ERR
#endif // _DEBUG

	// Assumes lifetime of OPER is longer than the returned XLOPER12.
	constexpr std::span<XLOPER12> Multi(const XLOPER12& x)
	{
		ensure(xltype(x) == xltypeMulti);
		return std::span<XLOPER12>(x.val.array.lparray, size(x));
	}

	constexpr XLOPER12 Missing { .xltype = xltypeMissing };
	constexpr XLOPER12 Nil{ .xltype = xltypeNil };

	// Simple RAII for types returned from Excel.
	class OPER : public XLOPER12 {
		// xltypeStr and xltypeMulti backing store
		using xstr = std::basic_string<XCHAR>;
		using xvec = std::vector<OPER>;
		std::variant<std::monostate, xstr, xvec> sa;

		void This(const XLOPER12& x)
		{
			ensure(is_scalar(x) or !"OPER::This() not a scalar type");
			sa = std::monostate{};
			this->val = x.val;
			this->xltype = x.xltype;
		}
		void Str()
		{
			//this->val.str = /*const_cast<XCHAR*>*/(std::get<xstr>(sa).c_str(
			this->val.str = &std::get<xstr>(sa)[0];
			this->xltype = xltypeStr;
		}
		void Str(const XLOPER12& x)
		{
			ensure(xll::xltype(x) == xltypeStr);
			sa = xstr(x.val.str, x.val.str[0] + 1);
			Str();
		}
		void Multi()
		{
			ensure(xll::xltype(*this) == xltypeMulti);
			this->val.array.lparray = std::get<xvec>(sa).data();
			this->val.array.rows = rows(*this);
			this->val.array.columns = columns(*this);
			this->xltype = xltypeMulti;
		}
		void Multi(const XLOPER12& x)
		{
			ensure(xll::xltype(x) == xltypeMulti);
			const auto mx = xll::Multi(x);
			sa = xvec(mx.begin(), mx.end());
			Multi();
		}
		void Err(int err = xlerrValue)
		{
			sa = std::monostate{};
			this->val.err = err;
			this->xltype = xltypeErr;
		}
	public:
		constexpr OPER() noexcept
			: XLOPER12{ .xltype = xltypeNil }
		{}
		OPER(const OPER& o)
			: XLOPER12{ o }
		{
			if (xll::xltype(o) == xltypeStr) {
				Str(o);
			}
			else if (xll::xltype(o) == xltypeMulti) {
				Multi(o);
			}
			else {
				This(o);
			}
		}
		OPER& operator=(const OPER& o) noexcept
		{
			if (this != &o) {
				if (xll::xltype(o) == xltypeStr) {
					Str(o);
				}
				else if (xll::xltype(o) == xltypeMulti) {
					Multi(o);
				}
				else {
					This(o);
				}
			}

			return *this;
		}
		constexpr OPER(OPER&& o) noexcept
		{
			if (xll::xltype(o) == xltypeStr) {
				sa = std::move(std::get<xstr>(o.sa));
				Str();
			}
			else if (xll::xltype(o) == xltypeMulti) {
				sa = std::move(std::get<xvec>(o.sa));
				Multi();
			}
			else {
				This(o);
			}
			o.xltype = xltypeNil;
		}
		OPER& operator=(OPER&& o) noexcept
		{
			if (this != &o) {
				if (xll::xltype(o) == xltypeStr) {
					sa = std::move(std::get<xstr>(o.sa));
					Str();
				}
				else if (xll::xltype(o) == xltypeMulti) {
					sa = std::move(std::get<xvec>(o.sa));
					Multi();
				}
				else {
					This(o);
				}
				o.xltype = xltypeNil;
			}
			return *this;
		}
		~OPER() = default;

		constexpr OPER(const XLOPER12& x)
			: XLOPER12{ x }
		{
			if (xll::xltype(x) == xltypeStr) {
				Str(x);
			}
			else if (xll::xltype(x) == xltypeMulti) {
				Multi(x);
			}
			else {
				This(x);
			}
		}

		// xltypeNum(1)
		explicit constexpr OPER(double num) noexcept
			: XLOPER12{ Num(num) }
		{}
		constexpr OPER& operator=(double num) noexcept
		{
			This(Num(num));
			return *this;
		}
		constexpr bool operator==(double num) const noexcept
		{
			return xll::xltype(*this) == xltypeNum && Num(*this) == num;
		}
		
		// xltypeStr(2)
		explicit constexpr OPER(const std::basic_string_view<XCHAR> str) noexcept
		{
			if (str.size() >= 0x7FFF) {
				Err(); // Exceeds maximum string length of 32,767 characters.
			}
			else {
				// insert length of string at the beginning of the string.
				xstr s(str.data(), str.size());
				s.insert(0, 1,static_cast<XCHAR>(str.size()));
				sa = std::move(s);
				Str();
			}
		}
		// Disambiguate XCHAR* and bool.
		explicit constexpr OPER(const XCHAR* str)
			: OPER{ xstr(str) }
		{}
		constexpr OPER& operator=(const std::basic_string_view<XCHAR> str) noexcept
		{
			return *this = OPER{ str };
		}
		constexpr OPER& operator=(const XCHAR* str) noexcept
		{
			return *this = OPER{ str };
		}
		constexpr bool operator==(const std::basic_string_view<XCHAR> str) const noexcept
		{
			return xll::xltype(*this) == xltypeStr && xll::Str(*this) == str;
		}
		constexpr bool operator==(const XCHAR* str) const noexcept
		{
			return xll::xltype(*this) == xltypeStr && xll::Str(*this) == str;
		}
		
		// Convenience for std::string_view
		constexpr OPER(const std::basic_string_view<CHAR> str)
			: OPER { xll::Str(str) }
		{}
		constexpr OPER(const CHAR* str)
			: OPER { xll::Str(str) }
		{}
		constexpr OPER& operator=(const std::basic_string_view<CHAR> str) noexcept
		{
			return *this = OPER{ str };
		}
		constexpr OPER& operator=(const CHAR* str) noexcept
		{
			return *this = OPER{ str };
		}
		constexpr bool operator==(const std::basic_string_view<CHAR> str) const noexcept
		{
			return xll::xltype(*this) == xltypeStr && xll::Str(*this) == xll::Str(str);
		}
		constexpr bool operator==(const CHAR* str) const noexcept
		{
			return xll::xltype(*this) == xltypeStr && xll::Str(*this) == xll::Str(str);
		}

		// xltypeBool(4)
		explicit constexpr OPER(bool xbool) noexcept
			: XLOPER12{ Bool(xbool) }
		{}
		constexpr OPER& operator=(bool xbool) noexcept
		{
			This(Bool(xbool));
			return *this;
		}
		constexpr bool operator==(bool xbool) const noexcept
		{
			return xll::xltype(*this) == xltypeBool && Bool(*this) == xbool;
		}

		// xltypeMulti(64)
		OPER(RW rows, COL columns)
			: sa(xvec(rows * columns, OPER{}))
		{
			this->val.array.lparray = std::get<xvec>(sa).data();
			this->val.array.rows = rows;
			this->val.array.columns = columns;
			this->xltype = xltypeMulti;
		}
		OPER& reshape(RW rows, COL columns)
		{
			ensure(this->xltype == xltypeMulti && "OPER reshape() not a multi type");
			ensure(rows * columns == size(*this));
			this->val.array.rows = rows;
			this->val.array.columns = columns;
			 
			return *this;
		}
		OPER& resize(RW rows, COL columns)
		{
			std::get<xvec>(sa).resize(rows * columns);
			Multi();

			return *this;
		}

		// 1-dimensional access to the array elements.
		constexpr OPER& operator[](size_t index)
		{
			return std::get<xvec>(sa)[index];
		}
		constexpr const OPER& operator[](size_t index) const
		{
			return std::get<xvec>(sa)[index];
		}
		// 2-dimensional row major access to the array elements.
		constexpr OPER& operator()(RW row, COL col)
		{
			return std::get<xvec>(sa)[row * columns(*this) + col];
		}
		constexpr const OPER& operator()(RW row, COL col) const
		{
			return std::get<xvec>(sa)[row * columns(*this) + col];
		}
		// Assumes lifetime of OPER is longer than the returned XLOPER12.
		const XLOPER12 row(RW r) const
		{
			return r < rows(*this)
				? XLOPER12{ .val{ .array = { .lparray = this->val.array.lparray + r * columns(*this), .rows = 1, .columns = columns(*this) } }, .xltype = xltypeMulti }
				: ErrValue;
		}

	};

} // namespace xll
