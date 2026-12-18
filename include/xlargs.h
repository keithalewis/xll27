// xlargs.h - Specify an Excel add-in function or command to be registered.
// Copyright (c) KALX, LLC. All rights reserved. No warranty made.
#pragma once
#include "xlexcel.h"

namespace xll {

	// https://learn.microsoft.com/en-us/office/client-developer/excel/xlfregister-form-1#data-types
	// Argument types for Excel Functions
	// XLL_XXX, Excel4, Excel12, description
#define XLL_ARG_TYPE(X)                                                          \
		X(BOOL,     "A", "A",  "short int used as logical")                          \
		X(DOUBLE,   "B", "B",  "double")                                             \
		X(CSTRING,  "C", "C%", "XCHAR* to C style NULL terminated unicode string")   \
		X(PSTRING,  "D", "D%", "XCHAR* to Pascal style byte counted unicode string") \
		X(DOUBLE_,  "E", "E",  "pointer to double")                                  \
		X(CSTRING_, "F", "F%", "reference to a null terminated unicode string")      \
		X(PSTRING_, "G", "G%", "reference to a byte counted unicode string")         \
		X(USHORT,   "H", "H",  "unsigned 2 byte int")                                \
		X(WORD,     "H", "H",  "unsigned 2 byte int")                                \
		X(SHORT,    "I", "I",  "signed 2 byte int")                                  \
		X(LONG,     "J", "J",  "signed 4 byte int")                                  \
		X(FP,       "K", "K%", "pointer to struct FP")                               \
		X(BOOL_,    "L", "L",  "reference to a boolean")                             \
		X(SHORT_,   "M", "M",  "reference to signed 2 byte int")                     \
		X(LONG_,    "N", "N",  "reference to signed 4 byte int")                     \
		X(LPOPER,   "P", "Q",  "pointer to OPER struct (never a reference type)")    \
		X(LPXLOPER, "R", "U",  "pointer to XLOPER struct")                           \
		X(VOLATILE, "!", "!",  "called every time sheet is recalculated")            \
		X(UNCALCED, "#", "#",  "dereferencing uncalculated cells returns old value") \
		X(VOID,     "",  ">",  "return type to use for asynchronous functions")      \
		X(THREAD_SAFE,  "", "$", "declares function to be thread safe")              \
		X(CLUSTER_SAFE, "", "&", "declares function to be cluster safe")             \
		X(ASYNCHRONOUS, "", "X", "declares function to be asynchronous")             \
		X(UINT,     "H", "H",  "unsigned 2 byte int")                                \
		X(INT,      "J", "J",  "signed 4 byte int")                                  \

#define XLL_L(s) L##s
#define XLL_ARG(a,b,c,d) constexpr const wchar_t* XLL_##a##4 = XLL_L(b);
	XLL_ARG_TYPE(XLL_ARG)
#undef XLL_ARG

#define XLL_ARG(a,b,c,d) constexpr const wchar_t* XLL_##a = XLL_L(c);
		XLL_ARG_TYPE(XLL_ARG)
#undef XLL_ARG
#undef XLL_L

} // namespace xll