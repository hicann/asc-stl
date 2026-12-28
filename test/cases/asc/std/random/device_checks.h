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

#ifndef asc_stl_lib_guard_test_cases_asc_std_random_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_random_device_checks_h

#include <asc/std/random>
#include <asc/std/new>

namespace asc_stl_test_random {
struct fixed_draw {
    using result_type = unsigned;
    unsigned next;
    unsigned calls = 0;
    asc_stl_lib_api static constexpr unsigned min()
    {
        return 0;
    }
    asc_stl_lib_api static constexpr unsigned max()
    {
        return 0xffffffffu;
    }
    asc_stl_lib_api unsigned operator()()
    {
        ++calls;
        return next;
    }
};

struct reject_then_accept : fixed_draw {
    asc_stl_lib_api unsigned operator()()
    {
        return ++calls == 1 ? 3u : 2u;
    }
};

template <class Engine>
struct engine_fixture {
    Engine stream{0}, jump, stepped;
};

union engine_workspace {
    engine_fixture<::asc::std::philox4x32> words32;
    engine_fixture<::asc::std::philox4x64> words64;
};

inline constexpr unsigned last_offset = 9;

template <class Engine>
asc_stl_lib_api asc_stl_lib_detail_force_inline bool check_philox_counters(
    Engine& stepped, Engine& jump, Engine& stream)
{
    stepped.seed(0);
    stepped.set_counter({0, 0, 0, 1});
    if (!(stepped == stream) || stepped() != stream())
        return false;
    jump.seed();
    stepped.seed(Engine::default_seed);
    if (jump != stepped)
        return false;
    stepped.seed(Engine::max());
    if (jump == stepped)
        return false;
    jump.seed(0);
    stepped.seed(0);
    jump.set_counter({0, 0, Engine::max(), Engine::max()});
    jump.discard(Engine::word_count);
    stepped.set_counter({0, 1, 0, 0});
    return jump == stepped && jump() == stepped();
}

template <class Engine>
asc_stl_lib_api bool philox_words(void* workspace, unsigned first_offset, unsigned stride)
{
    auto* states = ::new (workspace) engine_fixture<Engine>{};
    Engine& stream = states->stream;
    Engine& jump = states->jump;
    Engine& stepped = states->stepped;
    if (first_offset == 0) {
        // Published Philox4x32-10 / Philox4x64-10 zero-key, zero-counter vectors.
        if constexpr (Engine::word_size == 32) {
            if (stream() != 0x6627e8d5u || stream() != 0xe169c58du || stream() != 0xbc57ac4cu ||
                stream() != 0x9b00dbd8u)
                return false;
        } else {
            if (stream() != 0x16554d9eca36314cULL || stream() != 0xdb20fe9d672d0fdcULL ||
                stream() != 0xd7e772cee186176bULL || stream() != 0x7e68b68aec7ba23bULL)
                return false;
        }
    }
    for (unsigned offset = first_offset; offset <= last_offset; offset += stride) {
        jump.seed(0);
        jump.discard(offset);
        stepped.seed(0);
        for (unsigned i = 0; i < offset; ++i)
            stepped();
        if (jump != stepped || jump() != stepped())
            return false;
    }
    if (first_offset != 0)
        return true;
    return check_philox_counters(stepped, jump, stream);
}

asc_stl_lib_api bool philox_engines(void* workspace, unsigned first_offset, unsigned stride)
{
    namespace s = ::asc::std;
    auto* slot = static_cast<unsigned char*>(workspace) + first_offset * sizeof(engine_workspace);
    return philox_words<s::philox4x32>(slot, first_offset, stride) &&
        philox_words<s::philox4x64>(slot, first_offset, stride);
}

asc_stl_lib_api int check_lcg_sequence(int input)
{
    namespace s = ::asc::std;
    using lcg = s::linear_congruential_engine<unsigned, 5, 3, 17>;
    fixed_draw seed{static_cast<unsigned>(input + 27)};
    lcg first(seed), other(0);
    if (seed.calls != 1 || first != other || lcg::min() != 0 || lcg::max() != 16 || lcg::multiplier != 5 ||
        lcg::increment != 3 || lcg::modulus != 17 || lcg::default_seed != 1)
        return 1;
    lcg defaulted, explicit_default(lcg::default_seed);
    defaulted.discard(0);
    if (defaulted != explicit_default || defaulted() != 8)
        return 17;
    first.discard(8);
    unsigned state = 0;
    for (int i = 0; i < 9; ++i)
        state = (5 * state + 3) % 17;
    if (first() != state)
        return 2;
    first.seed(seed);
    other.seed(17);
    if (!(first == other) || seed.calls != 2)
        return 3;
    return 0;
}

asc_stl_lib_api int check_philox_parameters()
{
    namespace s = ::asc::std;
    static_assert(s::is_same_v<s::philox4x32::result_type, s::uint_fast32_t> &&
        s::is_same_v<s::philox4x64::result_type, s::uint_fast64_t>);
    static_assert(s::philox4x32::multipliers[1] == 0xd2511f53u && s::philox4x32::round_consts[1] == 0xbb67ae85u);
    static_assert(s::philox4x64::word_size == 64 && s::philox4x64::word_count == 4 && s::philox4x64::round_count == 10);
    static_assert(s::philox4x64::min() == 0 && s::philox4x64::max() == 0xffffffffffffffffULL);
    static_assert(s::philox4x64::multipliers[0] == 0xca5a826395121157ULL &&
        s::philox4x64::multipliers[1] == 0xd2e7470ee14c6c93ULL);
    static_assert(s::philox4x64::round_consts[0] == 0x9e3779b97f4a7c15ULL &&
        s::philox4x64::round_consts[1] == 0xbb67ae8584caa73bULL);
    if (s::philox4x32::word_size != 32 || s::philox4x32::word_count != 4 || s::philox4x32::round_count != 10 ||
        s::philox4x32::multipliers[0] != 0xcd9e8d57U || s::philox4x32::round_consts[0] != 0x9e3779b9U ||
        s::philox4x32::min() != 0 || s::philox4x32::max() != 0xffffffffu)
        return 6;
    return 0;
}

template <class DiType, class EngineType, class FixedType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_integer_parameters(
    DiType& di, EngineType& engine, FixedType& fixed)
{
    namespace s = ::asc::std;
    using integer = s::uniform_int_distribution<int>;
    integer alternate(di.param());
    if (!(di == alternate) || alternate.min() != -2 || alternate.max() != 2 || fixed.a() != 13 || fixed.b() != 13)
        return 7;
    alternate.param(fixed);
    alternate.reset();
    if (alternate == di || !(alternate != di) || di.param() == fixed || !(di.param() != fixed) ||
        !(alternate.param() == fixed) || di.a() != -2 || di.b() != 2 || alternate(engine) != 13 ||
        di(engine, fixed) != 13)
        return 8;
    return 0;
}

template <class DiType, class FixedType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_integer_limits(DiType& di, FixedType& fixed)
{
    namespace s = ::asc::std;
    using integer = s::uniform_int_distribution<int>;
    reject_then_accept rejected{};
    if (di(rejected, integer::param_type(-1, 1)) != 1 || rejected.calls != 2 || di.a() != -2 || di.b() != 2)
        return 18;
    fixed_draw single{42};
    if (di(single, fixed) != 13 || single.calls != 0)
        return 19;
    using unsigned_dist = s::uniform_int_distribution<unsigned>;
    unsigned_dist all_bits;
    fixed_draw full{0};
    if (all_bits(full) != 0)
        return 20;
    full.next = 0xffffffffu;
    if (all_bits(full) != 0xffffffffu)
        return 21;
    return 0;
}

template <class BitsType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_canonical_bits(BitsType& bits)
{
    namespace s = ::asc::std;
    if (s::generate_canonical<float, 0>(bits) != 0 || bits.calls != 1)
        return 11;
    bits.next = 0xffffffffu;
    if (s::generate_canonical<float, 24>(bits) != 0x1.fffffep-1F)
        return 12;
    return 0;
}

template <class UType, class VType, class PType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_real_parameters(UType& u, VType& v, PType& p)
{
    namespace s = ::asc::std;
    using real = s::uniform_real_distribution<float>;
    const real::param_type positive_zero(0.0F, 1.0F), negative_zero(-0.0F, 1.0F);
    const real::param_type next_upper(0.0F, 0x1.000002p0F);
    if (positive_zero != negative_zero || !(positive_zero != next_upper) ||
        real(positive_zero) != real(negative_zero) || !(real(positive_zero) != real(next_upper)))
        return 29;
    if (u == v || !(u != v) || p.a() != -3.0F || p.b() != 1.0F || u.min() != 0.0F || u.max() != 1.0F)
        return 13;
    u.param(p);
    v.reset();
    if (!(u.param() == p) || u.param() != p || !(u == v) || u.a() != -3.0F || u.b() != 1.0F)
        return 14;
    return 0;
}

template <class UType, class VType, class PType, class BitsType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_real_samples(UType& u, VType& v, PType& p, BitsType& bits)
{
    namespace s = ::asc::std;
    using real = s::uniform_real_distribution<float>;
    bits.next = 0x80000000u;
    if (u(bits) != -1.0F || real(2.0F, 6.0F)(bits) != 4.0F || u(bits, real::param_type()) != 0.5F)
        return 15;
    bits.next = 0;
    if (u(bits) != -3.0F)
        return 22;
    bits.next = 0xffffffffu;
    const real::param_type adjacent(1.0F, 0x1.000002p0F);
    if (u(bits, adjacent) != 1.0F || !(u.param() == p) || adjacent == p)
        return 23;
    v.reset();
    if (v(bits) != u(bits) || !(v.param() == p))
        return 24;
    return 0;
}

asc_stl_lib_api int check_partition(int input, void* workspace, unsigned first_offset, unsigned stride)
{
    if (first_offset > last_offset)
        return 0;
    if (first_offset != 0)
        return philox_engines(workspace, first_offset, stride) ? 0 : 5;
    namespace s = ::asc::std;
    if (const int failure = check_lcg_sequence(input))
        return failure;
    s::minstd_rand engine(0);
    s::minstd_rand0 rand0(0);
    if (engine() != 48271 || rand0() != 16807)
        return 4;
    if (!philox_engines(workspace, first_offset, stride))
        return 5;
    if (const int failure = check_philox_parameters())
        return failure;

    using integer = s::uniform_int_distribution<int>;
    integer di(-2, 2);
    const integer defaults;
    if (defaults.a() != 0 || defaults.b() != s::numeric_limits<int>::max())
        return 16;
    const integer::param_type fixed(13, 13);
    if (const int failure = check_integer_parameters(di, engine, fixed))
        return failure;
    unsigned mask = 0;
    for (int i = 0; i < 128; ++i) {
        const int value = di(engine);
        if (value < -2 || value > 2)
            return 9;
        mask |= 1u << (value + 2);
    }
    if (mask != 31)
        return 10;

    if (const int failure = check_integer_limits(di, fixed))
        return failure;
    fixed_draw bits{0};
    if (const int failure = check_canonical_bits(bits))
        return failure;
    using real = s::uniform_real_distribution<float>;
    const real::param_type p(-3.0F, 1.0F);
    real u;
    real v(p);
    if (const int failure = check_real_parameters(u, v, p))
        return failure;
    return check_real_samples(u, v, p, bits);
}

asc_stl_lib_api int check(int input, void* workspace)
{
    return check_partition(input, workspace, 0, 1);
}
}  // namespace asc_stl_test_random

#endif  // asc_stl_lib_guard_test_cases_asc_std_random_device_checks_h
