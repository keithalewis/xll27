// xloper.h - XLOPER/XLOPER12 functions
#pragma once
#include <compare>
#include <string>
#include <string_view>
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
	// xltypeNum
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
	// xltypeStr
	// 

	// Allocate a string in Excel memory and return an XLOPER12.
	inline XLOPER12 Str(const std::basic_string_view<XCHAR> str)
	{
		XLOPER12 xStr;

		std::size_t n = str.length();
		ensure(n < 0x7FFF && "Excel strings are limited to 32,767 UTF-16 code units.");
		std::basic_string<XCHAR> s(str);
		// Evaluate "=\"str\"" to get Excel allocated memory.
		s.insert(0, L"=\"").append(L"\"");
		s.insert(0, 1, static_cast<XCHAR>(n + 3)); // count

		XLOPER12 xArg = { .val{ .str = s.data() }, .xltype = xltypeStr };
		int ret = Excel12(xlfEvaluate, &xStr, 1, &xArg);
		ensure(ret == xlretSuccess);

		return xStr;
	}
	// Promote CHAR string to XCHAR string.
	inline XLOPER12 Str(const std::basic_string_view<CHAR> str)
	{
		std::vector<XCHAR> wstr(str.length());
		std::copy_n(str.data(), str.length(), wstr.data());

		return Str(std::basic_string_view<XCHAR>(wstr.data(), wstr.size()));
	}
	constexpr std::wstring_view Str(const XLOPER12& x)
	{
		ensure(xltype(x) == xltypeStr);
		return std::wstring_view(x.val.str + 1, x.val.str[0]);
	}

	// 
	// xltypeBool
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
	// xltypeErr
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
#define XLL_ERR(a, b, c) constexpr XLOPER12 Err##a { .val = {.err = xlerr##a}, .xltype = xltypeErr };
	XLL_TYPE_ERR(XLL_ERR)
