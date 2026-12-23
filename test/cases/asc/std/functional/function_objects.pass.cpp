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

#include <asc/std/functional>

#include <functional>
#include <type_traits>
#include <utility>

namespace {

namespace ast = asc::std;

template <class T, class = void>
struct is_transparent : std::false_type {};
template <class T>
struct is_transparent<T, std::void_t<typename T::is_transparent>> : std::true_type {};

template <class Actual, class Transparent, class Reference>
constexpr bool check_binary(bool nonzero_rhs = false)
{
    static_assert(is_transparent<Transparent>::value);
    const int inputs[] = {-9, -1, 0, 2, 11};
    for (int a : inputs) {
        for (int b : inputs) {
            if ((!nonzero_rhs || b != 0) &&
                (Actual{}(a, b) != Reference{}(a, b) || Transparent{}(a, static_cast<long>(b)) != Reference{}(a, b))) {
                return false;
            }
        }
    }
    return true;
}

template <class Actual, class Transparent, class Reference>
constexpr bool check_unary()
{
    static_assert(is_transparent<Transparent>::value);
    const int inputs[] = {-9, -1, 0, 2, 11};
    for (int a : inputs) {
        if (Actual{}(a) != Reference{}(a) || Transparent{}(static_cast<long>(a)) != Reference{}(a)) {
            return false;
        }
    }
    return true;
}

#define asc_stl_lib_test_check_binary(Name, Nonzero) \
    static_assert(check_binary<ast::Name<int>, ast::Name<>, std::Name<int>>(Nonzero))
asc_stl_lib_test_check_binary(plus, false);
asc_stl_lib_test_check_binary(minus, false);
asc_stl_lib_test_check_binary(multiplies, false);
asc_stl_lib_test_check_binary(divides, true);
asc_stl_lib_test_check_binary(modulus, true);
asc_stl_lib_test_check_binary(bit_and, false);
asc_stl_lib_test_check_binary(bit_or, false);
asc_stl_lib_test_check_binary(bit_xor, false);
asc_stl_lib_test_check_binary(equal_to, false);
asc_stl_lib_test_check_binary(not_equal_to, false);
asc_stl_lib_test_check_binary(less, false);
asc_stl_lib_test_check_binary(less_equal, false);
asc_stl_lib_test_check_binary(greater, false);
asc_stl_lib_test_check_binary(greater_equal, false);
asc_stl_lib_test_check_binary(logical_and, false);
asc_stl_lib_test_check_binary(logical_or, false);
#undef asc_stl_lib_test_check_binary

#define asc_stl_lib_test_check_unary(Name) static_assert(check_unary<ast::Name<int>, ast::Name<>, std::Name<int>>())
asc_stl_lib_test_check_unary(negate);
asc_stl_lib_test_check_unary(bit_not);
asc_stl_lib_test_check_unary(logical_not);
#undef asc_stl_lib_test_check_unary

#define asc_stl_lib_test_check_ranges(Name) \
    static_assert(check_binary<ast::ranges::Name, ast::ranges::Name, std::Name<int>>())
asc_stl_lib_test_check_ranges(equal_to);
asc_stl_lib_test_check_ranges(not_equal_to);
asc_stl_lib_test_check_ranges(less);
asc_stl_lib_test_check_ranges(less_equal);
asc_stl_lib_test_check_ranges(greater);
asc_stl_lib_test_check_ranges(greater_equal);
#undef asc_stl_lib_test_check_ranges

static_assert(is_transparent<ast::identity>::value);
static_assert(std::is_same_v<decltype(ast::identity{}(std::declval<const int&>())), const int&>);
static_assert(std::is_same_v<decltype(ast::identity{}(std::declval<int&&>())), int&&>);

#define asc_stl_lib_test_check_placeholder(N) \
    static_assert(ast::is_placeholder<std::decay_t<decltype(ast::placeholders::_##N)>>::value == N)
asc_stl_lib_test_check_placeholder(1);
asc_stl_lib_test_check_placeholder(2);
asc_stl_lib_test_check_placeholder(3);
asc_stl_lib_test_check_placeholder(4);
asc_stl_lib_test_check_placeholder(5);
asc_stl_lib_test_check_placeholder(6);
asc_stl_lib_test_check_placeholder(7);
asc_stl_lib_test_check_placeholder(8);
asc_stl_lib_test_check_placeholder(9);
#undef asc_stl_lib_test_check_placeholder
static_assert(ast::is_placeholder<int>::value == 0);

struct accumulator {
    int value;
    constexpr int operator()(int inc) noexcept
    {
        value += inc;
        return value;
    }
};
using wrapper = ast::reference_wrapper<accumulator>;
static_assert(std::is_same_v<wrapper::type, accumulator>);
static_assert(std::is_same_v<ast::unwrap_reference<wrapper>::type, accumulator&>);
static_assert(std::is_same_v<ast::unwrap_reference<int>::type, int>);

bool check_reference_and_search()
{
    accumulator state{4};
    const wrapper reference(state);
    if (&reference.get() != &state || &ast::identity{}(state) != &state || reference(-1) != 3 || reference(8) != 11 ||
        state.value != 11) {
        return false;
    }
    const int values[] = {1, 2, 1, 2, 3};
    const int pattern[] = {1, 2};
    const int absent[] = {2, 2};
    const ast::default_searcher<const int*> match(pattern, pattern + 2);
    const ast::default_searcher<const int*> miss(absent, absent + 2);
    const ast::default_searcher<const int*> empty(pattern, pattern);
    const auto first = match(values, values + 5);
    const auto second = match(values + 1, values + 5);
    const auto none = miss(values, values + 5);
    const auto short_input = match(values, values + 1);
    const auto no_pattern = empty(values, values);
    return first.first == values && first.second == values + 2 && second.first == values + 2 &&
        second.second == values + 4 && none.first == values + 5 && none.second == values + 5 &&
        short_input.first == values + 1 && short_input.second == values + 1 && no_pattern.first == values &&
        no_pattern.second == values;
}

}  // namespace

int main()
{
    return check_reference_and_search() ? 0 : 1;
}
