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

#ifndef asc_stl_lib_guard_test_cases_asc_std_atomic_support_atomic_alias_boundaries_h
#define asc_stl_lib_guard_test_cases_asc_std_atomic_support_atomic_alias_boundaries_h

#include <asc/std/atomic>
#include <asc/std/cstddef>
#include <asc/std/cstdint>
#include <asc/std/limits>
#include <asc/std/new>
#include <asc/std/type_traits>

namespace asc_stl_test_atomic {

template <class A, class T>
asc_stl_lib_host_simt_api asc_stl_lib_detail_no_inline bool check_atomic_alias(void* workspace)
{
    namespace s = asc::std;
    static_assert(s::is_same_v<A, s::atomic<T>> && s::is_same_v<typename A::value_type, T>);
    static_assert(!s::is_copy_constructible_v<A> && A::is_always_lock_free);
    const T low = s::numeric_limits<T>::lowest();
    const T high = s::numeric_limits<T>::max();
    A* cell = ::new (workspace) A(low);
    T expected = high;
    const bool changed =
        cell->compare_exchange_strong(expected, high, s::memory_order_acq_rel, s::memory_order_acquire);
    const bool matched = !changed && expected == low && cell->exchange(high) == low && cell->load() == high;
    cell->~A();
    return matched;
}

asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_character_aliases(void* workspace)
{
    namespace s = asc::std;
    if (!check_atomic_alias<s::atomic_char, char>(workspace))
        return 114;
    if (!check_atomic_alias<s::atomic_char16_t, char16_t>(workspace))
        return 115;
    if (!check_atomic_alias<s::atomic_char32_t, char32_t>(workspace))
        return 116;
#if asc_stl_lib_detail_has_cxx20()
    if (!check_atomic_alias<s::atomic_char8_t, char8_t>(workspace))
        return 117;
#endif
    if (!check_atomic_alias<s::atomic_int16_t, s::int16_t>(workspace))
        return 118;
    if (!check_atomic_alias<s::atomic_int32_t, s::int32_t>(workspace))
        return 119;
    if (!check_atomic_alias<s::atomic_int64_t, s::int64_t>(workspace))
        return 120;
    return 0;
}

asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_signed_aliases(void* workspace)
{
    namespace s = asc::std;
    if (!check_atomic_alias<s::atomic_int8_t, s::int8_t>(workspace))
        return 121;
    if (!check_atomic_alias<s::atomic_int_fast16_t, s::int_fast16_t>(workspace))
        return 122;
    if (!check_atomic_alias<s::atomic_int_fast32_t, s::int_fast32_t>(workspace))
        return 123;
    if (!check_atomic_alias<s::atomic_int_fast64_t, s::int_fast64_t>(workspace))
        return 124;
    if (!check_atomic_alias<s::atomic_int_fast8_t, s::int_fast8_t>(workspace))
        return 125;
    if (!check_atomic_alias<s::atomic_int_least16_t, s::int_least16_t>(workspace))
        return 126;
    if (!check_atomic_alias<s::atomic_int_least32_t, s::int_least32_t>(workspace))
        return 127;
    if (!check_atomic_alias<s::atomic_int_least64_t, s::int_least64_t>(workspace))
        return 128;
    if (!check_atomic_alias<s::atomic_int_least8_t, s::int_least8_t>(workspace))
        return 129;
    if (!check_atomic_alias<s::atomic_intmax_t, s::intmax_t>(workspace))
        return 130;
    if (!check_atomic_alias<s::atomic_intptr_t, s::intptr_t>(workspace))
        return 131;
    if (!check_atomic_alias<s::atomic_llong, long long>(workspace))
        return 132;
    if (!check_atomic_alias<s::atomic_long, long>(workspace))
        return 133;
    if (!check_atomic_alias<s::atomic_ptrdiff_t, s::ptrdiff_t>(workspace))
        return 134;
    return 0;
}

asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_fundamental_aliases(void* workspace)
{
    namespace s = asc::std;
    if (!check_atomic_alias<s::atomic_schar, signed char>(workspace))
        return 135;
    if (!check_atomic_alias<s::atomic_short, short>(workspace))
        return 136;
    if (!check_atomic_alias<s::atomic_signed_lock_free, int>(workspace))
        return 137;
    if (!check_atomic_alias<s::atomic_size_t, s::size_t>(workspace))
        return 138;
    if (!check_atomic_alias<s::atomic_uchar, unsigned char>(workspace))
        return 139;
    return 0;
}

asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_unsigned_width_aliases(void* workspace)
{
    namespace s = asc::std;
    if (!check_atomic_alias<s::atomic_uint, unsigned int>(workspace))
        return 140;
    if (!check_atomic_alias<s::atomic_uint16_t, s::uint16_t>(workspace))
        return 141;
    if (!check_atomic_alias<s::atomic_uint32_t, s::uint32_t>(workspace))
        return 142;
    if (!check_atomic_alias<s::atomic_uint64_t, s::uint64_t>(workspace))
        return 143;
    if (!check_atomic_alias<s::atomic_uint8_t, s::uint8_t>(workspace))
        return 144;
    if (!check_atomic_alias<s::atomic_uint_fast16_t, s::uint_fast16_t>(workspace))
        return 145;
    if (!check_atomic_alias<s::atomic_uint_fast32_t, s::uint_fast32_t>(workspace))
        return 146;
    if (!check_atomic_alias<s::atomic_uint_fast64_t, s::uint_fast64_t>(workspace))
        return 147;
    if (!check_atomic_alias<s::atomic_uint_fast8_t, s::uint_fast8_t>(workspace))
        return 148;
    if (!check_atomic_alias<s::atomic_uint_least16_t, s::uint_least16_t>(workspace))
        return 149;
    if (!check_atomic_alias<s::atomic_uint_least32_t, s::uint_least32_t>(workspace))
        return 150;
    if (!check_atomic_alias<s::atomic_uint_least64_t, s::uint_least64_t>(workspace))
        return 151;
    return 0;
}

asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_unsigned_aliases(void* workspace)
{
    namespace s = asc::std;
    if (!check_atomic_alias<s::atomic_uint_least8_t, s::uint_least8_t>(workspace))
        return 152;
    if (!check_atomic_alias<s::atomic_uintmax_t, s::uintmax_t>(workspace))
        return 153;
    if (!check_atomic_alias<s::atomic_uintptr_t, s::uintptr_t>(workspace))
        return 154;
    if (!check_atomic_alias<s::atomic_ullong, unsigned long long>(workspace))
        return 155;
    if (!check_atomic_alias<s::atomic_ulong, unsigned long>(workspace))
        return 156;
    if (!check_atomic_alias<s::atomic_unsigned_lock_free, unsigned int>(workspace))
        return 157;
    if (!check_atomic_alias<s::atomic_ushort, unsigned short>(workspace))
        return 158;
    if (!check_atomic_alias<s::atomic_wchar_t, wchar_t>(workspace))
        return 159;
    return 0;
}

asc_stl_lib_host_simt_api int check_aliases(void* workspace)
{
    namespace s = asc::std;
    static_assert(asc_stl_lib_atomic_bool_lock_free == 2 && s::atomic<bool>::is_always_lock_free);
    static_assert(asc_stl_lib_atomic_char16_t_lock_free == 2 && s::atomic<char16_t>::is_always_lock_free);
    static_assert(asc_stl_lib_atomic_char32_t_lock_free == 2 && s::atomic<char32_t>::is_always_lock_free);
    static_assert(asc_stl_lib_atomic_char8_t_lock_free == 2);
    static_assert(asc_stl_lib_atomic_char_lock_free == 2 && s::atomic<char>::is_always_lock_free);
    static_assert(asc_stl_lib_atomic_int_lock_free == 2 && s::atomic<int>::is_always_lock_free);
    static_assert(asc_stl_lib_atomic_llong_lock_free == 2 && s::atomic<long long>::is_always_lock_free);
    static_assert(asc_stl_lib_atomic_long_lock_free == 2 && s::atomic<long>::is_always_lock_free);
    static_assert(asc_stl_lib_atomic_pointer_lock_free == 0);
    static_assert(asc_stl_lib_atomic_short_lock_free == 2 && s::atomic<short>::is_always_lock_free);
    static_assert(asc_stl_lib_atomic_wchar_t_lock_free == 2 && s::atomic<wchar_t>::is_always_lock_free);
    static_assert(s::atomic<bool>::is_always_lock_free && s::atomic<s::uint64_t>::is_always_lock_free);
    static_assert(
        sizeof(s::atomic<unsigned char>::storage_type) == 4 && sizeof(s::atomic<s::uint64_t>::storage_type) == 8);
    static_assert(s::is_same_v<s::atomic<signed char>::value_type, signed char> &&
        !s::is_same_v<s::atomic<signed char>::value_type, s::atomic<signed char>::storage_type>);
    if (const int failure = check_character_aliases(workspace))
        return failure;
    if (const int failure = check_signed_aliases(workspace))
        return failure;
    if (const int failure = check_fundamental_aliases(workspace))
        return failure;
    if (const int failure = check_unsigned_width_aliases(workspace))
        return failure;
    if (const int failure = check_unsigned_aliases(workspace))
        return failure;
    static_assert(s::memory_order_relaxed != s::memory_order_seq_cst &&
        s::memory_order_consume != s::memory_order_acquire && s::memory_order_release != s::memory_order_acq_rel);
    return 0;
}

}  // namespace asc_stl_test_atomic

#endif  // asc_stl_lib_guard_test_cases_asc_std_atomic_support_atomic_alias_boundaries_h
