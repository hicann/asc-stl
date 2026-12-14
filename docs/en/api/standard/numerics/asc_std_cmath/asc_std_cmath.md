# Header asc/std/cmath

Provides common scalar math functions and floating-point classification functionality

## Usage

```cpp
#include <asc/std/cmath>
```

Examples recover I/Q phase with [atan2](atan2.md), evaluate GELU with [erf](erf.md) and extract block-floating mantissas with [frexp](frexp.md). Execution support is specified per overload.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [FP_ILOGB0](fp_ilogb0.md) | Macro | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [FP_ILOGBNAN](fp_ilogbnan.md) | Macro | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [FP_INFINITE](fp_infinite.md) | Macro | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [FP_LLOGB0](fp_llogb0.md) | Macro | C++17+ | Host | Ascend 950 |
| [FP_LLOGBNAN](fp_llogbnan.md) | Macro | C++17+ | Host | Ascend 950 |
| [FP_NAN](fp_nan.md) | Macro | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [FP_NORMAL](fp_normal.md) | Macro | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [FP_SUBNORMAL](fp_subnormal.md) | Macro | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [FP_ZERO](fp_zero.md) | Macro | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [INFINITY](infinity.md) | Macro | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [NAN](nan.md) | Macro | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::abs](abs.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::acos (function)](acos.md) | Function | C++17+ | See individual overloads | Ascend 950 |
| [asc::std::acos (function template)](acos_function_template.md) | Function template | C++17+ | Host | Ascend 950 |
| [asc::std::acosf](acosf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::acosh](acosh.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::acoshf](acoshf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::acoshl](acoshl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::acosl](acosl.md) | Function | C++17+ | Host | Ascend 950 |
| [asc::std::asin](asin.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::asinf](asinf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::asinh](asinh.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::asinhf](asinhf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::asinhl](asinhl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::asinl](asinl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::atan](atan.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atan2](atan2.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atan2f](atan2f.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atan2l](atan2l.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::atanf](atanf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atanh](atanh.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atanhf](atanhf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atanhl](atanhl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::atanl](atanl.md) | Function | C++17+ | Host | Ascend 950 |
| [asc::std::cbrt](cbrt.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::cbrtf](cbrtf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::cbrtl](cbrtl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::ceil](ceil.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::ceilf](ceilf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::ceill](ceill.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::copysign](copysign.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::copysignf](copysignf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::copysignl](copysignl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::cos](cos.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::cosf](cosf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::cosh](cosh.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::coshf](coshf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::coshl](coshl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::cosl](cosl.md) | Function | C++17+ | Host | Ascend 950 |
| [asc::std::double_t](double_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::erf](erf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::erfc](erfc.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::erfcf](erfcf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::erfcl](erfcl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::erff](erff.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::erfl](erfl.md) | Function | C++17+ | Host | Ascend 950 |
| [asc::std::exp](exp.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::exp2](exp2.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::exp2f](exp2f.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::exp2l](exp2l.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::expf](expf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::expl](expl.md) | Function | C++17+ | Host | Ascend 950 |
| [asc::std::expm1](expm1.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::expm1f](expm1f.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::expm1l](expm1l.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::fabs](fabs.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::fabsf](fabsf.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::fabsl](fabsl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::fdim](fdim.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::fdimf](fdimf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::fdiml](fdiml.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::float_t](float_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::floor](floor.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::floorf](floorf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::floorl](floorl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::fma](fma.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::fmaf](fmaf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::fmal](fmal.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::fmax](fmax.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::fmaxf](fmaxf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::fmaxl](fmaxl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::fmin](fmin.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::fminf](fminf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::fminl](fminl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::fmod](fmod.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::fmodf](fmodf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::fmodl](fmodl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::fpclassify](fpclassify.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::frexp](frexp.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::frexpf](frexpf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::frexpl](frexpl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::hypot](hypot.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::hypotf](hypotf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::hypotl](hypotl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::ilogb](ilogb.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::ilogbf](ilogbf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::ilogbl](ilogbl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::isfinite](isfinite.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::isgreater](isgreater.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::isgreaterequal](isgreaterequal.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::isinf](isinf.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::isless](isless.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::islessequal](islessequal.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::islessgreater](islessgreater.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::isnan](isnan.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::isnormal](isnormal.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::isunordered](isunordered.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::ldexp](ldexp.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::ldexpf](ldexpf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::ldexpl](ldexpl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::lerp](lerp.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::lgamma](lgamma.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::lgammaf](lgammaf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::lgammal](lgammal.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::llrint](llrint.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::llrintf](llrintf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::llrintl](llrintl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::llround](llround.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::llroundf](llroundf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::llroundl](llroundl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::log](log.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::log10](log10.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::log10f](log10f.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::log10l](log10l.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::log1p](log1p.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::log1pf](log1pf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::log1pl](log1pl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::log2](log2.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::log2f](log2f.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::log2l](log2l.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::logb](logb.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::logbf](logbf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::logbl](logbl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::logf](logf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::logl](logl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::lrint](lrint.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::lrintf](lrintf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::lrintl](lrintl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::lround](lround.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::lroundf](lroundf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::lroundl](lroundl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::modf](modf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::modff](modff.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::nanf](nanf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::nearbyint](nearbyint.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::nearbyintf](nearbyintf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::nearbyintl](nearbyintl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::nextafter](nextafter.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::nextafterf](nextafterf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::nextafterl](nextafterl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::nexttoward](nexttoward.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::nexttowardf](nexttowardf.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::nexttowardl](nexttowardl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::pow](pow.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::powf](powf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::powl](powl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::remainder](remainder.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::remainderf](remainderf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::remainderl](remainderl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::remquo](remquo.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::remquof](remquof.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::rint](rint.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::rintf](rintf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::rintl](rintl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::round](round.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::roundf](roundf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::roundl](roundl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::scalbln](scalbln.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::scalblnf](scalblnf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::scalblnl](scalblnl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::scalbn](scalbn.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::scalbnf](scalbnf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::scalbnl](scalbnl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::signbit](signbit.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::sin](sin.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::sinf](sinf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::sinh](sinh.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::sinhf](sinhf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::sinhl](sinhl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::sinl](sinl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::sqrt](sqrt.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::sqrtf](sqrtf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::sqrtl](sqrtl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::tan](tan.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::tanf](tanf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::tanh](tanh.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::tanhf](tanhf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::tanhl](tanhl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::tanl](tanl.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::tgamma](tgamma.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::tgammaf](tgammaf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::tgammal](tgammal.md) | Function | `C++17+` | Host | Ascend 950 |
| [asc::std::trunc](trunc.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::truncf](truncf.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::truncl](truncl.md) | Function | `C++17+` | Host | Ascend 950 |
