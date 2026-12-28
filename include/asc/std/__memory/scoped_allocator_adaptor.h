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

#ifndef asc_stl_lib_guard_std_detail_memory_scoped_allocator_adaptor_h
#define asc_stl_lib_guard_std_detail_memory_scoped_allocator_adaptor_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/std/__new/nonallocating_new.h>

asc_stl_lib_begin_namespace

template <class OuterAllocator, class... InnerAllocators>
class scoped_allocator_adaptor;

namespace detail {

template <class Allocator, class T, class... Args>
asc_stl_lib_api void scoped_construct(Allocator&, T* address, Args&&... args)
{
    ::new (static_cast<void*>(address)) T(static_cast<Args&&>(args)...);
}

}  // namespace detail

template <class OuterAllocator>
class scoped_allocator_adaptor<OuterAllocator> : public OuterAllocator {
public:
    using outer_allocator_type = OuterAllocator;
    using inner_allocator_type = scoped_allocator_adaptor;
    using value_type = typename OuterAllocator::value_type;
    using pointer = typename OuterAllocator::pointer;
    using size_type = typename OuterAllocator::size_type;
    using difference_type = typename OuterAllocator::difference_type;
    template <class T>
    struct rebind {
        using other = scoped_allocator_adaptor<typename OuterAllocator::template rebind<T>::other>;
    };

    asc_stl_lib_api constexpr scoped_allocator_adaptor() = default;
    asc_stl_lib_api constexpr explicit scoped_allocator_adaptor(const OuterAllocator& outer) noexcept
        : OuterAllocator(outer)
    {}
    asc_stl_lib_api constexpr explicit scoped_allocator_adaptor(OuterAllocator&& outer) noexcept
        : OuterAllocator(static_cast<OuterAllocator&&>(outer))
    {}
    asc_stl_lib_api outer_allocator_type& outer_allocator() noexcept
    {
        return *this;
    }
    asc_stl_lib_api const outer_allocator_type& outer_allocator() const noexcept
    {
        return *this;
    }
    asc_stl_lib_api inner_allocator_type& inner_allocator() noexcept
    {
        return *this;
    }
    asc_stl_lib_api const inner_allocator_type& inner_allocator() const noexcept
    {
        return *this;
    }
    asc_stl_lib_api pointer allocate(size_type count)
    {
        return outer_allocator().allocate(count);
    }
    asc_stl_lib_api void deallocate(pointer address, size_type count)
    {
        outer_allocator().deallocate(address, count);
    }
    asc_stl_lib_api size_type max_size() const noexcept
    {
        return outer_allocator().max_size();
    }
    template <class T, class... Args>
    asc_stl_lib_api void construct(T* address, Args&&... args)
    {
        detail::scoped_construct(inner_allocator(), address, static_cast<Args&&>(args)...);
    }
    template <class T>
    asc_stl_lib_api void destroy(T* address)
    {
        address->~T();
    }
};

template <class OuterAllocator, class FirstInner, class... RestInner>
class scoped_allocator_adaptor<OuterAllocator, FirstInner, RestInner...> : public OuterAllocator {
public:
    using outer_allocator_type = OuterAllocator;
    using inner_allocator_type = scoped_allocator_adaptor<FirstInner, RestInner...>;
    using value_type = typename OuterAllocator::value_type;
    using pointer = typename OuterAllocator::pointer;
    using size_type = typename OuterAllocator::size_type;
    using difference_type = typename OuterAllocator::difference_type;
    template <class T>
    struct rebind {
        using other =
            scoped_allocator_adaptor<typename OuterAllocator::template rebind<T>::other, FirstInner, RestInner...>;
    };

    asc_stl_lib_api constexpr scoped_allocator_adaptor() = default;
    asc_stl_lib_api constexpr scoped_allocator_adaptor(
        const OuterAllocator& outer, const FirstInner& first, const RestInner&... rest) noexcept
        : OuterAllocator(outer), inner_(first, rest...)
    {}
    asc_stl_lib_api outer_allocator_type& outer_allocator() noexcept
    {
        return *this;
    }
    asc_stl_lib_api const outer_allocator_type& outer_allocator() const noexcept
    {
        return *this;
    }
    asc_stl_lib_api inner_allocator_type& inner_allocator() noexcept
    {
        return inner_;
    }
    asc_stl_lib_api const inner_allocator_type& inner_allocator() const noexcept
    {
        return inner_;
    }
    asc_stl_lib_api pointer allocate(size_type count)
    {
        return outer_allocator().allocate(count);
    }
    asc_stl_lib_api void deallocate(pointer address, size_type count)
    {
        outer_allocator().deallocate(address, count);
    }
    asc_stl_lib_api size_type max_size() const noexcept
    {
        return outer_allocator().max_size();
    }
    template <class T, class... Args>
    asc_stl_lib_api void construct(T* address, Args&&... args)
    {
        detail::scoped_construct(inner_, address, static_cast<Args&&>(args)...);
    }
    template <class T>
    asc_stl_lib_api void destroy(T* address)
    {
        address->~T();
    }

private:
    inner_allocator_type inner_{};
};

template <class LeftOuter, class RightOuter, class... Inner>
asc_stl_lib_api constexpr bool operator==(const scoped_allocator_adaptor<LeftOuter, Inner...>& left,
    const scoped_allocator_adaptor<RightOuter, Inner...>& right) noexcept
{
    if constexpr (sizeof...(Inner) == 0) {
        return left.outer_allocator() == right.outer_allocator();
    } else {
        return left.outer_allocator() == right.outer_allocator() && left.inner_allocator() == right.inner_allocator();
    }
}

template <class LeftOuter, class RightOuter, class... Inner>
asc_stl_lib_api constexpr bool operator!=(const scoped_allocator_adaptor<LeftOuter, Inner...>& left,
    const scoped_allocator_adaptor<RightOuter, Inner...>& right) noexcept
{
    return !(left == right);
}

asc_stl_lib_end_namespace

#endif  // asc_stl_lib_guard_std_detail_memory_scoped_allocator_adaptor_h
