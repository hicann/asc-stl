/*
 * Copyright 2026 湖北多样性算力应用创新研究院 (Hubei Institute for Heterogeneous Computing Applications)
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef asc_stl_lib_guard_test_cases_asc_std_complex_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_complex_device_checks_h

#include <asc/std/complex>

namespace asc_stl_test_complex {
asc_stl_lib_api bool near_principal(float actual, float expected)
{
    // Allow twelve binary32 epsilons for the elementary operations in the principal-value formula.
    const float scale = ::asc::std::fabs(expected) > 1.0F ? ::asc::std::fabs(expected) : 1.0F;
    return ::asc::std::fabs(actual - expected) <= 12 * ::asc::std::numeric_limits<float>::epsilon() * scale;
}

asc_stl_lib_api bool near_parts(const ::asc::std::complex<float>& actual, float real, float imag)
{
    return near_principal(actual.real(), real) && near_principal(actual.imag(), imag);
}

// Keep each principal-value evaluation shared by the interior and branch-cut probes.
asc_stl_lib_api asc_stl_lib_detail_no_inline bool asinh_near(float x, float y, float real, float imag)
{
    return near_parts(::asc::std::asinh(::asc::std::complex<float>(x, y)), real, imag);
}

asc_stl_lib_api asc_stl_lib_detail_no_inline bool acosh_near(float x, float y, float real, float imag)
{
    return near_parts(::asc::std::acosh(::asc::std::complex<float>(x, y)), real, imag);
}

asc_stl_lib_api int check_inverse_hyperbolic(float two)
{
    // The expected principal values are rounded from independent binary64 evaluations.
    const float half = two * 0.25F;
    if (!asinh_near(half, 1.0F, 0.732857676F, 0.895907481F) || !acosh_near(half, 1.0F, 0.926133031F, 1.22135726F))
        return 10;
    const float minus_three = -1.5F * two;
    if (!asinh_near(minus_three, two, -1.98338703F, 0.570652784F) ||
        !acosh_near(minus_three, two, 1.96863793F, 2.53545483F))
        return 11;
    if (!asinh_near(0.0F, two, 1.31695790F, 1.57079633F) || !asinh_near(-0.0F, two, -1.31695790F, 1.57079633F))
        return 12;
    if (!acosh_near(-0.75F * two, 0.0F, 0.962423650F, 3.14159265F) ||
        !acosh_near(-0.75F * two, -0.0F, 0.962423650F, -3.14159265F))
        return 13;

    // Approach i from the right and 1 from below.
    const float below_one = 1.0F - two * 0x1p-25F;
    const float delta = two * 0x1p-23F;
    if (!asinh_near(delta, below_one, 0.000431452907F, 1.57024372F) ||
        !acosh_near(below_one, -delta, 0.000431452907F, -0.000552594662F))
        return 39;
    // The unscaled fourth powers overflow even though both results are finite.
    const float large = two * 0x1p99F;
    if (!asinh_near(large, -0.5F * large, 70.1194382F, -0.463647604F) ||
        !acosh_near(-0.5F * large, large, 70.1194382F, 2.03444386F))
        return 40;

    namespace s = ::asc::std;
    const float inf = s::numeric_limits<float>::infinity();
    const s::complex<float> corner(-inf, -inf);
    const auto sh = s::asinh(corner);
    const auto ch = s::acosh(corner);
    if (sh.real() != -inf || !near_principal(sh.imag(), -0.785398163F) || ch.real() != inf ||
        !near_principal(ch.imag(), -2.35619449F))
        return 41;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_no_inline int axis_boundaries(float two)
{
    namespace s = ::asc::std;
    using z = s::complex<float>;
    constexpr float pi = 0x1.921fb6p+1F;
    const z scalar(-0.0F);
    if (!s::signbit(scalar.real()) || scalar.imag() != 0.0F || s::signbit(scalar.imag()) ||
        s::arg(z(-two, 0.0F)) != pi || s::arg(z(-two, -0.0F)) != -pi)
        return 18;
    z axis(0.0F, two);
    const float unit = two * 0.5F;
    axis *= z(0.0F, unit);
    if (axis != z(-two, 0.0F))
        return 19;
    axis /= z(0.0F, -unit);
    if (axis != z(0.0F, -two))
        return 19;
    if (&(axis += z(0.0F, two)) != &axis || axis != z{} || &(axis -= -two) != &axis || axis != z(two, 0.0F))
        return 20;
    axis.imag(-two);
    axis = -0.0F;
    if (!s::signbit(axis.real()) || axis.imag() != 0.0F || s::signbit(axis.imag()))
        return 21;
    return 0;
}

asc_stl_lib_api int check_imaginary_arithmetic(float two)
{
    namespace s = ::asc::std;
    using z = s::complex<float>;
    if (z(two, -two) * z(0.0F, 1.0F) != z(two, two))
        return 26;
    if (z(two, -two) + z(-two, two) != z{})
        return 27;
    if (two - z(two, two) != z(0.0F, -two))
        return 28;
    if (z(0.0F, two) / z(-two, 0.0F) != z(0.0F, -1.0F))
        return 29;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_no_inline int check_special_values(float two)
{
    namespace s = ::asc::std;
    using z = s::complex<float>;
    const float nan = s::numeric_limits<float>::quiet_NaN();
    const z negative_zero(-0.0F, -0.0F);
    const auto reflected = s::conj(negative_zero);
    if (!s::signbit(reflected.real()) || s::signbit(reflected.imag()))
        return 22;
    if (!s::signbit(s::imag(negative_zero)) || s::imag(-two) != 0.0F)
        return 23;
    if (s::norm(negative_zero) != 0.0F || s::signbit(s::norm(-0.0F)))
        return 24;
    const z missing(nan, two);
    if (!(missing != missing) || missing == missing)
        return 25;
    if (const int failure = check_imaginary_arithmetic(two))
        return failure;
    if (!(negative_zero == 0.0F) || !(0.0F == negative_zero))
        return 30;
    const z at_origin = s::polar(0.0F, two);
    if (at_origin != z{} || s::polar(two) != z(two, 0.0F))
        return 31;
    const z projected = s::proj(z(nan, -two));
    if (!s::isnan(projected.real()) || projected.imag() != -two)
        return 32;
    if (!s::signbit(s::real(negative_zero)) || !s::signbit(s::real(-0.0F)))
        return 33;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_no_inline bool check_exp_axes(int seed)
{
    namespace s = ::asc::std;
    using z = s::complex<float>;
    const float real_input = static_cast<float>(seed - 7);
    const float angle_scale = static_cast<float>(seed - 6);
    const z zero_axis = s::exp(z(real_input, -0.0F));
    const z opposite = s::exp(z(real_input, angle_scale * 0x1.921fb6p+1F));
    const z quarter_turn = s::exp(z(angle_scale * 0x1.62e43p-1F, angle_scale * 0x1.921fb6p+0F));
    if (zero_axis.real() != 1.0F || zero_axis.imag() != 0.0F || !s::signbit(zero_axis.imag()) ||
        !near_principal(opposite.real(), -1.0F) || !near_principal(opposite.imag(), 0.0F) ||
        !near_principal(quarter_turn.real(), 0.0F) || !near_principal(quarter_turn.imag(), 2.0F))
        return false;
    return true;
}

asc_stl_lib_api asc_stl_lib_detail_no_inline bool check_sqrt_cut(float negative)
{
    namespace s = ::asc::std;
    using z = s::complex<float>;
    const z upper = s::sqrt(z(negative, 0.0F)), lower = s::sqrt(z(negative, -0.0F));
    return upper == z(0, 2) && lower == z(0, -2);
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_large_quotients(float two)
{
    using z = ::asc::std::complex<float>;
    // Both Smith branches overflow an intermediate sum although the quotient is finite.
    const float large = 0x1.8p127F;
    const z equal_scale = z(large, large) / z(two * 0.5F, 1.0F);
    const z imag_scale = z(large, large) / z(two * 0.25F, 1.0F);
    if (equal_scale != z(large, 0) || !near_principal(imag_scale.real() / large, 1.2F) ||
        !near_principal(imag_scale.imag() / large, -0.4F))
        return 16;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_no_inline int check_complex_arithmetic(float two)
{
    namespace s = ::asc::std;
    using z = s::complex<float>;
    if (two == 0.0F)
        return 1;
    const z a(two, -1), b(1, two);
    if (a + b != z(3, 1) || a - b != z(1, -3) || a * b != z(4, 3) || a / b != z(0, -1))
        return 1;
    if (+a != a || -a != z(-2, 1) || a + two != z(4, -1) || two + a != z(4, -1) || a - two != z(0, -1) ||
        two - a != z(0, 1) || a * two != z(4, -2) || two * a != z(4, -2) || a / two != z(1, -0.5F) ||
        two / z(0, two) != z(0, -1))
        return 2;
    const float ten = 5 * two;
    if (ten / z(2 * two, two) != z(2, -1) || ten / z(-two, 2 * two) != z(-1, -2))
        return 15;
    return check_large_quotients(two);
}

template <class AType, class BType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_compound_arithmetic(
    AType& a, BType& b, float two, asc::std::complex<float>& value)
{
    namespace s = ::asc::std;
    using z = s::complex<float>;
    if (two == 0.0F)
        return 4;
    value = a;
    value += b;
    value -= b;
    value *= b;
    if (value != z(4, 3))
        return 17;
    value /= b;
    if (value != a)
        return 3;
    value = two;
    value += two;
    value -= two;
    value *= two;
    value /= two;
    if (!(value == two) || !(two == value) || two != value || value != two || s::real(value) != two ||
        s::imag(value) != 0 || s::real(two) != two || s::imag(two) != 0)
        return 4;
    value.real(-two);
    value.imag(two);
    volatile z vol;
    vol.real(two);
    vol.imag(-two);
    if (vol.real() != two || vol.imag() != -two || value != z(-2, 2))
        return 5;
    static_assert(s::tuple_size<z>::value == 2 && s::is_same_v<s::tuple_element_t<1, z>, float>);
    static_assert(s::is_same_v<decltype(s::get<0>(s::declval<const z&&>())), const float&&>);
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_force_inline int check_component_access(asc::std::complex<float>& value, float two)
{
    namespace s = ::asc::std;
    using z = s::complex<float>;
    z scaled(3, 4);
    scaled *= s::get<0>(scaled);
    if (scaled != z(9, 12) || !s::signbit(s::conj(-two).imag()))
        return 39;
    s::get<0>(value) = two;
    const z frozen = value;
    if (s::get<1>(frozen) != two || s::get<0>(z(two, 4)) != two || s::get<1>(static_cast<const z&&>(frozen)) != two)
        return 6;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_no_inline int check_complex_phase(float two)
{
    namespace s = ::asc::std;
    using z = s::complex<float>;
    const float pi = 0x1.921fb6p+1F;
    const float infinity = s::numeric_limits<float>::infinity();
    if (s::signbit(s::arg(two)) || s::signbit(s::arg(0.0F)) || s::arg(0.0F) != 0.0F || s::arg(infinity) != 0.0F ||
        s::signbit(s::arg(infinity)) || s::arg(-two) != pi || s::arg(-0.0F) != pi || s::arg(-infinity) != pi ||
        !s::isnan(s::arg(s::numeric_limits<float>::quiet_NaN())))
        return 14;
    const z reflected = s::proj(z(-s::numeric_limits<float>::infinity(), -two));
    if (!s::isinf(reflected.real()) || s::signbit(reflected.real()) || reflected.imag() != 0 ||
        !s::signbit(reflected.imag()))
        return 8;
    return 0;
}

asc_stl_lib_api asc_stl_lib_detail_no_inline int check_principal_values(float two)
{
    if (!check_sqrt_cut(-two * two))
        return 9;
    if (const int failure = axis_boundaries(two))
        return failure;
    if (const int failure = check_special_values(two))
        return failure;
    return check_inverse_hyperbolic(two);
}

asc_stl_lib_api int check(int seed = 7)
{
    static_assert(asc::std::is_same_v<asc::std::complex<float>::value_type, float>);
    static_assert(!asc::std::is_same_v<asc::std::complex<float>::value_type, double>);
    namespace s = ::asc::std;
    using z = s::complex<float>;
    const float two = static_cast<float>(seed - 5);
    const z a(two, -1), b(1, two);
    if (const int failure = check_complex_arithmetic(two))
        return failure;
    z value{};
    if (const int failure = check_compound_arithmetic(a, b, two, value))
        return failure;
    if (!check_exp_axes(seed))
        return 38;
    if (const int failure = check_component_access(value, two))
        return failure;
    if (s::conj(a) != z(2, 1) || s::conj(two) != z(2, 0) || s::norm(a) != 5 || s::norm(two) != 4 ||
        s::polar(two) != z(2, 0) || s::polar(two, 0.0F) != z(2, 0) || s::abs(z(3, 4)) != 5 || s::arg(z(1, 0)) != 0 ||
        s::arg(two) != 0 || s::proj(two) != z(2, 0))
        return 7;
    if (const int failure = check_complex_phase(two))
        return failure;
    return check_principal_values(two);
}
}  // namespace asc_stl_test_complex

#endif  // asc_stl_lib_guard_test_cases_asc_std_complex_device_checks_h
