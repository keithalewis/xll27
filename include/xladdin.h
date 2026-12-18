// args.h - Arguments for Excel function and macro registration.
// Copyright (c) KALX, LLC. All rights reserved. No warranty made.
#pragma once
#include "xlargs.h"

namespace xll {

	// Individual argument for an add-in function.
	struct Arg {
		OPER type, name, help, init;

		template<is_char_t T>
			requires std::is_same<T, wchar_t>::value || std::is_same<T, char>::value
		Arg(const wchar_t* type, const T* name, const T* help)
			: type(type), name(name), help(help), init(OPER())
		{}
		template<is_char_t T, class U>
			requires std::is_same<T, wchar_t>::value || std::is_same<T, char>::value
		Arg(const wchar_t* type, const T* name, const T* help, U init)
			: type(type), name(name), help(help), init(init)
		{}
	};

	// Arguments for xlfRegister.
	// https://learn.microsoft.com/en-us/office/client-developer/excel/xlfregister-form-1
#define XLL_REGISTER_ARGS(X) \
X(moduleText,    xltypeStr, "Name of the DLL that contains the function.") \
X(procedure,     xltypeStr, "Name of the function to call as it appears in the DLL code.") \
X(typeText,      xltypeStr, "Signature of result type and function arguments.") \
X(functionText,  xltypeStr, "Name of the function as it appears in the Excel function wizard.") \
X(argumentText,  xltypeStr, "Argument text description for the function.") \
X(macroType,     xltypeInt, "Type of function: 0 for hidden, 1 for function, 2 for macro.") \
X(category,      xltypeStr|xltypeNum, "Category of the function in the Function Wizard.") \
X(shortcutText,  xltypeStr, "A one-character, case-sensitive string that specifies the control key assigned to this command.") \
X(helpTopic,     xltypeStr, "URL of the Help topic for the function.") \
X(functionHelp,  xltypeStr, "Telp text for the function.") \
X(argumentHelp[30],  xltypeMulti, "Help text for each argument.") \
X(argumentType,  xltypeMulti, "Type of each argument.") \
X(argumentName,  xltypeMulti, "Name of each argument.") \
X(argumentInit,  xltypeMulti, "Default value of each argument.") \
X(seeAlso,       xltypeMulti, "Names of functions that are related to this function.") \
X(documentation, xltypeStr,  "Documentation for the function.") \

	struct Args {
#define XLL_REGISTER_ARG(name, type, help) OPER name;
		XLL_REGISTER_ARGS(XLL_REGISTER_ARG)
#undef XLL_REGISTER_ARG

		constexpr size_t size() const
		{
			return sizeof(Args) / sizeof(OPER);
		}
		/*
		Args& Procedure(const wchar_t* procedure_ = nullptr)
		{
			if (procedure_) {
				procedure = procedure_;
			}
			auto p = procedure.val.str;
			// Strip leading underscore from C function
			if (p.val.str[1] == L'_') {
				p = OPER(p.val.str + 2, p.val.str[0] - 1);
			}
			// Prepend question mark for C++ name mangling.
			else if (p.val.str[1] != L'?') {
				p = OPER(L"?") & p;
			}
		}
		Args& HelpTopic(const wchar_t* helpTopic_ = nullptr)
		{
			if (helpTopic_) {
				helpTopic = helpTopic_;
			}
			return *this;
		}
		*/
		bool Hidden() const
		{
			return macroType == 0;
		}
		Args& Hide()
		{
			macroType = 0;

			return *this;
		}

		Args& Documentation(std::string_view doc)
		{
			documentation = doc;

			return *this;
		}
		Args& Documentation(std::wstring_view doc)
		{
			documentation = doc;

			return *this;
		}
		/*
		Args& SeeAlso(const std::initializer_list<std::string_view>& see_also)
		{
			for (const auto& s : see_also) {
				seeAlso.append(OPER(s));
			}
			return *this;
		}
		Args& SeeAlso(const std::initializer_list<std::wstring_view>& see_also)
		{
			for (const auto& s : see_also) {
				seeAlso.append(OPER(s));
			}
			return *this;
		}
		*/
		/*
		bool function() const
		{
			return macroType == 0 || macroType == 1;
		}
		void function(bool f)
		{
			macroType = 1;
		}
		bool macro() const
		{
			return macroType == 2;
		}
		void macro(bool m)
		{
			macroType = 2;
		}
		*/
		/*
		// Type of function result.
		constexpr std::wstring_view resultType() const
		{
			return view(typeText, typeText.val.str[2] == '%' ? 2 : 1);
		}
		*/
	};

	inline void FixProcedure()
	{

	}

	struct Macro : public Args {
		template<is_char_t T> 
			Macro(const T* procedure, const T* functionText, const T* shortcut = nullptr)
			: Args{ .procedure = OPER(procedure),
					.functionText = OPER(functionText),
					.macroType = OPER(2),
					.shortcutText = shortcut ? OPER(shortcut) : OPER{} }
		{}
		Macro(const Macro&) = default;
		Macro& operator=(const Macro&) = default;
		~Macro() = default;
	};

	struct Function : public Args {
		template<is_char_t T> 
			Function(const wchar_t* type, const T* procedure, const T* functionText)
			: Args{ .procedure = OPER(procedure),
					.typeText = OPER(type),
					.functionText = OPER(functionText),
					.macroType = OPER(1) }
		{
				// Auto<Register> ar(*this);???
		}
		Function(const Function&) = default;
		Function(Function&&) noexcept = default;
		Function& operator=(const Function&) = default;
		Function& operator=(Function&&) noexcept = default;
		~Function() = default;
		/*
		Function& Arguments(const std::initializer_list<Arg>& args)
		{
			OPER comma(L"");
			for (const auto& arg : args) {
				typeText &= arg.type;
				argumentText &= (comma & arg.name);

				argumentHelp.append(arg.help);
				argumentType.append(arg.type);
				argumentName.append(arg.name);
				argumentInit.append(arg.init);

				comma = OPER(L", ");
			}

			return *this;
		}
		*/
		template<is_char_t T>
			Function& Category(const T* category_)
		{
			category = category_;

			return *this;
		}
		template<is_char_t T>
			Function& FunctionHelp(const T* functionHelp_)
		{
			functionHelp = functionHelp_;

			return *this;
		}
		template<is_char_t T>
			Function& HelpTopic(const T* helpTopic_)
		{
			helpTopic = helpTopic_;

			return *this;
		}
			/*
		Function& Uncalced()
		{
			typeText &= OPER(XLL_UNCALCED);

			return *this;
		}
		Function& Volatile()
		{
			typeText &= OPER(XLL_VOLATILE);

			return *this;
		}
		Function& ThreadSafe()
		{
			typeText &= OPER(XLL_THREAD_SAFE);

			return *this;
		}
		Function& Asynchronous()
		{
			typeText &= OPER(XLL_ASYNCHRONOUS);

			return *this;
		}
		Function& Hide()
		{
			macroType = OPER(0);

			return *this;
		}
		*/
	};

} // namespace xll