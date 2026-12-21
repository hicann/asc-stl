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

#include <asc/std/atomic>
#include <cstdlib>
#include <cstring>

namespace s = asc::std;

template <class Atomic>
bool valid_orders(Atomic& value)
{
    value.store(7, s::memory_order_release);
    if (value.load(s::memory_order_acquire) != 7)
        return false;

    // A single release or acq_rel order supplies a valid read order on failure.
    int expected = 0;
    if (value.compare_exchange_strong(expected, 9, s::memory_order_release) || expected != 7)
        return false;
    expected = 0;
    if (value.compare_exchange_weak(expected, 9, s::memory_order_acq_rel) || expected != 7)
        return false;

    // C++17 allows a failure order stronger than the success order.
    expected = 0;
    if (value.compare_exchange_weak(expected, 9, s::memory_order_release, s::memory_order_seq_cst) || expected != 7)
        return false;
    return value.compare_exchange_strong(expected, 9, s::memory_order_relaxed, s::memory_order_acquire) &&
        value.load() == 9;
}

int main(int argc, char** argv)
{
    s::atomic<int> object(0);
    int target = 0;
    s::atomic_ref<int> ref(target);
    s::atomic_flag flag{};
    if (argc == 1) {
        flag.test_and_set(s::memory_order_acq_rel);
        if (!flag.test(s::memory_order_consume))
            return 1;
        flag.clear(s::memory_order_release);
        return valid_orders(object) && valid_orders(ref) && !flag.test() ? 0 : 2;
    }
    if (argc != 3)
        return 3;

    const auto order = static_cast<s::memory_order>(std::atoi(argv[2]));
    const auto success = s::memory_order_seq_cst;
    int expected = 0;
    s::atomic<short> narrow(0);
    short small = 0;
    const auto matches = [&](const char* name) { return std::strcmp(argv[1], name) == 0; };
    if (matches("load"))
        (void)object.load(order);
    else if (matches("store"))
        object.store(1, order);
    else if (matches("ref-load"))
        (void)ref.load(order);
    else if (matches("ref-store"))
        ref.store(1, order);
    else if (matches("flag-test"))
        (void)flag.test(order);
    else if (matches("flag-clear"))
        flag.clear(order);
    else if (matches("free-load"))
        (void)s::atomic_load_explicit(&object, order);
    else if (matches("free-store"))
        s::atomic_store_explicit(&object, 1, order);
    else if (matches("free-flag-test"))
        (void)s::atomic_flag_test_explicit(&flag, order);
    else if (matches("free-flag-clear"))
        s::atomic_flag_clear_explicit(&flag, order);
    else if (matches("strong"))
        (void)object.compare_exchange_strong(expected, 1, success, order);
    else if (matches("weak"))
        (void)object.compare_exchange_weak(expected, 1, success, order);
    else if (matches("narrow"))
        (void)narrow.compare_exchange_strong(small, 1, success, order);
    else if (matches("ref-strong"))
        (void)ref.compare_exchange_strong(expected, 1, success, order);
    else if (matches("ref-weak"))
        (void)ref.compare_exchange_weak(expected, 1, success, order);
    else if (matches("free-strong"))
        (void)s::atomic_compare_exchange_strong_explicit(&object, &expected, 1, success, order);
    else if (matches("free-weak"))
        (void)s::atomic_compare_exchange_weak_explicit(&object, &expected, 1, success, order);
    else
        return 4;
    return 0;
}
