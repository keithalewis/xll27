// xloper.h - XLOPER/XLOPER12 functions
// Copyright (c) KALX, LLC. All rights reserved. No warranty is made.

#pragma once
#include <compare>
#include <string>
#include <string_view>
#include <variant>
#include <vector>
#include "xltraits.h"

namespace xll {

	// XLOPER memory management flags. 
	// https://learn.microsoft.com/en-us/office/client-developer/excel/memory-management-in-excel
	constexpr WORD xlbitFree = xlbitXLFree | xlbitDLLFree;

	// Remove xlbit flags from type.
	constexpr auto xltype(const XLOPER& x)
	{
		return x.xltype & ~(xlbitFree);
	}
	constexpr auto xltype(const XLOPER12& x)
	{
		return x.xltype & ~(xlbitFree);
	}
#ifdef _DEBUG
	static_assert(xltype(XLOPER{ .val{ .num = 0 }, .xltype = xltypeNum | xlbitXLFree }) == xltypeNum,
		"xltype() failed for XLOPER");
	static_assert(xltype(XLOPER12{ .val{ .num = 0 }, .xltype = xltypeNum | xlbitDLLFree }) == xltypeNum,
		"xltype() failed for XLOPER12");
#endif // _DEBUG

	// Types not involving allocation.
	constexpr int xltypeScalar = xltypeNum | xltypeBool | xltypeErr
		| xltypeMissing | xltypeNil | xltypeSRef | xltypeInt;

	constexpr bool is_scalar(const XLOPER& x)
	{
		// xltypeBigData is xltypeStr | xltypeInt, but is not a scalar type.
		return xltype(x) == xltypeBigData ? false : (xltype(x) & xltypeScalar);
	}
	constexpr bool is_scalar(const XLOPER12& x)
	{
		// xltypeBigData is xltypeStr | xltypeInt, but is not a scalar type.
		return xltype(x) == xltypeBigData ? false : (xltype(x) & xltypeScalar);
	}
#ifdef _DEBUG
	static_assert(is_scalar(XLOPER{ .val{ .num = 0 }, .xltype = xltypeNum }), "isScalar failed for XLOPER");
	static_assert(!is_scalar(XLOPER12{ .val{ .num = 0 }, .xltype = xltypeBigData }), "isScalar failed for XLOPER12");
#endif // _DEBUG

	// xltypeSRef
	constexpr RW rows(const XLREF12& ref)
	{
		return ref.rwLast - ref.rwFirst + 1;
	}
	constexpr COL cols(const XLREF12& ref)
	{
		return ref.colLast - ref.colFirst + 1;
	}
	// A simple reference type for working with Excel references.
	struct Ref : public XLREF12 {
		constexpr Ref(const XLREF12& ref)
			: XLREF12(ref)
		{}
		constexpr Ref(RW first, COL last, RW width, COL height)
			: XLREF12{ .rwFirst = first, .rwLast = first + width - 1, .colFirst = last, .colLast = last + height - 1 }
		{}
	};
	constexpr bool operator==(const Ref& lhs, const Ref& rhs)
	{
		return std::tie(lhs.rwFirst, lhs.rwLast, lhs.colFirst, lhs.colLast)
			== std::tie(rhs.rwFirst, rhs.rwLast, rhs.colFirst, rhs.colLast);
	}
#ifdef _DEBUG
	static_assert(Ref(XLREF12{ .rwFirst = 1, .rwLast = 2, .colFirst = 3, .colLast = 4 }) == Ref(1, 3, 2, 2),
		"Ref constructor failed");
#endif // _DEBUG
	// Promote XLREF12 to XLOPER12.
	constexpr XLOPER12 Ref(const XLREF12& ref)
	{
		return XLOPER12{ .val{ .sref = { .ref = ref } }, .xltype = xltypeSRef };
	}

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
	constexpr bool operator!=(const XLOPER12& x, const XLOPER12& y)
	{
		return !equal(x, y);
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
			return cols(x.val.sref.ref);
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

		constexpr XLOPER12 Missing {
		.xltype = xltypeMissing
	};
	constexpr XLOPER12 Nil{ .xltype = xltypeNil };

	// Simple RAII for types returned from Excel.
	class OPER : public XLOPER12 {
		// xltypeStr and xltypeMulti backing store
		using xstr = std::basic_string<XCHAR>;
		using xvec = std::vector<OPER>;
		std::variant<xstr, xvec> sa;

		void This(const XLOPER12& x)
		{
			// ensure(is_scalar(x) && "OPER::This() not a scalar type");
			this->val = x.val;
			this->xltype = x.xltype;
		}
		void Str()
		{
			// ensure(std::holds_alternative<xstr>(sa) && "OPER not a string type");
			this->val.str = const_cast<XCHAR*>(std::get<xstr>(sa).c_str());
			this->xltype = xltypeStr;
		}
		void Multi()
		{
			//ensure(std::holds_alternative<xvec>(sa) && "OPER not a multi type");
			this->val.array.lparray = std::get<xvec>(sa).data();
			this->val.array.rows = rows(*this);
			this->val.array.columns = columns(*this);
			this->xltype = xltypeMulti;
		}
		void Err()
		{
			this->val.err = xlerrValue;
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
				sa = std::get<xstr>(o.sa);
				Str();
			}
			else if (xll::xltype(o) == xltypeMulti) {
				sa = std::get<xvec>(o.sa);
				Multi();
			}
			else {
				This(o);
			}
		}
		OPER& operator=(const OPER& o) noexcept
		{
			if (this != &o) {
				if (xll::xltype(o) == xltypeStr) {
					sa = std::get<xstr>(o.sa);
					Str();
				}
				else if (xll::xltype(o) == xltypeMulti) {
					sa = std::get<xvec>(o.sa);
					Multi();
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

		/*
		constexpr OPER(const XLOPER12& x)
			: XLOPER12{ x }
		{
			if (xll::xltype(x) == xltypeStr) {
				*this = xll::Str(Str(x));
			}
			else if (xll::xltype(x) == xltypeMulti) {
				array.resize(size(x));
				std::copy_n(x.val.array.lparray, size(x), array.data());
				this->val.array.lparray = array.data();
				this->val.array.rows = rows(x);
				this->val.array.columns = columns(x);
				xltype = xltypeMulti;
			}
		}
		*/

		//
		// xltypeNum(1)
		//
		explicit constexpr OPER(double num) noexcept
			: XLOPER12{ Num(num) }
		{}

		explicit constexpr OPER(const std::basic_string_view<XCHAR> str) noexcept
		{
			if (str.size() >= 0x7FFF) {
				Err(); // Exceeds maximum string length of 32,767 characters.
			}
			else {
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
		
		// Convenience for std::string_view
		constexpr OPER(const std::basic_string_view<CHAR> str)
			: OPER { xll::Str(str) }
		{}
		constexpr OPER(const CHAR* str)
			: OPER { xll::Str(str) }
		{}
		

		// xltypeBool(4)
		explicit constexpr OPER(bool xbool) noexcept
			: XLOPER12{ Bool(xbool) }
		{}

		// xltypeMulti(64)
		OPER(RW rows, COL columns)
			: sa(xvec(rows* columns, OPER{}))
		{
			this->val.array.lparray = std::get<xvec>(sa).data();
			Multi();
		}
		OPER& reshape(RW rows, COL columns)
		{
			ensure(this->xltype == xltypeMulti && "OPER reshape() not a multi type");
			ensure(rows * columns == std::get<xvec>(sa).size());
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
