// xloper.h - XLOPER/XLOPER12 functions
// Copyright (c) KALX, LLC. All rights reserved. No warranty is made.

#pragma once
#include <cmath>
#include <algorithm>
#include <compare>
#include <limits>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include "xlref.h"

namespace xll {

	//
	// xltypeNum(1)
	//

	// Promote double to XLOPER12.
	constexpr XLOPER12 Num(double num) noexcept
	{
		return XLOPER12{ .val{ .num = num }, .xltype = xltypeNum };
	}
	// Extract double/bool/int from XLOPER12.
	constexpr double Num(const XLOPER12& x) noexcept
	{
		double num;

		switch (xltype(x)) {
		case xltypeNum:
			num = x.val.num;
			break;
		case xltypeInt:
			num = x.val.w;// static_cast<double>(x.val.w);
			break;
		case xltypeBool:
			num = x.val.xbool;
			break;
		default:
			num = std::numeric_limits<double>::quiet_NaN();
		}

		return num;
	}
	// Num(1.23) = 2.34 changes value.
	constexpr double& Num(XLOPER12& x)
	{
		ensure(xltype(x) == xltypeNum);
		return x.val.num;
	}
#ifdef _DEBUG
	static_assert(Num(1.23).xltype == xltypeNum, "Num(double) failed");
	static_assert(Num(1.23).val.num == 1.23, "Num(double) failed");
	static_assert(Num(Num(1.23)) == 1.23, "Num(XLOPER) failed");
	static_assert(Num(XLOPER12{ .val{ .num = 1.23 }, .xltype = xltypeNum }) == 1.23, "Num(XLOPER) failed");
	//static_assert(std::isnan(Num(XLOPER12{ .xltype = xltypeNil })), "Num(XLOPER) failed");
#endif // _DEBUG

	//
	// xltypeStr(2)
	// 

	// View on underlying string in XLOPER12.
	constexpr std::basic_string_view<XCHAR> StrView(const XLOPER12& x)
	{
		ensure(xltype(x) == xltypeStr);
		return std::basic_string_view<XCHAR>(x.val.str + 1, x.val.str[0]);
	}
	// Promote CHAR's to XCHAR's and return a wide-character string.
	constexpr std::basic_string<XCHAR> Str(const std::basic_string_view<CHAR> str)
	{
		return std::basic_string<XCHAR>(str.begin(), str.end());
	}

	// 
	// xltypeBool(4)
	//
	constexpr XLOPER12 Bool(bool xbool) noexcept
	{
		return XLOPER12({ .val{ .xbool = xbool }, .xltype = xltypeBool });
	}
	constexpr bool Bool(const XLOPER12& x)
	{
		ensure(xltype(x) == xltypeBool);
		return x.val.xbool;
	}
#ifdef _DEBUG
	static_assert(Bool(true).xltype == xltypeBool, "Bool(bool) failed");
	static_assert(Bool(true).val.xbool == 1, "Bool(bool) failed");
	static_assert(Bool(false).xltype == xltypeBool, "Bool(bool) failed");
	static_assert(Bool(false).val.xbool == 0, "Bool(bool) failed");
#endif // _DEBUG	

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

		// enum Err::Null, ..., Err::NA are the Excel error types.
#define XLL_ERR(a, b, c)  a = xlerr##a,
		enum class Err {
		XLL_TYPE_ERR(XLL_ERR)
	};
#undef XLL_ERR
	constexpr XLOPER12 Err(enum Err err)
	{
		return XLOPER12{ .val{ .err = std::to_underlying(err) }, .xltype = xltypeErr };
	}
	constexpr int Err(const XLOPER12 x)
	{
		ensure(xltype(x) == xltypeErr);
		return x.val.err;
	}

	constexpr XLOPER12 Missing{ .val{ .w = 0 }, .xltype = xltypeMissing };
	constexpr XLOPER12 Nil{ .val{ .w = 0 },  .xltype = xltypeNil };
#ifdef _DEBUG
	static_assert(Missing.xltype == xltypeMissing, "Missing XLOPER12 failed");
	//static_assert(size(Nil) == 0, "Nil XLOPER12 failed");
#endif // _DEBUG

	constexpr XLOPER12 Int(int w) noexcept
	{
		return XLOPER12{ .val{ .w = w }, .xltype = xltypeInt };
	}
	constexpr int Int(const XLOPER12& x)
	{
		ensure(xltype(x) == xltypeInt);
		return x.val.w;
	}
	constexpr int& Int(XLOPER12& x)
	{
		ensure(xltype(x) == xltypeInt);
		return x.val.w;
	}
#ifdef _DEBUG
	static_assert(Int(123).xltype == xltypeInt, "Int(int) failed");
	static_assert(Int(123).val.w == 123, "Int(int) failed");
	static_assert(Int(Int(123)) == 123, "Int(XLOPER) failed");
#endif // _DEBUG

