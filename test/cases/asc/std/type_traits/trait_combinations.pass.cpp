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

// Include libstdc++ trait declarations before ASC's Clang builtin paths.
#include <array>
#include <asc/std/type_traits>  // NOLINT(build/include_order)

#include <type_traits>

namespace {

namespace ast = asc::std;

struct empty {};
struct final_type final {};
struct base {
    virtual ~base() = default;
};
struct derived : base {};
struct abstract_type {
    virtual void call() = 0;
};
struct throwing_constructor {
    throwing_constructor() noexcept(false);
};
struct deleted_constructor {
    deleted_constructor() = delete;
};
struct callable {
    int operator()(int) const noexcept;
};
struct throwing_callable {
    explicit throwing_callable(int argument) noexcept(false);
    int operator()(int argument) const;
};
struct noncopyable {
    noncopyable() = default;
    noncopyable(const noncopyable&) = delete;
    noncopyable& operator=(const noncopyable&) = delete;
};
union alternative {
    char left;
    int right;
};
enum class scoped : unsigned {};
using unknown_bound = int[];
using multi_rank = int[2][3];

#define asc_stl_lib_test_check_unary_trait(Name, ...) \
    static_assert(((ast::Name<__VA_ARGS__>::value == std::Name<__VA_ARGS__>::value)), #Name)
asc_stl_lib_test_check_unary_trait(has_unique_object_representations, unsigned char);
asc_stl_lib_test_check_unary_trait(has_unique_object_representations, empty);
asc_stl_lib_test_check_unary_trait(has_virtual_destructor, base);
asc_stl_lib_test_check_unary_trait(has_virtual_destructor, empty);
asc_stl_lib_test_check_unary_trait(is_abstract, abstract_type);
asc_stl_lib_test_check_unary_trait(is_abstract, derived);
asc_stl_lib_test_check_unary_trait(is_class, const empty);
asc_stl_lib_test_check_unary_trait(is_class, alternative);
asc_stl_lib_test_check_unary_trait(is_const, const int);
asc_stl_lib_test_check_unary_trait(is_const, const int&);
asc_stl_lib_test_check_unary_trait(is_default_constructible, empty);
asc_stl_lib_test_check_unary_trait(is_default_constructible, deleted_constructor);
asc_stl_lib_test_check_unary_trait(is_empty, empty);
asc_stl_lib_test_check_unary_trait(is_empty, base);
asc_stl_lib_test_check_unary_trait(is_enum, scoped);
asc_stl_lib_test_check_unary_trait(is_enum, unsigned);
asc_stl_lib_test_check_unary_trait(is_final, final_type);
asc_stl_lib_test_check_unary_trait(is_final, empty);
asc_stl_lib_test_check_unary_trait(is_fundamental, void);
asc_stl_lib_test_check_unary_trait(is_fundamental, int*);
asc_stl_lib_test_check_unary_trait(is_lvalue_reference, int&);
asc_stl_lib_test_check_unary_trait(is_lvalue_reference, int&&);
asc_stl_lib_test_check_unary_trait(is_nothrow_default_constructible, empty);
asc_stl_lib_test_check_unary_trait(is_nothrow_default_constructible, throwing_constructor);
asc_stl_lib_test_check_unary_trait(is_nothrow_swappable, int);
asc_stl_lib_test_check_unary_trait(is_nothrow_swappable, noncopyable);
asc_stl_lib_test_check_unary_trait(is_object, multi_rank);
asc_stl_lib_test_check_unary_trait(is_object, const int&);
asc_stl_lib_test_check_unary_trait(is_polymorphic, derived);
asc_stl_lib_test_check_unary_trait(is_polymorphic, final_type);
asc_stl_lib_test_check_unary_trait(is_reference, int&&);
asc_stl_lib_test_check_unary_trait(is_reference, const int);
asc_stl_lib_test_check_unary_trait(is_rvalue_reference, int&);
asc_stl_lib_test_check_unary_trait(is_rvalue_reference, int&&);
asc_stl_lib_test_check_unary_trait(is_standard_layout, empty);
asc_stl_lib_test_check_unary_trait(is_standard_layout, base);
asc_stl_lib_test_check_unary_trait(is_swappable, int);
asc_stl_lib_test_check_unary_trait(is_swappable, noncopyable);
asc_stl_lib_test_check_unary_trait(is_trivial, int);
asc_stl_lib_test_check_unary_trait(is_trivial, throwing_constructor);
asc_stl_lib_test_check_unary_trait(is_trivially_copyable, multi_rank);
asc_stl_lib_test_check_unary_trait(is_trivially_copyable, derived);
asc_stl_lib_test_check_unary_trait(is_union, alternative);
asc_stl_lib_test_check_unary_trait(is_union, empty);
asc_stl_lib_test_check_unary_trait(is_volatile, volatile long);
asc_stl_lib_test_check_unary_trait(is_volatile, volatile long*);
asc_stl_lib_test_check_unary_trait(rank, multi_rank);
asc_stl_lib_test_check_unary_trait(rank, unknown_bound);
asc_stl_lib_test_check_unary_trait(rank, int*);
#undef asc_stl_lib_test_check_unary_trait

#define asc_stl_lib_test_check_trait(Name, ...) \
    static_assert(ast::Name<__VA_ARGS__>::value == std::Name<__VA_ARGS__>::value, #Name)
asc_stl_lib_test_check_trait(is_base_of, base, derived);
asc_stl_lib_test_check_trait(is_base_of, derived, base);
asc_stl_lib_test_check_trait(is_same, int, int);
asc_stl_lib_test_check_trait(is_same, int, const int);
asc_stl_lib_test_check_trait(is_nothrow_constructible, throwing_callable, int);
asc_stl_lib_test_check_trait(is_nothrow_constructible, int, int);
asc_stl_lib_test_check_trait(is_trivially_assignable, int&, int);
asc_stl_lib_test_check_trait(is_trivially_assignable, const int&, int);
asc_stl_lib_test_check_trait(is_trivially_constructible, int, int);
asc_stl_lib_test_check_trait(is_trivially_constructible, throwing_callable, int);
asc_stl_lib_test_check_trait(is_invocable, callable, int);
asc_stl_lib_test_check_trait(is_invocable, callable, int*);
asc_stl_lib_test_check_trait(is_invocable_r, void, callable, int);
asc_stl_lib_test_check_trait(is_invocable_r, int*, callable, int);
asc_stl_lib_test_check_trait(is_nothrow_invocable, callable, int);
asc_stl_lib_test_check_trait(is_nothrow_invocable, throwing_callable, int);
asc_stl_lib_test_check_trait(is_nothrow_invocable_r, int, callable, int);
asc_stl_lib_test_check_trait(is_nothrow_invocable_r, int, throwing_callable, int);
asc_stl_lib_test_check_trait(is_swappable_with, int&, int&);
asc_stl_lib_test_check_trait(is_swappable_with, int&, const int&);
asc_stl_lib_test_check_trait(is_nothrow_swappable_with, int&, int&);
asc_stl_lib_test_check_trait(is_nothrow_swappable_with, noncopyable&, noncopyable&);
#undef asc_stl_lib_test_check_trait

static_assert(ast::is_pointer<int* const>::value && !ast::is_pointer<int&>::value);
static_assert(ast::is_scalar<int*>::value && !ast::is_scalar<std::array<int, 1>>::value);
static_assert(ast::is_signed<float>::value && !ast::is_signed<unsigned>::value);

static_assert(ast::is_swappable_with_v<int&, int&> && !ast::is_swappable_with_v<int&, const int&>);
static_assert(ast::is_nothrow_swappable_with_v<int&, int&> && !ast::is_nothrow_swappable_with_v<int&, int>);
// References can be formed to ordinary functions, but not to cv-qualified function types.
using qualified_function = void() const;
static_assert(ast::is_same_v<ast::add_lvalue_reference_t<void()>, void (&)()>);
static_assert(ast::is_same_v<ast::add_lvalue_reference_t<qualified_function>, qualified_function>);
static_assert(ast::is_same_v<ast::add_rvalue_reference_t<qualified_function>, qualified_function>);
static_assert(!ast::is_swappable_v<qualified_function> && !ast::is_nothrow_swappable_v<qualified_function>);
static_assert(ast::is_unbounded_array<unknown_bound>::value && !ast::is_unbounded_array<multi_rank>::value);
static_assert(std::is_same_v<typename ast::invoke_result<callable, int>::type, int>);
static_assert(std::is_same_v<typename ast::add_const<int>::type, const int>);
static_assert(std::is_same_v<typename ast::add_const<int&>::type, int&>);
static_assert(std::is_same_v<typename ast::add_volatile<const int>::type, const volatile int>);
static_assert(std::is_same_v<typename ast::add_volatile<int&>::type, int&>);
static_assert(std::is_same_v<typename ast::add_cv<int*>::type, int* const volatile>);
static_assert(std::is_same_v<typename ast::add_cv<int&>::type, int&>);

using metadata = ast::integral_constant<int, -7>;
static_assert(metadata{}() == -7);
static_assert(std::is_same_v<metadata::type, metadata> && std::is_same_v<metadata::value_type, int>);
static_assert(ast::aligned_union<1, int, double>::alignment_value == alignof(double));
static_assert(ast::aligned_union<128, char, int>::alignment_value == alignof(int));

struct no_value {};
static_assert(ast::disjunction<ast::false_type, ast::true_type, no_value>::value);
static_assert(!ast::disjunction<ast::false_type, ast::false_type>::value);
static_assert(ast::negation<ast::false_type>::value && !ast::negation<ast::true_type>::value);

template <class T>
using identity = T;

template <class T, class = void>
struct has_type : std::false_type {};
template <class T>
struct has_type<T, std::void_t<typename T::type>> : std::true_type {};
static_assert(!has_type<ast::basic_common_reference<int, double, identity, identity>>::value);
static_assert(!has_type<ast::invoke_result<callable, int*>>::value);
}  // namespace

int main()
{
    return 0;
}