#undef XLL_ERR
#ifdef _DEBUG
#define XLL_ERR(a, b, c) \
	static_assert(Err##a.val.err == xlerr##a); \
	static_assert(Err##a.xltype == xltypeErr);
		XLL_TYPE_ERR(XLL_ERR)
#undef XLL_ERR
#endif // _DEBUG

		//
		// TODO: xltypeMulti
		//

	constexpr XLOPER12 Missing {.xltype = xltypeMissing};
	constexpr XLOPER12 Nil{ .xltype = xltypeNil };

	// Simple RAII for types returned from Excel.
	struct OPER : public XLOPER12 {
		constexpr OPER()
			: XLOPER12{ .xltype = xltypeNil }
		{}
		OPER(const OPER& o)
			: XLOPER12(xll::xltype(o) == xltypeStr ? xll::Str(Str(o)) : XLOPER12{ o })
		{}
		OPER& operator=(const OPER& o)
		{
			if (this != &o) {
				if (xll::xltype(o) == xltypeStr) {
					Excel12(xlFree, nullptr, 1, this);
					*this = xll::Str(Str(o));
				}
			}
			// else if xltypeMulti
			else {
				ensure(is_scalar(o) && "OPER assignment not a scalar types");
				val = o.val;
				xltype = o.xltype;
			}

			return *this;
		}
		constexpr OPER(OPER&& o) noexcept
		{
			val = o.val;
			xltype = o.xltype;
			o.xltype = xltypeNil;
		}
		OPER& operator=(OPER&& o) noexcept
		{
			if (this != &o) {
				if (xll::xltype(o) == xltypeStr) {
					Excel12(xlFree, nullptr, 1, this);
					XLOPER12 so = xll::Str(Str(o));
					val = so.val;
					xltype = so.xltype;
				}
				else {
					xltype = o.xltype;
					val = o.val;
				}
				o.xltype = xltypeNil;
			}
			return *this;
		}
		virtual ~OPER()
		{
			if (xltype == xltypeStr) {
				Excel12(xlFree, nullptr, 1, this);
			}
		}

		// Have Excel free the memory for this XLOPER12.
		OPER& XLFree()
		{
			xltype |= xlbitXLFree;
			return *this;
		}

		constexpr OPER(const XLOPER12& x)
			: XLOPER12(xll::xltype(x) == xltypeStr ? xll::Str(Str(x)) : XLOPER12{ x })
		{}
		explicit constexpr OPER(double num) noexcept
			: XLOPER12{ .val{ .num = num }, .xltype = xltypeNum }
		{}
		explicit constexpr OPER(bool xbool) noexcept
			: XLOPER12{ .val{ .xbool = xbool }, .xltype = xltypeBool }
		{}
		constexpr OPER(const std::basic_string_view<XCHAR> str)
			: XLOPER12{ Str(str) }
		{}
		// Disambiguate XCHAR* and bool.
		constexpr OPER(const XCHAR* str)
			: XLOPER12{ Str(str) }
		{}
		constexpr OPER(const std::basic_string_view<CHAR> str)
			: XLOPER12{ Str(str) }
		{}
		constexpr OPER(const CHAR* str)
			: XLOPER12{ Str(str) }
		{}
		// err, ...
	};

	class Multi : public OPER {
		std::vector<OPER> array;
	public:
		Multi(RW rows = 1, COL columns = 1)
			: OPER{}, array(rows* columns, OPER{})
		{
			this->val.array.lparray = array.data();
			this->val.array.rows = rows;
			this->val.array.columns = columns;
			this->xltype = xltypeMulti;
		}
		/*
		// Follwed with .reshape(r,c)
		template<class...Ts>
		Multi(Ts&&... ts)
			: OPER{}, array(sizeof...(ts))
		{
			this->val.array.lparray = array.data();
			this->val.array.rows = 1;
			this->val.array.columns = sizeof...(ts);
			this->xltype = xltypeMulti;
			(array.emplace_back(std::forward<Ts>(ts)), ...);
		}
		*/
		constexpr Multi(const Multi& m)
			: OPER{ m }, array(m.array)
		{
			this->val.array.lparray = array.data();
		}
		constexpr Multi(Multi&& m) noexcept
			: OPER{ std::move(m) }
			, array(std::move(m.array))
		{
			this->val.array.lparray = array.data();
			m.xltype = xltypeNil;
		}
		constexpr Multi& operator=(const Multi& m)
		{
			if (this != &m) {
				OPER::operator=(m);
				array = m.array;
				this->val.array.lparray = array.data();
			}
			return *this;
		}
		~Multi() = default;

		Multi& reshape(RW rows, COL columns)
		{
			ensure(rows * columns == array.size());
			this->val.array.rows = rows;
			this->val.array.columns = columns;

			return *this;
		}
		Multi& resize(RW rows, COL columns)
		{
			array.resize(rows * columns);
			this->val.array.lparray = array.data();
			this->val.array.rows = rows;
			this->val.array.columns = columns;

			return *this;
		}

		// 1-dimensional access to the array elements.
		constexpr OPER& operator[](size_t index)
		{
			ensure(index < array.size());
			return array[index];
		}
		constexpr const OPER& operator[](size_t index) const
		{
			ensure(index < array.size());
			return array[index];
		}
		// 2-dimensional row major access to the array elements.
		constexpr OPER& operator()(RW row, COL col)
		{
			ensure(row < rows(*this) && col < columns(*this));
			return array[row * columns(*this) + col];
		}
		constexpr const OPER& operator()(RW row, COL col) const
		{
			ensure(row < rows(*this) && col < columns(*this));
			return array[row * columns(*this) + col];
		}
		// Assumes lifetime of Multi is longer than the returned XLOPER12.
		const XLOPER12 row(RW r) const
		{
			ensure(r < rows(*this));
			return XLOPER12{ .val{ .array = { .lparray = &this->val.array.lparray[r * columns(*this)], .rows = 1, .columns = columns(*this) } }, .xltype = xltypeMulti };
		}

	};


} // namespace xll
