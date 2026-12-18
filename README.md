# xll27

TODO: Create VSIX template.

A modern C++ library using the ancient 
[Excel C API](https://learn.microsoft.com/en-us/office/client-developer/excel/developing-excel-xlls) 
that makes it easy to call C, C++, and Fortran from Excel.

One reason for the popularity of Python is that Guido von Rossom made
it possible to call C from Python. His prior work at CWI on 
[ABC](https://homepages.cwi.nl/~steven/abc/programmers/handbook.html)
did not have this option to make it more performant.		

He made sure his Python C API allowed passing pointers to 
an array of `double`s without copying data. 
Here is the code for calling the Cholesky decompostion from 
[numpy](https://github.com/numpy/numpy/blob/4ff27bbc1379eddd8e9a75f5d8ae35bf3388a570/numpy/linalg/umath_linalg.cpp#L2043)

One reason for the unpopularity of the
[Excel C SDK](https://learn.microsoft.com/en-us/office/client-developer/excel/developing-excel-xlls)
is that it is a C API that is non-trivial to call. 
The `xll27` library rectifies this.

Here is how use it to call the Cholesky decomposition:
```
AddIn xai_potrf(
	FunctionX(XLL_FP, "xll_potrf", "POTRF")
	.Arguments({
		Arg(XLL_FP, "array", "is the symmetric positive-definite matrix to be factored into C'C."),
		Arg(XLL_BOOL, "_fill", "is an optional boolean value indicating the lower half need not be filled with 0.")
	})
	.Category(CATEGORY)
	.FunctionHelp("Computes the upper Cholesky factorization of a symmetric (Hermitian) positive-definite matrix.")
	.Documentation(
		"This calls the LAPACK function <code>DPOTRF</code>. "
		"LAPACK uses the lower triangular region of the matrix for scratch. "
		"By default this function overwrites that with zeros. ")
	)
);
FP12* WINAPI xll_potrf(FP12* pa, BOOL fill)
{
#pragma XLLEXPORT
	try {
		ensure(pa->rows == pa->columns || !__FUNCTION__ ": array must be square."));

		lapack_int n = pa->rows;
		lapack_int info;

		info = LAPACKE_dpotrf(LAPACK_ROW_MAJOR, 'L', n, pa->array, n);

		ensure(info == 0);

		// fill in lower portion with zeros
		if (!nofill)
			for (xword i = 1; i < n; ++i)
				memset(pa->array + i * n, 0, i * sizeof(double));
	}
	catch (const std::exception & ex) {
		XLL_ERROR(ex.what());

		return 0;
	}

	return pa;
}
```
the `FP12` type is defined in the C SDK as
```cpp
typedef struct _FP12
{
    INT32 rows;
    INT32 columns;
    double array[1];        /* Actually, array[rows][columns] */
} FP12;
```
It is the key to high performance numerical algoithms 
because it allows passing a pointer to the array of 
`double`s without copying data. All other Excel addins
require marshalling data to and from Excel.

## AddIn

The constructor for the `AddIn` class stores the information needed 
to register a function with Excel.

## OPER storage

An `OPER` publicly inherits from `XLOPER12`. It
owns its strings and its contiguous `XLOPER12` array elements.
Copies are deep, and moves transfer ownership. Array indexing returns a non-owning
element proxy rather than an `OPER&`; the proxy supports assignment and
comparison and is invalidated when its owning array is destroyed or replaced.

`row()` similarly returns a borrowed view. Do not change the inherited `val`
or `xltype` fields directly on an owning `OPER`, because they describe its
owned storage.

## Multiple Add-ins

Multiple add-ins can be loaded into Excel at the same time. 
