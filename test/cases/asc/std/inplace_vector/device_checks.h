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

#ifndef asc_stl_lib_guard_test_cases_asc_std_inplace_vector_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_inplace_vector_device_checks_h

#include <asc/std/inplace_vector>

namespace asc_stl_test_inplace_vector {
struct reference_entry {
    int& value;
    int* calls;
    asc_stl_lib_api reference_entry(int& i, int* p) noexcept : value(i), calls(p)
    {}
    asc_stl_lib_api reference_entry(const reference_entry&) = default;
    asc_stl_lib_api reference_entry& operator=(const reference_entry& b) noexcept
    {
        value = b.value;
        return *this;
    }
    friend asc_stl_lib_api void swap(
        reference_entry& a, reference_entry& b) noexcept  // NOLINT(build/include_what_you_use)
    {
        ++*a.calls;
        int tmp = a.value;
        a.value = b.value;
        b.value = tmp;
    }
};

struct fixed_identity {
    fixed_identity() = delete;
    fixed_identity(const fixed_identity&) = delete;
    fixed_identity& operator=(const fixed_identity&) = delete;
};

struct odd {
    asc_stl_lib_api bool operator()(int n) const
    {
        return n % 2 != 0;
    }
};

struct counted_lifetime {
    int* live;
    asc_stl_lib_api explicit counted_lifetime(int* count) noexcept : live(count)
    {
        ++*live;
    }
    asc_stl_lib_api ~counted_lifetime()
    {
        --*live;
    }
};
asc_stl_lib_api int lifetime_edges()
{
    int live = 0;
    {
        asc::std::inplace_vector<counted_lifetime, 2> values;
        values.clear();
        values.unchecked_emplace_back(&live);
        values.unchecked_emplace_back(&live);
        if (values.try_emplace_back(&live) || live != 2)
            return 1;
        values.pop_back();
        if (live != 1)
            return 2;
        values.clear();
        values.clear();
        if (live != 0)
            return 3;
        values.unchecked_emplace_back(&live);
    }
    return live == 0 ? 0 : 4;
}

template <class ValuesType, class ReadType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_slot_capacity(int seed, ValuesType& values, ReadType& read)
{
    const int original = seed;
    const auto inserted = values.try_push_back(original);
    if (!inserted || &*inserted != values.data() || &values.front() != &values.back() || &read.front() != read.data() ||
        &read.back() != read.data() || read.end() != read.data() + 1)
        return 2;
    if (values.try_push_back(original) || values.try_push_back(seed + 1) || values.size() != 1 || read[0] != seed)
        return 3;
    return 0;
}

asc_stl_lib_api int single_slot(int seed)
{
    using vector_type = asc::std::inplace_vector<int, 1>;
    vector_type values;
    const vector_type& read = values;
    static_assert(vector_type::capacity() == 1 && vector_type::max_size() == 1);
    if (read.cbegin() != read.cend() || values.begin() != values.end() || values.data() != read.data())
        return 1;
    if (const int failure = check_slot_capacity(seed, values, read))
        return failure;
    values[0] += 1;
    values.swap(values);
    vector_type* same = &values;
    if (&(values = *same) != same || &(values = static_cast<vector_type&&>(*same)) != same || read[0] != seed + 1)
        return 4;
    if (values.erase_if(odd{}) != 0 || values.erase(read.cbegin(), read.cend()) != values.end() || !values.empty())
        return 5;
    if (values.erase(values.cbegin(), values.cend()) != values.end())
        return 6;
    if (&values.unchecked_push_back(seed) != values.data() || values.erase_if(odd{}) != 1 || !values.empty())
        return 7;
    return 0;
}

asc_stl_lib_api int check_reference_swap(int seed)
{
    namespace s = asc::std;
    int swaps = 0, left = seed, right = seed + 1;
    s::inplace_vector<reference_entry, 1> ref_left, ref_right;
    ref_left.unchecked_emplace_back(left, &swaps);
    ref_right.unchecked_emplace_back(right, &swaps);
    ref_left.swap(ref_right);
    if (swaps != 1 || left != seed + 1 || right != seed || ref_left.front().value != left ||
        ref_right.front().value != right)
        return 8;
    return 0;
}

asc_stl_lib_api int check_empty_capacity()
{
    using empty_only = asc::std::inplace_vector<fixed_identity, 0>;
    empty_only first;
    empty_only second(first);
    first = static_cast<empty_only&&>(second);
    second.swap(first);
    if (!second.empty() || first.size() != 0)
        return 7;
    asc::std::inplace_vector<int, 0> zero;
    auto empty_copy = zero;
    auto empty_moved = static_cast<decltype(zero)&&>(empty_copy);
    empty_copy = zero;
    zero = static_cast<decltype(zero)&&>(empty_moved);
    empty_copy.swap(zero);
    if (!zero.empty() || zero.capacity() || zero.data() || zero.try_push_back(5) || zero.erase_if(odd{}) != 0)
        return 1;
    return 0;
}

template <class AType, class CType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_sequence_access(AType& a, const CType& c, int one)
{
    if (&a.unchecked_push_back(one) != a.data() || &a.unchecked_push_back(2) != a.data() + 1 || !a.try_push_back(one) ||
        !a.try_emplace_back(4) || a.try_emplace_back(5) || a.try_push_back(6))
        return 2;
    if (a.size() != a.max_size() || a.begin() != c.cbegin() || a.end() != c.cend() || c.begin() != c.data() ||
        c.end() != c.data() + 4 || a.front() != 1 || c.front() != 1 || a.back() != 4 || c.back() != 4 || c[1] != 2)
        return 3;
    return 0;
}

asc_stl_lib_api int check_erase(asc::std::inplace_vector<int, 4>& values, int seed)
{
    namespace s = asc::std;
    *values.rbegin() = 1;
    if (s::erase(values, 1) != 2 || values.size() != 2 || values.front() != seed || values.back() != 2)
        return 4;
    if (s::erase_if(values, odd{}) != 1 || values.size() != 1 || *values.crbegin() != 2)
        return 5;
    if (s::erase(values, short{2}) != 1 || values.rbegin() != values.rend())
        return 6;
    return 0;
}

asc_stl_lib_api int reverse_and_erase(int seed)
{
    namespace s = asc::std;
    s::inplace_vector<int, 0> zero;
    if (zero.rbegin() != zero.rend() || zero.crbegin() != zero.crend() || s::erase(zero, seed) != 0 ||
        s::erase_if(zero, odd{}) != 0)
        return 1;

    s::inplace_vector<int, 4> values;
    const auto& read = values;
    if (read.rbegin() != read.rend() || s::erase(values, seed) != 0)
        return 2;
    values.unchecked_push_back(1);
    values.unchecked_push_back(seed);
    values.unchecked_push_back(2);
    values.unchecked_push_back(4);
    if (values.rbegin().base() != values.end() || read.rend().base() != read.begin() ||
        read.crend().base() != read.cbegin() || *read.crbegin() != 4 || *(values.rend() - 1) != 1)
        return 3;

    return check_erase(values, seed);
}

asc_stl_lib_api int check(int seed = 7)
{
    namespace s = asc::std;
    if (const int failure = check_reference_swap(seed))
        return failure;
    using empty_vector = s::inplace_vector<int, 0>;
    using one_vector = s::inplace_vector<int, 1>;
    static_assert(
        s::is_same_v<empty_vector::const_iterator, const int*> && s::is_same_v<one_vector::const_iterator, const int*>);
    static_assert(
        s::is_same_v<empty_vector::const_pointer, const int*> && s::is_same_v<one_vector::const_pointer, const int*>);
    static_assert(s::is_same_v<empty_vector::const_reference, const int&> &&
        s::is_same_v<one_vector::const_reference, const int&>);
    static_assert(s::is_same_v<empty_vector::difference_type, __PTRDIFF_TYPE__> &&
        s::is_same_v<one_vector::difference_type, __PTRDIFF_TYPE__>);
    static_assert(s::is_same_v<empty_vector::iterator, int*> && s::is_same_v<one_vector::iterator, int*>);
    static_assert(s::is_same_v<empty_vector::pointer, int*> && s::is_same_v<one_vector::pointer, int*>);
    static_assert(s::is_same_v<empty_vector::reference, int&> && s::is_same_v<one_vector::reference, int&>);
    static_assert(
        s::is_same_v<empty_vector::size_type, __SIZE_TYPE__> && s::is_same_v<one_vector::size_type, __SIZE_TYPE__>);
    static_assert(s::is_same_v<empty_vector::value_type, int> && s::is_same_v<one_vector::value_type, int>);
    if (const int failure = reverse_and_erase(seed))
        return 30 + failure;
    if (const int failure = lifetime_edges())
        return 10 + failure;
    if (const int failure = single_slot(seed))
        return 20 + failure;
    using seq = asc::std::inplace_vector<int, 4>;
    if (const int failure = check_empty_capacity())
        return failure;
    seq a;
    const seq& c = a;
    int one = seed - 6;
    if (const int failure = check_sequence_access(a, c, one))
        return failure;
    seq b(c);
    seq d(static_cast<seq&&>(b));
    d = c;
    b.clear();
    b = static_cast<seq&&>(d);
    if (b.erase(b.cbegin() + 1) != b.begin() + 1 || b[1] != 1 || b.erase(b.cend(), b.cend()) != b.end() ||
        b.erase_if(odd{}) != 2 || b.size() != 1 || b[0] != 4)
        return 4;
    a.swap(b);
    if (a.size() != 1 || a[0] != 4 || b.size() != 4 || b[0] != 1)
        return 5;
    b.erase(b.begin() + 1, b.end());
    b.pop_back();
    b.unchecked_emplace_back(9);
    return b.size() == 1 && b.front() == 9 ? 0 : 6;
}
}  // namespace asc_stl_test_inplace_vector

#endif  // asc_stl_lib_guard_test_cases_asc_std_inplace_vector_device_checks_h
