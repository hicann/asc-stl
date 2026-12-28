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

#ifndef asc_stl_lib_guard_test_cases_asc_std_bitset_support_bitmap_mask_semantics_h
#define asc_stl_lib_guard_test_cases_asc_std_bitset_support_bitmap_mask_semantics_h

#include <asc/std/bit>
#include <asc/std/bitset>
#include <asc/std/climits>

namespace asc_stl_bitmap_mask_test {
asc_stl_lib_api constexpr int conversions(unsigned long long packed)
{
    using asc::std::bitset;
    const bitset<1> narrowed(packed);
    if (narrowed.to_ullong() != (packed & 1ULL))
        return 6;
    const bitset<65> extended(packed);
    if (extended[64] || extended[63] != static_cast<bool>(packed >> 63))
        return 7;

    constexpr unsigned long top_long = 1UL << (sizeof(unsigned long) * CHAR_BIT - 1);
    constexpr unsigned long long top_long_long = 1ULL << (sizeof(unsigned long long) * CHAR_BIT - 1);
    const bitset<sizeof(unsigned long) * CHAR_BIT> fit_long(top_long | 1UL);
    const bitset<sizeof(unsigned long long) * CHAR_BIT> fit_long_long(top_long_long | 1ULL);
    if (fit_long.to_ulong() != (top_long | 1UL) || fit_long_long.to_ullong() != (top_long_long | 1ULL))
        return 8;
    return 0;
}

template <class BitsType>
asc_stl_lib_api asc_stl_lib_detail_force_inline constexpr int check_proxy_updates(BitsType& bits)
{
    auto left = bits[63];
    auto right = bits[64];
    left = true;
    right = left;
    if (!left || !right)
        return 12;
    left.flip();
    if (left || !~left || !right || !bits[64])
        return 12;
    right = left;
    if (bits.any() || !~right)
        return 13;
    return 0;
}

template <class BitsType>
asc_stl_lib_api asc_stl_lib_detail_force_inline constexpr int check_mask_shift(BitsType& bits, unsigned low_position)
{
    using bits_type = asc::std::bitset<65>;
    const bits_type first(1);
    bits = first;
    if (&(bits <<= 64) != &bits || bits == first || !bits[64] || bits.count() != 1)
        return 14;
    auto equivalent = first << 64;
    bits[low_position] = true;
    equivalent[low_position] = true;
    const asc::std::hash<bits_type> hash{};
    if (bits != equivalent || hash(bits) != hash(equivalent))
        return 15;
    if (&(bits >>= 64) != &bits || bits != first || hash(bits) != hash(first))
        return 16;
    return 0;
}

asc_stl_lib_api constexpr int compound_masks(unsigned long long packed)
{
    using bits_type = asc::std::bitset<65>;
    bits_type mask;
    mask[63] = true;
    mask[64] = true;
    const unsigned low_position = static_cast<unsigned>(packed & 7ULL);
    bits_type bits(1ULL << low_position);
    if (&(bits |= mask) != &bits || bits.count() != 3 || !bits[low_position] || !bits[63] || !bits[64])
        return 9;
    if (&(bits &= mask) != &bits || bits != mask || bits[low_position])
        return 10;
    if (&(bits ^= bits) != &bits || bits.any())
        return 11;

    if (const int failure = check_proxy_updates(bits))
        return failure;
    if (const int failure = check_mask_shift(bits, low_position))
        return failure;
    const asc::std::bitset<0> zero, discarded(~0ULL);
    const asc::std::hash<asc::std::bitset<0>> hash_zero{};
    if (zero.any() || zero.size() != 0 || hash_zero(zero) != hash_zero(discarded))
        return 17;
    return 0;
}

asc_stl_lib_api constexpr int check_empty_bitset(unsigned long long packed)
{
    asc::std::bitset<0> empty(packed);
    if (empty.to_ullong() != 0 || empty.to_ulong() != 0 || empty.count() != 0 || !empty.none() || !empty.all()) {
        return 1;
    }
    empty.set().flip().reset();
    empty <<= static_cast<asc::std::size_t>(-1);
    empty >>= 0;
    if (empty.to_ullong() != 0 || (~empty).to_ullong() != 0 || (empty | empty).to_ulong() != 0) {
        return 2;
    }
    return 0;
}

asc_stl_lib_api constexpr int check_high_bits()
{
    asc::std::bitset<65> peaks;
    peaks[0] = true;
    peaks[63] = true;
    peaks[64] = true;
    const auto neighbors = (peaks << 1) | (peaks >> 1);
    if (neighbors.count() != 4 || !neighbors[1] || !neighbors[62] || !neighbors[63] || !neighbors[64]) {
        return 3;
    }
    auto mask = peaks;
    mask.set();
    if (mask.count() != 65 || !mask.all() || mask.flip().any() || (peaks << 65).any() || (peaks >> 66).any()) {
        return 4;
    }
    return 0;
}

asc_stl_lib_api constexpr int evaluate(unsigned long long packed = ~0ULL)
{
    if (const int failure = check_empty_bitset(packed))
        return failure;
    if (const int failure = check_high_bits())
        return failure;
    const asc::std::bitset<33> tail(~0ULL);
    const auto word = tail.to_ullong();
    if (word != (1ULL << 33) - 1 || asc::std::popcount(word) != 33 || asc::std::countl_zero(word) != 31 ||
        asc::std::countr_zero(word) != 0 || asc::std::countr_zero(0ULL) != 64) {
        return 5;
    }
    if (const int failure = conversions(packed))
        return failure;
    return compound_masks(packed);
}
}  // namespace asc_stl_bitmap_mask_test

#endif  // asc_stl_lib_guard_test_cases_asc_std_bitset_support_bitmap_mask_semantics_h
