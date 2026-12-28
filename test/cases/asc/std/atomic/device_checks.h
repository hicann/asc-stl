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

#ifndef asc_stl_lib_guard_test_cases_asc_std_atomic_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_atomic_device_checks_h

#include <asc/std/atomic>
#include <asc/std/new>
#include "support/atomic_alias_boundaries.h"

namespace asc_stl_test_atomic {
asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_boolean_atomic(void* workspace)
{
    namespace s = asc::std;
    using flag_type = s::atomic<bool>;
    auto* state = ::new (workspace) flag_type(true);
    if (!state->fetch_add(true) || !state->fetch_and(true) || !state->load() || !state->fetch_sub(true) ||
        state->fetch_sub(true) || !state->load())
        return 17;
    state->~flag_type();
    return 0;
}

asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_compare_exchange(asc::std::atomic<int>* c)
{
    namespace s = asc::std;
    int expected = 4;
    if (s::atomic_compare_exchange_strong(c, &expected, 5) || expected != 0 ||
        !s::atomic_compare_exchange_strong_explicit(c, &expected, 5, s::memory_order_release, s::memory_order_relaxed))
        return 3;
    expected = 3;
    if (s::atomic_compare_exchange_weak(c, &expected, 1) || expected != 5)
        return 4;
    bool changed = false;
    for (int attempt = 0; attempt != 16 && !changed; ++attempt) {
        changed =
            s::atomic_compare_exchange_weak_explicit(c, &expected, 1, s::memory_order_acq_rel, s::memory_order_acquire);
        if (expected != 5)
            return 5;
    }
    if (!changed)
        return 5;
    return 0;
}

asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_integer_updates(asc::std::atomic<int>* c, int seed)
{
    namespace s = asc::std;
    if (s::atomic_fetch_add(c, 3) != 1 || s::atomic_fetch_add_explicit(c, 5, s::memory_order_relaxed) != 4 ||
        s::atomic_fetch_sub(c, 3) != 9 || s::atomic_fetch_sub_explicit(c, 4, s::memory_order_seq_cst) != 6 ||
        s::atomic_fetch_or(c, 12) != 2 || s::atomic_fetch_or_explicit(c, 1, s::memory_order_relaxed) != 14 ||
        s::atomic_fetch_and(c, 7) != 15 || s::atomic_fetch_and_explicit(c, 3, s::memory_order_relaxed) != 7 ||
        s::atomic_fetch_xor(c, 2) != 3 || s::atomic_fetch_xor_explicit(c, 7, s::memory_order_relaxed) != 1 ||
        s::atomic_load(c) != 6)
        return 6;
    if ((*c = seed + 2) != seed + 2 || c->load(s::memory_order_relaxed) != seed + 2)
        return 13;
    c->store(seed - 1, s::memory_order_relaxed);
    if (static_cast<int>(*c) != seed - 1)
        return 14;
    *c = -seed;
    if (static_cast<int>(*c) != -seed || (*c = 0) != 0 || c->load() != 0)
        return 15;
    return 0;
}

asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_atomic_flag(void* workspace)
{
    namespace s = asc::std;
    using flag = s::atomic_flag;
    auto* f = static_cast<flag*>(workspace);
    ::new (static_cast<void*>(f)) flag{};
    s::atomic_flag_clear(f);
    if (s::atomic_flag_test(f) || s::atomic_flag_test_and_set(f) ||
        !s::atomic_flag_test_and_set_explicit(f, s::memory_order_acquire) ||
        !s::atomic_flag_test_explicit(f, s::memory_order_relaxed))
        return 7;
    s::atomic_flag_clear_explicit(f, s::memory_order_release);
    if (s::atomic_flag_test(f))
        return 8;
    f->~flag();
    return 0;
}

asc_stl_lib_host_simt_api asc_stl_lib_detail_force_inline int check_atomic_reference(void* workspace)
{
    namespace s = asc::std;
    using word = unsigned;
    auto* w = static_cast<word*>(workspace);
    ::new (static_cast<void*>(w)) word(7);
    {
        s::atomic_ref<word> ref(*w);
        const s::atomic_ref<word> alias(ref);
        if (!alias.is_lock_free() || alias.load(s::memory_order_consume) != 7 ||
            alias.exchange(3, s::memory_order_acq_rel) != 7 || alias.fetch_and(1) != 3 || alias.fetch_or(6) != 1 ||
            alias.fetch_xor(2) != 7 || alias.fetch_add(1) != 5 || alias.fetch_sub(2) != 6)
            return 9;
        word previous = 11;
        if (alias.compare_exchange_strong(previous, 0, s::memory_order_acq_rel) || previous != 4)
            return 10;
        alias.store(2, s::memory_order_release);
        const word all = ~word{0};
        if ((alias = all) != all || ref.fetch_and(0u) != all || alias.fetch_or(0u) != 0u ||
            alias.fetch_xor(all) != 0u || ref.load() != all)
            return 16;
        if ((alias = 17) != 17 || ref.load() != 17)
            return 11;
    }
    s::atomic_thread_fence(s::memory_order_relaxed);
    s::atomic_thread_fence(s::memory_order_release);
#if !asc_stl_lib_detail_device_compilation()
    s::atomic_thread_fence(s::memory_order_consume);
    s::atomic_thread_fence(s::memory_order_acquire);
    s::atomic_thread_fence(s::memory_order_acq_rel);
    s::atomic_thread_fence(s::memory_order_seq_cst);
#endif
    const bool updated = *w == 17;
    w->~word();
    return updated ? 0 : 12;
}

asc_stl_lib_host_simt_api int check(int seed, void* workspace)
{
    namespace s = asc::std;
    if (const int result = check_aliases(workspace))
        return result;
    if (const int failure = check_boolean_atomic(workspace))
        return failure;
    using cell = s::atomic<int>;
    auto* c = static_cast<cell*>(workspace);
    ::new (static_cast<void*>(c)) cell(seed);
    if (!s::atomic_is_lock_free(c) || s::atomic_load(c) != 7 || s::kill_dependency(seed) != 7)
        return 1;
    s::atomic_init(c, 1);
    s::atomic_store(c, 9);
    s::atomic_store_explicit(c, 11, s::memory_order_release);
    if (s::atomic_load_explicit(c, s::memory_order_acquire) != 11 || s::atomic_exchange(c, 3) != 11 ||
        s::atomic_exchange_explicit(c, 0, s::memory_order_relaxed) != 3)
        return 2;
    if (const int failure = check_compare_exchange(c))
        return failure;
    if (const int failure = check_integer_updates(c, seed))
        return failure;
    c->~cell();
    if (const int failure = check_atomic_flag(workspace))
        return failure;
    return check_atomic_reference(workspace);
}
}  // namespace asc_stl_test_atomic

#endif  // asc_stl_lib_guard_test_cases_asc_std_atomic_device_checks_h