	// Compare two XLOPER12 values for equality.
	constexpr bool equal(const XLOPER12& x, const XLOPER12& y) noexcept
	{
		auto xtype = xltype(x);
		auto ytype = xltype(y);

		if (xtype != ytype)
			return false;

		switch (xtype) {
		case xltypeNum:
			return Num(x) == Num(y);
		case xltypeStr:
			return StrView(x) == StrView(y);
		case xltypeBool:
			return Bool(x) == Bool(y);
			// case xltypeRef
		case xltypeErr:
			return Err(x) == Err(y);
		case xltypeMulti: {
			const auto& xa = x.val.array;
			const auto& ya = y.val.array;
			// Compare the dimensions of the arrays
			if (xa.rows != ya.rows || xa.columns != ya.columns)
				return false;
			// Compare the array array
			const auto n = static_cast<size_t>(xa.rows) * static_cast<size_t>(xa.columns);
			//!!!return std::equal(xa, xa + n, ya, xll::equal);
			for (size_t i = 0; i < n; ++i) {
				if (!equal(xa.lparray[i], ya.lparray[i]))
					return false;
			}
			return true;
		}
		case xltypeMissing:
		case xltypeNil:
			return true;
		case xltypeSRef:
			return SRef(x) == SRef(y);
		case xltypeInt:
			return Int(x) == Int(y);
		default:
			return false;
		}
	}

