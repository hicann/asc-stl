# Header asc/std/cfloat

Provides macros for the precision, range, and representation characteristics of floating-point types

## Usage

```cpp
#include <asc/std/cfloat>
```

For a kernel example, see [flt_eval_method](flt_eval_method.md). This integer describes intermediate evaluation precision. Zero uses the expression type, 1 evaluates float and double at double precision, 2 uses long double, and −1 means indeterminate. The output is the device compiler's mode.

This header forwards the 40 floating-point characteristics specified for C++17/20 from the platform’s `<float.h>`. The FLT_, DBL_ and LDBL_ families describe float, double and long double. The device examples read format parameters or compare floating-point constants at compile time and write integers. Runtime arithmetic support depends on the operation and device type.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [DBL_DECIMAL_DIG](dbl_decimal_dig.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [DBL_DIG](dbl_dig.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [DBL_EPSILON](dbl_epsilon.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [DBL_HAS_SUBNORM](dbl_has_subnorm.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [DBL_MANT_DIG](dbl_mant_dig.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [DBL_MAX](dbl_max.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [DBL_MAX_10_EXP](dbl_max_10_exp.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [DBL_MAX_EXP](dbl_max_exp.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [DBL_MIN](dbl_min.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [DBL_MIN_10_EXP](dbl_min_10_exp.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [DBL_MIN_EXP](dbl_min_exp.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [DBL_TRUE_MIN](dbl_true_min.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [DECIMAL_DIG](decimal_dig.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [FLT_DECIMAL_DIG](flt_decimal_dig.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [FLT_DIG](flt_dig.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [FLT_EPSILON](flt_epsilon.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [FLT_EVAL_METHOD](flt_eval_method.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [FLT_HAS_SUBNORM](flt_has_subnorm.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [FLT_MANT_DIG](flt_mant_dig.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [FLT_MAX](flt_max.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [FLT_MAX_10_EXP](flt_max_10_exp.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [FLT_MAX_EXP](flt_max_exp.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [FLT_MIN](flt_min.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [FLT_MIN_10_EXP](flt_min_10_exp.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [FLT_MIN_EXP](flt_min_exp.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [FLT_RADIX](flt_radix.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [FLT_ROUNDS](flt_rounds.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [FLT_TRUE_MIN](flt_true_min.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [LDBL_DECIMAL_DIG](ldbl_decimal_dig.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [LDBL_DIG](ldbl_dig.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [LDBL_EPSILON](ldbl_epsilon.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [LDBL_HAS_SUBNORM](ldbl_has_subnorm.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [LDBL_MANT_DIG](ldbl_mant_dig.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [LDBL_MAX](ldbl_max.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [LDBL_MAX_10_EXP](ldbl_max_10_exp.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [LDBL_MAX_EXP](ldbl_max_exp.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [LDBL_MIN](ldbl_min.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [LDBL_MIN_10_EXP](ldbl_min_10_exp.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [LDBL_MIN_EXP](ldbl_min_exp.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [LDBL_TRUE_MIN](ldbl_true_min.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
