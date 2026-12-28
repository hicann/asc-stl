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

#ifndef asc_stl_lib_guard_test_cases_asc_std_scoped_allocator_device_checks_h
#define asc_stl_lib_guard_test_cases_asc_std_scoped_allocator_device_checks_h

#include <asc/std/scoped_allocator>
#include <asc/std/type_traits>

namespace asc_stl_test_scoped_allocator {
template <class T>
struct local {
    using value_type = T;
    using pointer = T*;
    using size_type = __SIZE_TYPE__;
    using difference_type = __PTRDIFF_TYPE__;
    template <class U>
    struct rebind {
        using other = local<U>;
    };

    int id = 0;
    pointer buffer = nullptr;
    int* balance = nullptr;
    asc_stl_lib_api pointer allocate(size_type n)
    {
        *balance += static_cast<int>(n);
        return buffer;
    }
    asc_stl_lib_api void deallocate(pointer, size_type n)
    {
        *balance -= static_cast<int>(n);
    }
    asc_stl_lib_api size_type max_size() const
    {
        return buffer ? 1 : 0;
    }
    asc_stl_lib_api bool operator==(const local& other) const
    {
        return id == other.id;
    }
};
struct lifetime {
    int* destroyed;
    int value;
    asc_stl_lib_api lifetime(int* count, int x) : destroyed(count), value(x)
    {}
    asc_stl_lib_api ~lifetime()
    {
        ++*destroyed;
    }
};

template <class InnerType, class SlotType, class BalanceType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_allocator_lifetime(
    InnerType& inner, SlotType& slot, BalanceType& balance, int seed)
{
    int* empty_slot = inner.allocate(0);
    if (empty_slot != slot || balance != 0)
        return 8;
    inner.deallocate(empty_slot, 0);
    if (balance != 0)
        return 9;
    alignas(lifetime) unsigned char storage[sizeof(lifetime)];
    auto* object = reinterpret_cast<lifetime*>(storage);
    int destroyed = 0;
    inner.construct(object, &destroyed, -seed);
    if (object->value != -seed || destroyed != 0)
        return 10;
    inner.destroy(object);
    if (destroyed != 1)
        return 11;
    return 0;
}

template <class OuterType, class InnerType, class SlotType, class BalanceType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_nested_allocation(
    OuterType& outer, InnerType& inner, SlotType& slot, BalanceType& balance, int seed)
{
    int* p = outer.allocate(1);
    outer.construct(p, seed + 4);
    if (p != slot || *p != seed + 4 || balance != 1)
        return 2;
    outer.destroy(p);
    outer.deallocate(p, 1);
    p = inner.allocate(1);
    inner.construct(p, -4);
    if (*p != -4 || balance != 1)
        return 3;
    inner.destroy(p);
    inner.deallocate(p, 1);
    return 0;
}

template <class InnerType, class AType, class BType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_default_allocator(InnerType& inner, AType& a, BType& b)
{
    using alloc = local<int>;
    using nested = asc::std::scoped_allocator_adaptor<alloc, alloc>;
    const nested default_nested{};
    if (default_nested.max_size() != 0 || default_nested.inner_allocator().outer_allocator().buffer != nullptr ||
        inner != nested(a, b) || !(inner != nested(b, b)) || !(inner != nested(a, a)))
        return 7;
    return 0;
}

template <class InnerType, class AType, class BType>
asc_stl_lib_api asc_stl_lib_detail_force_inline int check_allocator_assignment(InnerType& inner, AType& a, BType& b)
{
    using alloc = local<int>;
    using nested = asc::std::scoped_allocator_adaptor<alloc, alloc>;
    nested assigned(b, a);
    assigned = inner;
    if (assigned.outer_allocator().id != 1 || assigned.inner_allocator().outer_allocator().id != 2)
        return 4;
    assigned = nested(b, b);
    if (assigned.outer_allocator().id != 2 || assigned.inner_allocator().outer_allocator().id != 2)
        return 5;
    return 0;
}

asc_stl_lib_api int check(int seed = 7)
{
    using alloc = local<int>;
    using single = asc::std::scoped_allocator_adaptor<alloc>;
    using nested = asc::std::scoped_allocator_adaptor<alloc, alloc>;
    static_assert(asc::std::is_same_v<typename single::difference_type, __PTRDIFF_TYPE__>);
    static_assert(asc::std::is_same_v<typename single::inner_allocator_type, single> &&
        asc::std::is_same_v<typename nested::inner_allocator_type, single>);
    static_assert(asc::std::is_same_v<typename nested::outer_allocator_type, alloc>);
    static_assert(asc::std::is_same_v<typename single::pointer, int*>);
    static_assert(asc::std::is_same_v<typename nested::template rebind<short>::other,
        asc::std::scoped_allocator_adaptor<local<short>, alloc>>);
    alignas(int) unsigned char raw[sizeof(int)];
    auto* slot = reinterpret_cast<int*>(raw);
    int balance = 0;
    const alloc a{1, slot, &balance};
    const alloc b{2, slot, &balance};
    single outer(a);
    const single& c = outer;
    single from_temporary(alloc{1, slot, &balance});
    nested inner(a, b);
    const nested& ci = inner;
    if (c.max_size() != 1 || ci.max_size() != 1 || outer != from_temporary || !(inner == nested(a, b)) ||
        inner == nested(a, a) || c.outer_allocator().id != 1 || &outer.inner_allocator() != &outer ||
        &c.inner_allocator() != &outer || ci.outer_allocator().id != 1 ||
        ci.inner_allocator().outer_allocator().id != 2 || inner.inner_allocator().outer_allocator().id != 2)
        return 1;
    if (const int failure = check_default_allocator(inner, a, b))
        return failure;
    if (const int failure = check_allocator_lifetime(inner, slot, balance, seed))
        return failure;
    if (const int failure = check_nested_allocation(outer, inner, slot, balance, seed))
        return failure;
    if (const int failure = check_allocator_assignment(inner, a, b))
        return failure;
    return balance == 0 ? 0 : 6;
}
}  // namespace asc_stl_test_scoped_allocator

#endif  // asc_stl_lib_guard_test_cases_asc_std_scoped_allocator_device_checks_h
