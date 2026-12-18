// fms_error.h - error reporting
// Copyright (c) KALX, LLC. All rights reserved. No warranty is made.
#pragma once
#pragma push_macro("near")
#undef near

#include <exception>
#include <format>
#include <source_location>
#include <string>
#include <string_view>

namespace fms {

	// Exception based on location and source.
	class error : public std::exception {
		std::string message;
	public:
		// file: <file>
		// line: <line>
		//[func: <func>]
		// mesg: <mesg>
		error(std::string_view mesg, const std::source_location& loc = std::source_location::current())
			: message{ std::format(
				"file: {}\nline: {}", 
				loc.file_name(), loc.line()) }
		{
			if (loc.function_name()) {
				message.append("\nfunc: ").append(loc.function_name());
			}
			message.append("\nmesg: ").append(mesg);
		}
		error(const error&) = default;
		error(error&&) noexcept = default;
		error& operator=(const error&) = default;
		error& operator=(error&&) noexcept = default;
		~error() noexcept = default;

		// near: <near>
		// here: ---^
		error& near(const std::string_view& text, int here = 0)
		{
			if (!text.empty()) {
				message.append("\nnear: ").append(text);
				if (here > 0) {
					message.append("\nhere: ").append(here, '-').append("^");
				}
			}

			return *this;
		}

		// throw error("mesg")[.at("near"[, here])];
		const char* what() const noexcept override
		{
			return message.c_str();
		}

	};
#pragma pop_macro("near")
} // namespace fms
