// Str.h - xltypeStr
#pragma once
#include <string_view>
#include "xltraits.h"

namespace xll {

	// length of null terminated string
	template<is_char_t C>
	constexpr size_t len(const C* str, size_t n = 0)
	{
		while (str && *str++) {
			++n;
		}

		return n;
	}
	template<is_xloper_t X>
	struct StrX : public X {	
		using char_t = typename xloper_traits<X>::char_t;
		static constexpr char_t empty[] = { 0, 0 };
		
		constexpr StrX()
			: X({ .val{ .str = empty }, .xltype = xltypeStr })
		{ }
		StrX(const char_t* str)
			: X::xltype(xltypeStr)
		{
			if (str) {
				size_t len = len(str);
				X::val.str = new char_t[len + 1];
				X::val.str[0] = static_cast<char_t>(len);
				std::copy_n(str, len, X::val.str + 1);
			}
			else {
				X::val.str = empty;
			}
		}
		StrX(const std::basic_string_view<char_t>& str)
			: X::xltype(xltypeStr)
		{
			if (str.size()) {
				X::val.str = new char_t[str.size() + 1];
				X::val.str[0] = static_cast<char_t>(str.size());
				std::copy_n(str.data(), str.size(), X::val.str + 1);
			}
			else {
				X::val.str = empty;
			}
		}
		StrX(const StrX& str)
			: X::xltype(xltypeStr)
		{
			if (str.X::val.str[0]) {
				size_t len = str.X::val.str[0];
				X::val.str = new char_t[len + 1];
				std::copy_n(str.X::val.str, len + 1, X::val.str);
			}
			else {
				X::val.str = empty;
			}
		}
		StrX& operator=(const StrX& str)
		{
			if (this != &str) {
				if (X::xltype == xltypeStr && X::val.str[0]) {
					delete[] X::val.str;
				}
				X::xltype = xltypeStr;
				if (str.X::val.str[0]) {
					size_t len = str.X::val.str[0];
					X::val.str = new char_t[len + 1];
					std::copy_n(str.X::val.str, len + 1, X::val.str);
				}
				else {
					X::val.str = empty;
				}
			}
			return *this;
		}
		StrX(Str&& str) noexcept
			: X(str)
		{
			str.X::val.str = empty;
			str.X::xltype = xltypeStr;
		}
		StrX& operator=(StrX&& str) noexcept
		{
			if (this != &str) {
				if (X::xltype == xltypeStr && X::val.str[0]) {
					delete[] X::val.str;
				}
				X::xltype = str.X::xltype;
				X::val.str = str.X::val.str;
				str.X::val.str = empty;
				str.X::xltype = xltypeStr;
			}
			return *this;
		}
		~StrX()
		{
			if (X::xltype == xltypeStr && X::val.str[0]) {
				delete[] X::val.str;
			}
		}
		operator const std::basic_string_view<char_t>() const {
			return std::basic_string_view<char_t>(X::val.str + 1, X::val.str[0]); 
		}
	};
	using Str4 = StrX<XLOPER>;
	using Str = StrX<XLOPER12>;

} // namespace xll