// xladdin.h - Specify an Excel add-in function or command to be registered.
// Copyright (c) KALX, LLC. All rights reserved. No warranty made.
#pragma once
#include "xlexcel.h"

namespace xll {

		// Register an Excel add-in function or command.
		// The AddIn class defines a name having all the information needed to register a function with Excel.
		class AddIn {
		public:
			AddIn(const AddIn&) = delete;
			AddIn& operator=(const AddIn&) = delete;
			AddIn(AddIn&&) = delete;
			AddIn& operator=(AddIn&&) = delete;
			AddIn(const OPER& name)
				: name_(name)
			{
				XLL_TRACE;
				register_();
			}
			~AddIn() {
				XLL_TRACE;
				unregister_();
			}
	}