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

#ifndef asc_stl_lib_guard_test_cases_asc_std_type_traits_transformation_boundaries_h
#define asc_stl_lib_guard_test_cases_asc_std_type_traits_transformation_boundaries_h

#include <asc/std/type_traits>

namespace asc_stl_test_transformations {
struct left_tag {};
struct right_tag {};
}  // namespace asc_stl_test_transformations

CANN_ASC_STL_BEGIN_NAMESPACE
template <template <class> class LeftQual, template <class> class RightQual>
struct basic_common_reference<::asc_stl_test_transformations::left_tag, ::asc_stl_test_transformations::right_tag,
    LeftQual, RightQual> {
    using type = LeftQual<int>;
};
CANN_ASC_STL_END_NAMESPACE

namespace asc_stl_test_transformations {
namespace s = ::asc::std;
using qualified_function = int() const;
using matrix = const int[][3];
struct changes {
    CANN_ASC_STL_API changes() noexcept(false);
    CANN_ASC_STL_API changes(const changes&) noexcept(false);
    CANN_ASC_STL_API changes(changes&&) noexcept(false);
    CANN_ASC_STL_API changes& operator=(const changes&) noexcept(false);
    CANN_ASC_STL_API changes& operator=(changes&&) noexcept(false);
};
struct converted {
    CANN_ASC_STL_API operator int() const noexcept(false);
};
struct risky_destructor {
    CANN_ASC_STL_API ~risky_destructor() noexcept(false);
};
struct virtual_base {
    virtual ~virtual_base() = default;
};
struct virtual_child : virtual_base {};
struct field_owner {
    int member;
};
struct no_value {};
template <class T>
using identity = T;
template <class T>
using lref = T&;
template <class T, class = void>
struct has_type : s::false_type {};
template <class T>
struct has_type<T, s::void_t<typename T::type>> : s::true_type {};

#define asc_stl_lib_test_check_transform(name, input, expected)           \
    static_assert(s::is_same_v<typename s::name<input>::type, expected>); \
    static_assert(s::is_same_v<s::name##_t<input>, expected>)

asc_stl_lib_test_check_transform(add_const, int*, int* const);
asc_stl_lib_test_check_transform(add_const, int&, int&);
asc_stl_lib_test_check_transform(add_const, int, const int);

asc_stl_lib_test_check_transform(add_cv, int*, int* const volatile);
asc_stl_lib_test_check_transform(add_cv, int&, int&);
asc_stl_lib_test_check_transform(add_cv, const int, const volatile int);

asc_stl_lib_test_check_transform(add_lvalue_reference, int, int&);
asc_stl_lib_test_check_transform(add_lvalue_reference, void, void);
asc_stl_lib_test_check_transform(add_lvalue_reference, int&&, int&);

asc_stl_lib_test_check_transform(add_pointer, int&, int*);
asc_stl_lib_test_check_transform(add_pointer, qualified_function, qualified_function);
asc_stl_lib_test_check_transform(add_pointer, void, void*);

asc_stl_lib_test_check_transform(add_rvalue_reference, int, int&&);
asc_stl_lib_test_check_transform(add_rvalue_reference, const void, const void);
asc_stl_lib_test_check_transform(add_rvalue_reference, int&, int&);

asc_stl_lib_test_check_transform(add_volatile, const int, const volatile int);
asc_stl_lib_test_check_transform(add_volatile, int&, int&);
asc_stl_lib_test_check_transform(add_volatile, int*, int* volatile);

asc_stl_lib_test_check_transform(decay, const int (&)[3], const int*);
using unary_function = int(double);
asc_stl_lib_test_check_transform(decay, unary_function, unary_function*);
asc_stl_lib_test_check_transform(decay, const int&, int);
#undef asc_stl_lib_test_check_transform

using exact = s::aligned_storage<8, 8>::type;
using padded = s::aligned_storage_t<9, 8>;
static_assert(s::is_same_v<padded, s::aligned_storage<9, 8>::type>);
static_assert(sizeof(exact) == 8 && alignof(exact) == 8 && sizeof(padded) >= 9 && sizeof(padded) % 8 == 0);
static_assert(alignof(padded) == 8 && sizeof(s::aligned_storage_t<1, 1>) == 1);
struct alignas(16) block {
    char first;
};
using fit = s::aligned_union<0, char, block>;
using extra = s::aligned_union<17, block, char>;
static_assert(fit::alignment_value == 16 && extra::alignment_value == 16);
static_assert(sizeof(fit::type) >= sizeof(block) && sizeof(extra::type) >= 17);
static_assert(alignof(fit::type) == 16 && alignof(extra::type) == 16);
static_assert(s::is_same_v<fit::type, s::aligned_union_t<0, char, block>>);
static_assert(s::is_same_v<extra::type, s::aligned_union_t<17, block, char>>);
static_assert(s::alignment_of<block[1]>::value == 16 && s::alignment_of_v<block[1]> == 16);
static_assert(s::alignment_of<char>::value == 1 && s::alignment_of_v<char> == 1);

using custom_reference = s::basic_common_reference<left_tag, right_tag, lref, identity>;
static_assert(s::is_same_v<custom_reference::type, int&>);
static_assert(!has_type<s::basic_common_reference<right_tag, left_tag, lref, identity>>::value);
static_assert(!has_type<s::common_reference<>>::value && !has_type<s::common_reference<int*, double>>::value);
static_assert(s::is_same_v<s::common_reference<int&, const int&>::type, const int&>);
static_assert(s::is_same_v<s::common_reference_t<int&, const int&, volatile int&>, const volatile int&>);
static_assert(!has_type<s::common_type<>>::value && !has_type<s::common_type<int*, double>>::value);
static_assert(s::is_same_v<s::common_type<const int&>::type, int> && s::is_same_v<s::common_type_t<short, int>, int>);
static_assert(s::is_same_v<s::conditional<false, int&, const void>::type, const void>);
static_assert(s::is_same_v<s::conditional_t<true, int&, const void>, int&>);
static_assert(s::is_same_v<s::conditional<true, int&, const void>::type, int&>);
static_assert(s::is_same_v<s::conditional_t<false, int&, const void>, const void>);
static_assert(s::conjunction<>::value && s::conjunction_v<>);
static_assert(!s::conjunction<s::false_type, no_value>::value && !s::conjunction_v<s::false_type, no_value>);
static_assert(!s::disjunction<>::value && !s::disjunction_v<>);
static_assert(s::disjunction<s::true_type, no_value>::value && s::disjunction_v<s::true_type, no_value>);
template <class T, class = s::enable_if_t<s::is_integral_v<T>>>
s::true_type accepts_integer(int);
template <class T>
s::false_type accepts_integer(...);
static_assert(!has_type<s::enable_if<false>>::value && s::is_same_v<s::enable_if<true>::type, void>);
static_assert(decltype(accepts_integer<int>(0))::value && !decltype(accepts_integer<int*>(0))::value);
static_assert(s::extent<matrix>::value == 0 && s::extent_v<matrix> == 0);
static_assert(s::extent<matrix, 1>::value == 3 && s::extent_v<matrix, 1> == 3);
static_assert(s::extent<matrix, 2>::value == 0 && s::extent_v<matrix, 2> == 0);
static_assert(s::is_same_v<s::bool_constant<false>, s::false_type> && !s::false_type{}());
static_assert(!s::is_same_v<s::bool_constant<true>, s::false_type> && s::bool_constant<true>{}());
using empty_count = s::integral_constant<unsigned, 0>;
using debt = s::integral_constant<signed char, -1>;
static_assert(empty_count::value == 0u && debt::value == -1);
static_assert(empty_count{}() == 0u && debt{}() == -1 && s::is_same_v<decltype(debt{}()), signed char>);
static_assert(s::is_same_v<debt::type, debt> && !s::is_same_v<debt::type, empty_count>);
static_assert(s::is_same_v<debt::value_type, signed char> && !s::is_same_v<debt::value_type, unsigned char>);
using field = int field_owner::*;
static_assert(s::is_same_v<s::invoke_result<field, field_owner&>::type, int&>);
static_assert(s::is_same_v<s::invoke_result_t<field, const field_owner&>, const int&>);
static_assert(!has_type<s::invoke_result<field, int*>>::value);
static_assert(s::is_constant_evaluated());

#define asc_stl_lib_test_check_property(name, expected, ...) \
    static_assert(s::name<__VA_ARGS__>::value == expected);  \
    static_assert(s::name##_v<__VA_ARGS__> == expected)
asc_stl_lib_test_check_property(is_nothrow_convertible, true, int&, const int&);
asc_stl_lib_test_check_property(is_nothrow_convertible, false, converted, int);
asc_stl_lib_test_check_property(is_nothrow_convertible, false, int*, int);

asc_stl_lib_test_check_property(is_nothrow_copy_assignable, true, int);
asc_stl_lib_test_check_property(is_nothrow_copy_assignable, false, changes);
asc_stl_lib_test_check_property(is_nothrow_copy_assignable, false, const int);

asc_stl_lib_test_check_property(is_nothrow_copy_constructible, true, int);
asc_stl_lib_test_check_property(is_nothrow_copy_constructible, false, changes);
asc_stl_lib_test_check_property(is_nothrow_copy_constructible, true, int&);

asc_stl_lib_test_check_property(is_nothrow_default_constructible, true, int[1]);
asc_stl_lib_test_check_property(is_nothrow_default_constructible, false, changes);
asc_stl_lib_test_check_property(is_nothrow_default_constructible, false, int&);

asc_stl_lib_test_check_property(is_nothrow_destructible, true, int&);
asc_stl_lib_test_check_property(is_nothrow_destructible, false, risky_destructor);
asc_stl_lib_test_check_property(is_nothrow_destructible, false, int[]);

asc_stl_lib_test_check_property(is_nothrow_move_assignable, true, int);
asc_stl_lib_test_check_property(is_nothrow_move_assignable, false, changes);
asc_stl_lib_test_check_property(is_nothrow_move_assignable, false, const int);

asc_stl_lib_test_check_property(is_nothrow_move_constructible, true, int);
asc_stl_lib_test_check_property(is_nothrow_move_constructible, false, changes);
asc_stl_lib_test_check_property(is_nothrow_move_constructible, true, int&);

asc_stl_lib_test_check_property(is_nothrow_swappable, true, int);
asc_stl_lib_test_check_property(is_nothrow_swappable, false, changes);
asc_stl_lib_test_check_property(is_nothrow_swappable, false, const int);

asc_stl_lib_test_check_property(is_nothrow_swappable_with, true, int&, int&);
asc_stl_lib_test_check_property(is_nothrow_swappable_with, false, changes&, changes&);
asc_stl_lib_test_check_property(is_nothrow_swappable_with, false, int&, const int&);

asc_stl_lib_test_check_property(is_swappable, true, int);
asc_stl_lib_test_check_property(is_swappable, false, const int);
asc_stl_lib_test_check_property(is_swappable, true, changes);

asc_stl_lib_test_check_property(is_swappable_with, true, int&, int&);
asc_stl_lib_test_check_property(is_swappable_with, false, int&, const int&);
asc_stl_lib_test_check_property(is_swappable_with, true, changes&, changes&);

asc_stl_lib_test_check_property(is_trivial, true, int[1]);
asc_stl_lib_test_check_property(is_trivial, false, changes);
asc_stl_lib_test_check_property(is_trivial, false, void);

asc_stl_lib_test_check_property(is_trivially_assignable, true, int&, int);
asc_stl_lib_test_check_property(is_trivially_assignable, false, changes&, const changes&);
asc_stl_lib_test_check_property(is_trivially_assignable, false, const int&, int);

asc_stl_lib_test_check_property(is_trivially_constructible, true, int, int);
asc_stl_lib_test_check_property(is_trivially_constructible, false, changes, const changes&);
asc_stl_lib_test_check_property(is_trivially_constructible, true, int&, int&);

asc_stl_lib_test_check_property(is_trivially_copy_assignable, true, int);
asc_stl_lib_test_check_property(is_trivially_copy_assignable, false, changes);
asc_stl_lib_test_check_property(is_trivially_copy_assignable, false, const int);

asc_stl_lib_test_check_property(is_trivially_copy_constructible, true, int);
asc_stl_lib_test_check_property(is_trivially_copy_constructible, false, changes);
asc_stl_lib_test_check_property(is_trivially_copy_constructible, true, int&);

asc_stl_lib_test_check_property(is_trivially_copyable, true, int[1]);
asc_stl_lib_test_check_property(is_trivially_copyable, false, changes);
asc_stl_lib_test_check_property(is_trivially_copyable, false, int&);

asc_stl_lib_test_check_property(is_trivially_default_constructible, true, int[1]);
asc_stl_lib_test_check_property(is_trivially_default_constructible, false, changes);
asc_stl_lib_test_check_property(is_trivially_default_constructible, false, int&);

asc_stl_lib_test_check_property(is_trivially_destructible, true, int[1]);
asc_stl_lib_test_check_property(is_trivially_destructible, false, risky_destructor);
asc_stl_lib_test_check_property(is_trivially_destructible, false, int[]);

asc_stl_lib_test_check_property(has_virtual_destructor, true, virtual_base);
asc_stl_lib_test_check_property(has_virtual_destructor, false, changes);
asc_stl_lib_test_check_property(has_virtual_destructor, true, virtual_child);

asc_stl_lib_test_check_property(has_unique_object_representations, true, unsigned char);
asc_stl_lib_test_check_property(has_unique_object_representations, false, float);
asc_stl_lib_test_check_property(has_unique_object_representations, true, unsigned char[1]);
#undef asc_stl_lib_test_check_property

}  // namespace asc_stl_test_transformations
#endif  // asc_stl_lib_guard_test_cases_asc_std_type_traits_transformation_boundaries_h
