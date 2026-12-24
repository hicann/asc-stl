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

#ifndef asc_stl_lib_guard_test_cases_asc_std_span_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_span_device_checks_h

#include <asc/std/span>
#include <asc/std/array>
#include <asc/std/type_traits>

namespace asc_stl_test_span {
using UbFloatView = asc::std::span<asc_stl_lib_simt_ubuf float>;
#if asc_stl_lib_detail_simd_compilation()
static_assert(asc::std::is_same_v<UbFloatView::pointer, __ubuf__ float*>);
#if defined(__NPU_ARCH__)
static_assert(!asc::std::is_constructible_v<UbFloatView, __gm__ float*, unsigned>);
#endif
#else
static_assert(asc::std::is_same_v<UbFloatView, asc::std::span<float>>);
#endif

template <class S>
CANN_ASC_STL_API constexpr bool check_slices(S s)
{
    for (unsigned first = 0; first <= s.size(); ++first) {
        if (s.first(first).data() != s.data() || s.first(first).size() != first ||
            s.last(first).data() != s.end() - first || s.subspan(first).size() != s.size() - first)
            return false;
        for (unsigned n = 0; n <= s.size() - first; ++n) {
            auto sub = s.subspan(first, n);
            if (sub.data() != s.data() + first || sub.size() != n || sub.empty() != (n == 0))
                return false;
        }
    }
    return s.template first<0>().empty() && s.template last<2>().data() == s.data() + 2 &&
        s.template subspan<1, 2>().back() == 3 && s.template subspan<4>().empty() && s.begin() == s.data() &&
        s.end() == s.data() + 4 && s.rbegin().base() == s.end() && s.rend().base() == s.begin() && s.front() == 1 &&
        s.back() == 4 && s.size_bytes() == 4 * sizeof(int);
}

CANN_ASC_STL_API int check(int seed = 7)
{
    namespace s = asc::std;
    using fixed_type = s::span<int, 2>;
    using read_type = s::span<const int>;
    static_assert(s::ranges::enable_borrowed_range<fixed_type> && s::ranges::enable_borrowed_range<read_type> &&
        !s::ranges::enable_borrowed_range<int[2]>);
    static_assert(
        s::ranges::enable_view<fixed_type> && s::ranges::enable_view<read_type> && !s::ranges::enable_view<int[2]>);
    static_assert(s::dynamic_extent == static_cast<s::size_t>(-1) && read_type::extent == s::dynamic_extent &&
        fixed_type::extent == 2 && s::span<int, 0>::extent == 0);
    static_assert(s::is_same_v<read_type::element_type, const int> && s::is_same_v<read_type::value_type, int>);
    static_assert(s::is_same_v<s::span<volatile int>::value_type, volatile int>);
    static_assert(
        s::is_same_v<fixed_type::size_type, s::size_t> && s::is_same_v<fixed_type::difference_type, s::ptrdiff_t>);
    static_assert(s::is_same_v<fixed_type::pointer, int*> && s::is_same_v<fixed_type::reference, int&>);
    static_assert(
        s::is_same_v<fixed_type::const_pointer, const int*> && s::is_same_v<fixed_type::const_reference, const int&>);
    static_assert(s::is_same_v<read_type::iterator, const int*> &&
        s::is_same_v<fixed_type::reverse_iterator, s::reverse_iterator<int*>>);
    asc::std::span<int, 0> zero;
    asc::std::span<const int> empty;
    int raw[] = {seed - 6, 2, 3, 4};
    asc::std::array<int, 4> array{{1, 2, 3, 4}};
    const auto& const_array = array;
    asc::std::span<int, 4> fixed(raw);
    asc::std::span<int> dynamic(fixed);
    asc::std::span<int, 4> from_pair(raw + 0, raw + 4);
    asc::std::span<int> from_count(raw + 0, 4);
    asc::std::span<const int, 4> immutable(const_array);
    asc::std::span<int> writable(array);
    if (!empty.empty() || !zero.empty() || !check_slices(fixed) || !check_slices(dynamic) || !check_slices(from_pair) ||
        !check_slices(from_count) || !check_slices(immutable))
        return 1;
    writable[3] = 13;
    if (immutable.back() != 13 || asc::std::as_bytes(immutable).size() != sizeof(raw) ||
        asc::std::as_writable_bytes(writable).size() != sizeof(raw))
        return 2;
    if (!asc::std::as_bytes(empty).empty() || !asc::std::as_writable_bytes(zero).empty())
        return 3;
    unsigned char buffer[] = {1, 2};
    asc::std::span<unsigned char, 2> pair(buffer);
    const auto read = asc::std::as_bytes(pair);
    auto write = asc::std::as_writable_bytes(pair);
    static_assert(decltype(read)::extent == 2 && decltype(write)::extent == 2);
    write[1] = static_cast<asc::std::byte>(seed);
    if (read.data() != write.data() || buffer[1] != seed || read[0] != static_cast<asc::std::byte>(1))
        return 4;
    return 0;
}
}  // namespace asc_stl_test_span

#endif  // asc_stl_lib_guard_test_cases_asc_std_span_device_checks_h