	constexpr bool operator==(const XLOPER12& x, const XLOPER12& y)
	{
		return equal(x, y);
	}
	constexpr bool operator==(const XLOPER12& x, double num) noexcept
	{
		return x == Num(num);
	}
	constexpr bool operator==(const XLOPER12& x, const std::basic_string_view<XCHAR> str) noexcept
	{
		return StrView(x) == str;
	}
	constexpr bool operator==(const XLOPER12& x, const XCHAR* str)
	{
		return StrView(x) == str;
	}
	constexpr bool operator==(const XLOPER12& x, const CHAR* str)
	{
		return StrView(x) == Str(str);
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

	// Owns strings and actual XLOPER12 arrays through the pointers in its base.
	class OPER : public XLOPER12 {
		static size_t count(RW rows, COL columns)
		{
			ensure(rows >= 0 && columns >= 0);
			const auto r = static_cast<size_t>(rows);
			const auto c = static_cast<size_t>(columns);
			ensure(c == 0 || r <= (std::numeric_limits<size_t>::max)() / c);
			return r * c;
		}
		// Delete Str and Multi arrays.
		static void clear(XLOPER12& x) noexcept
		{
			if (xll::xltype(x) == xltypeStr) {
				delete[] x.val.str;
			}
			else if (xll::xltype(x) == xltypeMulti) {
				for (size_t i = 0; i < xll::size(x); ++i) {
					clear(x.val.array.lparray[i]);
				}
				delete[] x.val.array.lparray;
			}
			x = Nil;
		}
		static void replace(XLOPER12& dst, OPER&& src) noexcept
		{
			XLOPER12 value = src;
			static_cast<XLOPER12&>(src) = Nil;
			clear(dst);
			dst = value;
		}
		void copy(const XLOPER12& x)
		{
			if (xll::xltype(x) == xltypeStr) {
				ensure(x.val.str != nullptr);
				const auto n = static_cast<size_t>(x.val.str[0]) + 1;
				auto str = std::make_unique<XCHAR[]>(n);
				std::copy_n(x.val.str, n, str.get());
				val.str = str.release();
				xltype = xltypeStr;
			}
			else if (xll::xltype(x) == xltypeMulti) {
				const auto n = count(x.val.array.rows, x.val.array.columns);
				ensure(n == 0 || x.val.array.lparray != nullptr);
				OPER result(x.val.array.rows, x.val.array.columns);
				for (size_t i = 0; i < n; ++i) {
					OPER o(x.val.array.lparray[i]);
					replace(result.val.array.lparray[i], std::move(o));
				}
				replace(*this, std::move(result));
			}
			else if (is_scalar(x)) {
				val = x.val;
				xltype = xll::xltype(x);
			}
			else {
				throw std::invalid_argument("Unsupported XLOPER12 type");
			}
		}
		void set_scalar(const XLOPER12& x) noexcept
		{
			XLOPER12 value = x;
			clear(*this);
			static_cast<XLOPER12&>(*this) = value;
		}
	public:
		constexpr OPER() noexcept
			: XLOPER12{ .xltype = xltypeNil }
		{}
		OPER(const OPER& o) : OPER(static_cast<const XLOPER12&>(o)) {}
		OPER& operator=(const OPER& o)
		{
			if (this != &o) {
				OPER value(o);
				replace(*this, std::move(value));
			}
			return *this;
		}
		OPER(OPER&& o) noexcept : XLOPER12{ o }
		{
			static_cast<XLOPER12&>(o) = Nil;
		}
		OPER& operator=(OPER&& o) noexcept
		{
			if (this != &o)
				replace(*this, std::move(o));
			return *this;
		}
		~OPER() {
			clear(*this);
		}

		OPER(const XLOPER12& x) : OPER()
		{
			copy(x);
		}
		OPER& operator=(const XLOPER12& x)
		{
			OPER value(x);
			replace(*this, std::move(value));
			return *this;
		}

		constexpr bool operator==(const XLOPER12& o) const noexcept
		{
			return equal(*this, o);
		}
		constexpr bool operator==(const OPER& o) const noexcept
		{
			return equal(*this, o);
		}

		// xltypeNum(1)
		explicit constexpr OPER(double num) noexcept
			: XLOPER12{ Num(num) }
		{}
		OPER& operator=(double num) noexcept
		{
			set_scalar(Num(num));
			return *this;
		}

		constexpr bool operator==(double num) const noexcept
		{
			return xll::xltype(*this) == xltypeNum && Num(*this) == num;
		}

		// xltypeStr(2)
		explicit OPER(const std::basic_string_view<XCHAR> str) : OPER()
		{
			if (str.size() > 0x7FFF) {
				set_scalar(ErrValue);
			}
			else {
				auto text = std::make_unique<XCHAR[]>(str.size() + 1);
				text[0] = static_cast<XCHAR>(str.size());
				std::copy(str.begin(), str.end(), text.get() + 1);
				val.str = text.release();
				xltype = xltypeStr;
			}
		}
		// Disambiguate XCHAR* and bool.
		explicit OPER(const XCHAR* str)
			: OPER{ std::basic_string_view<XCHAR>(str) }
		{}
		OPER& operator=(const std::basic_string_view<XCHAR> str)
		{
			return *this = OPER{ str };
		}
		OPER& operator=(const XCHAR* str)
		{
			return *this = OPER{ str };
		}
		constexpr bool operator==(const std::basic_string_view<XCHAR> str) const noexcept
		{
			return xll::xltype(*this) == xltypeStr && xll::StrView(*this) == str;
		}
		constexpr bool operator==(const XCHAR* str) const noexcept
		{
			return xll::xltype(*this) == xltypeStr && xll::StrView(*this) == str;
		}

		// Convenience for std::string_view
		explicit OPER(const std::basic_string_view<CHAR> str)
			: OPER{ xll::Str(str) }
		{}
		explicit OPER(const CHAR* str)
			: OPER{ xll::Str(str) }
		{}
		OPER& operator=(const std::basic_string_view<CHAR> str)
		{
			return *this = OPER{ str };
		}
		OPER& operator=(const CHAR* str)
		{
			return *this = OPER{ str };
		}
		bool operator==(const std::basic_string_view<CHAR> str) const
		{
			return xll::xltype(*this) == xltypeStr && xll::StrView(*this) == xll::Str(str);
		}
		bool operator==(const CHAR* str) const
		{
			return xll::xltype(*this) == xltypeStr && xll::StrView(*this) == xll::Str(str);
		}

		// xltypeBool(4)
		explicit constexpr OPER(bool xbool) noexcept
			: XLOPER12{ Bool(xbool) }
		{}
		OPER& operator=(bool xbool) noexcept
		{
			set_scalar(Bool(xbool));
			return *this;
		}
		constexpr bool operator==(bool xbool) const noexcept
		{
			return xll::xltype(*this) == xltypeBool && Bool(*this) == xbool;
		}

		// Array elements are XLOPER12 objects, so access uses a non-owning proxy.
		class cref_t {
		protected:
			const XLOPER12* value;
		public:
			explicit cref_t(const XLOPER12& x) noexcept
				: value(&x)
			{}
			operator const XLOPER12& () const noexcept
			{
				return *value;
			}
			template<class T> bool operator==(const T& other) const
			{
				return OPER(*value) == other;
			}
		};
		class ref_t : public cref_t {
			XLOPER12* target() const noexcept
			{
				return const_cast<XLOPER12*>(value);
			}
		public:
			explicit ref_t(XLOPER12& x) noexcept : cref_t(x) {}
			ref_t& operator=(const ref_t& other)
			{
				OPER copy(static_cast<const XLOPER12&>(other));
				replace(*target(), std::move(copy));
				return *this;
			}
			template<class T> ref_t& operator=(const T& other)
			{
				OPER copy(other);
				replace(*target(), std::move(copy));
				return *this;
			}
		};

		OPER(RW rows, COL columns)
			: OPER()
		{
			const auto n = count(rows, columns);
			auto array = std::make_unique<XLOPER12[]>(n);
			std::fill_n(array.get(), n, Nil);
			val.array.lparray = array.release();
			val.array.rows = rows;
			val.array.columns = columns;
			xltype = xltypeMulti;
		}

		ref_t operator[](size_t index)
		{
			ensure(xll::xltype(*this) == xltypeMulti && index < size(*this));
			return ref_t(val.array.lparray[index]);
		}
		cref_t operator[](size_t index) const
		{
			ensure(xll::xltype(*this) == xltypeMulti && index < size(*this));
			return cref_t(val.array.lparray[index]);
		}
		ref_t operator()(RW row, COL col)
		{
			ensure(xll::xltype(*this) == xltypeMulti && row >= 0 && col >= 0 && row < rows(*this) && col < columns(*this));
			return (*this)[static_cast<size_t>(row) * static_cast<size_t>(columns(*this)) + static_cast<size_t>(col)];
		}
		cref_t operator()(RW row, COL col) const
		{
			ensure(xll::xltype(*this) == xltypeMulti && row >= 0 && col >= 0 && row < rows(*this) && col < columns(*this));
			return (*this)[static_cast<size_t>(row) * static_cast<size_t>(columns(*this)) + static_cast<size_t>(col)];
		}

		OPER& reshape(RW rows, COL columns)
		{
			ensure(xll::xltype(*this) == xltypeMulti && "OPER reshape() not a multi type");
			ensure(count(rows, columns) == size(*this));
			val.array.rows = rows;
			val.array.columns = columns;
			return *this;
		}
		OPER& resize(RW rows, COL columns)
		{
			OPER m(rows, columns);

			if (xll::xltype(*this) == xltypeMulti) {
				const auto _r = std::min(rows, xll::rows(*this));
				const auto _c = std::min(columns, xll::columns(*this));

				for (RW r = 0; r < _r; ++r) {
					for (COL c = 0; c < _c; ++c) {
						m(r, c) = (*this)(r, c);
					}
				}
			}
			else if (xll::size(m) != 0) {
				m[0] = *this;
			}

			return *this = std::move(m);
		}

		// The returned row borrows storage and is invalidated when this value changes.
		const XLOPER12 row(RW r) const
		{
			if (xll::xltype(*this) != xltypeMulti || r < 0 || r >= rows(*this))
				return ErrValue;
			auto* first = val.array.lparray;
			if (columns(*this) != 0)
				first += static_cast<size_t>(r) * static_cast<size_t>(columns(*this));
			return XLOPER12{ .val{ .array = { .lparray = first, .rows = 1, .columns = columns(*this) } }, .xltype = xltypeMulti };
		}

		// xltypeInt(128)
		explicit constexpr OPER(int w) noexcept
			: XLOPER12{ Int(w) }
		{}
		OPER& operator=(int w) noexcept
		{
			set_scalar(Int(w));
			return *this;
		}
		constexpr bool operator==(int w) const noexcept
		{
			return xll::xltype(*this) == xltypeInt && val.w == w;
		}

	};

	static_assert(sizeof(OPER) == sizeof(XLOPER12));

	template<class T>
	inline OPER Multi(const T& t)
	{
		OPER o(1, 1);
		o[0] = t;
		return o;
	}

	// One row multi of ts.
	template<class T, class ...Ts>
	inline OPER Multi(const T& t, const Ts&... ts)
	{
		OPER o(1, sizeof...(ts) + 1);
		o[0] = t;
		size_t i = 1;
		((o[i++] = ts), ...);
		return o;
	}

	// Non-owning Multi
	constexpr XLOPER12 Multi(RW rows, COL columns, XLOPER12* lparray)
	{
		return XLOPER12{ .val{ .array{
			.lparray = lparray, .rows = rows, .columns = columns } },
			.xltype = xltypeMulti };
	}
	/*
	// Non-owning reference to the beginning (n > 0) or end (n < 0) of a Multi
	constexpr XLOPER12 take(int n, const XLOPER12& x)
	{
		if (n > 0) {
			if (rows(x) == 1) {
				n = std::min(n, columns(x));
				return Multi(1, n, x.val.array.lparray);
			}
			else {
				n = std::min(n, rows(x));
				return Multi(n, columns(x), x.val.array.lparray);
			}
		}
		else if (n < 0) {
			if (rows(x) == 1) {
				n = std::min(-n, columns(x) + n);
				return Multi(1, n, x.val.array.lparray + n);
			}
			else {
				n = std::min(-n, rows(x));
				return Multi(
			}
		}

		return Nil; // n == 0
	}
	*/

} // namespace xll
