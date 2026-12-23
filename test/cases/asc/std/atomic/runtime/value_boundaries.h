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

#ifndef asc_stl_lib_guard_test_cases_asc_std_atomic_runtime_value_boundaries_h
#define asc_stl_lib_guard_test_cases_asc_std_atomic_runtime_value_boundaries_h

#include <asc/std/atomic>
#include <asc/std/new>

namespace asc_stl_test_atomic::value_boundaries {
namespace s = ::asc::std;

#if !CANN_ASC_STL_DETAIL_DEVICE_COMPILATION() || CANN_ASC_STL_DETAIL_SIMT_COMPILATION()
CANN_ASC_STL_HOST_SIMT_API int initial_states(void* slot, int seed)
{
    using number = s::atomic_int;
    using boolean = s::atomic_bool;
    using flag = s::atomic_flag;
    auto* value = ::new (slot) number asc_stl_lib_atomic_var_init(-seed);
    int failures = !value->is_lock_free() || value->load() != -seed || s::kill_dependency(-seed) != -seed;
    s::atomic_init(value, 0);
    failures += s::atomic_load(value) != 0;
    s::atomic_store(value, -seed);
    failures += s::atomic_load(value) != -seed;
    s::atomic_store_explicit(value, 0, s::memory_order_release);
    failures += s::atomic_load_explicit(value, s::memory_order_acquire) != 0;
    failures += s::atomic_exchange(value, 0) != 0;
    failures += s::atomic_exchange_explicit(value, 0, s::memory_order_seq_cst) != 0;
    value->~number();

    auto* bit = ::new (slot) boolean{false};
    failures += bit->load() || bit->exchange(true) || !bit->exchange(true) || !bit->load();
    bit->store(false, s::memory_order_release);
    failures += bit->load(s::memory_order_acquire);
    bit->~boolean();

    auto* f = ::new (slot) flag asc_stl_lib_atomic_flag_init;
    failures += f->test() || f->test_and_set() || !f->test_and_set(s::memory_order_acq_rel);
    f->clear();
    f->clear(s::memory_order_release);
    failures += f->test(s::memory_order_acquire);
    s::atomic_flag_clear(f);
    failures += s::atomic_flag_test(f) || s::atomic_flag_test_and_set(f);
    failures += !s::atomic_flag_test_and_set_explicit(f, s::memory_order_relaxed);
    s::atomic_flag_clear_explicit(f, s::memory_order_release);
    failures += s::atomic_flag_test_explicit(f, s::memory_order_acquire);
    f->~flag();
    return failures;
}

CANN_ASC_STL_HOST_SIMT_API int free_rmw(void* slot)
{
    using cell = s::atomic<unsigned>;
    constexpr unsigned all_bits = ~0U;
    constexpr unsigned high_bit = all_bits ^ (all_bits >> 1);
    auto* a = ::new (slot) cell(all_bits);
    int failures = s::atomic_fetch_add(a, 1U) != all_bits || a->load() != 0U;
    failures += s::atomic_fetch_sub(a, 1U) != 0U || a->load() != all_bits;
    failures += s::atomic_fetch_add_explicit(a, 1U, s::memory_order_relaxed) != all_bits || a->load() != 0U;
    failures += s::atomic_fetch_sub_explicit(a, 1U, s::memory_order_acq_rel) != 0U || a->load() != all_bits;
    failures += s::atomic_fetch_and(a, 0U) != all_bits || a->load() != 0U;
    failures += s::atomic_fetch_or(a, high_bit) != 0U || a->load() != high_bit;
    failures += s::atomic_fetch_xor(a, high_bit) != high_bit || a->load() != 0U;
    a->store(high_bit);
    failures += s::atomic_fetch_and_explicit(a, all_bits, s::memory_order_relaxed) != high_bit;
    failures += s::atomic_fetch_or_explicit(a, 0U, s::memory_order_release) != high_bit;
    failures += s::atomic_fetch_xor_explicit(a, 0U, s::memory_order_seq_cst) != high_bit || a->load() != high_bit;
    a->~cell();
    return failures;
}

CANN_ASC_STL_HOST_SIMT_API int compare_exchange(void* slot, int seed)
{
    using cell = s::atomic<int>;
    auto* a = ::new (slot) cell(-seed);
    int expected = -seed;
    int failures = !s::atomic_compare_exchange_strong(a, &expected, -seed) || expected != -seed;
    expected = seed;
    failures +=
        s::atomic_compare_exchange_strong_explicit(a, &expected, 0, s::memory_order_release, s::memory_order_relaxed) ||
        expected != -seed || a->load() != -seed;
    expected = -seed;
    bool changed = false;
    for (int attempt = 0; attempt != 16 && !changed; ++attempt) {
        changed = s::atomic_compare_exchange_weak(a, &expected, 0);
    }
    failures += !changed || expected != -seed || a->load() != 0;
    expected = seed;
    failures += s::atomic_compare_exchange_weak_explicit(
                    a, &expected, -seed, s::memory_order_acq_rel, s::memory_order_acquire) ||
        expected != 0 || a->load() != 0;
    a->~cell();
    return failures;
}

// Slot 4 is assigned to single-thread atomic checks before the two-block visibility test.
CANN_ASC_STL_HOST_SIMT_API int check(void* slot, int seed)
{
    int failures = initial_states(slot, seed);
    failures += free_rmw(slot);
    failures += compare_exchange(slot, seed);
    return failures;
}
#endif
}  // namespace asc_stl_test_atomic::value_boundaries

#endif  // asc_stl_lib_guard_test_cases_asc_std_atomic_runtime_value_boundaries_h
