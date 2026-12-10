// xlstr.h - xltypeStr
#pragma once
#include <string_view>
#include "xltraits.h"

namespace xll {

	template<is_xloper_t T>
	class Str : public T {
		using char_t = typename oper_traits<T>::char_t;
		std::basic_string<char_t> str_;
	public:
		constexpr explicit Str(const char_t* s) : str_(s)
		{
			str_.insert(0, 1, static_cast<char_t>(str_.size()));
			this->val.str = const_cast<char_t*>(str_.c_str());
			this->xltype = xltypeStr;
		}
		constexpr Str(const Str& s) : str_(s.str_)
		{
			this->val.str = const_cast<char_t*>(str_.c_str());
			this->xltype = xltypeStr;
		}
		constexpr Str(Str&& s) noexcept
			: str_(std::move(s.str_))
		{
			this->val.str = const_cast<char_t*>(str_.c_str());
			this->xltype = xltypeStr;
			s.xltype = xltypeNil;
		}
		constexpr Str& operator=(const Str& s)
		{
			str_ = s.str_;
			this->val.str = const_cast<char_t*>(str_.c_str());
			this->xltype = xltypeStr;
			return *this;
		}
		constexpr Str& operator=(Str&& s) noexcept
		{
			str_ = std::move(s.str_);
			this->val.str = const_cast<char_t*>(str_.c_str());
			this->xltype = xltypeStr;
			s.xltype = xltypeNil;
			return *this;
		}
		constexpr ~Str() = default;

		constexpr bool operator==(const Str& s) const
		{
			return str_ == s.str_;
		}
		constexpr bool operator==(const std::basic_string_view<char_t> s) const
		{
			return str_[0] == s.size() && str_.compare(1, str_.size(), s) == 0;
		}

		constexpr const char_t* c_str() const
		{
			return str_.c_str();
		}
	};
	using Str4 = StrX<XLOPER>;
	using Str = StrX<XLOPER12>;

} // namespace xll