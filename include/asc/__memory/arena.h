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

#ifndef asc_stl_lib_guard_detail_memory_arena_h
#define asc_stl_lib_guard_detail_memory_arena_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__memory/buffers.h>

namespace asc {

class monotonic_arena {
public:
    CANN_ASC_STL_API constexpr monotonic_arena() noexcept = default;
    CANN_ASC_STL_API constexpr monotonic_arena(void* storage, __SIZE_TYPE__ size) noexcept
        : storage_(static_cast<unsigned char*>(storage)), size_(size)
    {}

    // Fail-closed bump allocation. Zero-byte requests are rejected (return
    // nullptr) so two zero-size allocations can never alias one address, and
    // the request is checked against the remaining bytes before any offset
    // arithmetic, which makes the offset+size addition below non-wrapping.
    CANN_ASC_STL_API constexpr void* allocate(__SIZE_TYPE__ size, __SIZE_TYPE__ alignment) noexcept
    {
        if (storage_ == nullptr || size == 0 || size > remaining()) {
            return nullptr;
        }
        if (alignment == 0 || (alignment & (alignment - 1U)) != 0) {
            return nullptr;
        }
        const auto base = reinterpret_cast<__UINTPTR_TYPE__>(storage_ + used_);
        const auto aligned = (base + alignment - 1U) & ~(alignment - 1U);
        const auto next = static_cast<__SIZE_TYPE__>(aligned - reinterpret_cast<__UINTPTR_TYPE__>(storage_)) + size;
        if (next > size_) {
            // The alignment padding pushed the offset past the end; `next`
            // cannot have wrapped here because both the offset and the size
            // are individually bounded by size_.
            return nullptr;
        }
        used_ = next;
        return reinterpret_cast<void*>(aligned);
    }
    CANN_ASC_STL_API constexpr void reset() noexcept
    {
        used_ = 0;
    }
    CANN_ASC_STL_API constexpr __SIZE_TYPE__ capacity() const noexcept
    {
        return size_;
    }
    CANN_ASC_STL_API constexpr __SIZE_TYPE__ used() const noexcept
    {
        return used_;
    }
    CANN_ASC_STL_API constexpr __SIZE_TYPE__ remaining() const noexcept
    {
        return size_ - used_;
    }

private:
    unsigned char* storage_{};
    __SIZE_TYPE__ size_{};
    __SIZE_TYPE__ used_{};
};

// Non-standard allocator over a monotonic_arena. Contract (deliberate
// deviation from the C++ named allocator requirements): it exists for
// non-standard containers and hand-written allocation paths, never for
// std-compatible containers; a count whose byte size overflows, a zero
// count, and arena exhaustion all return nullptr instead of raising, so
// callers must null-check the result.
template <class T>
class arena_allocator {
public:
    using value_type = T;
    template <class U>
    struct rebind {
        using other = arena_allocator<U>;
    };

    arena_allocator() = delete;
    CANN_ASC_STL_API explicit constexpr arena_allocator(monotonic_arena& arena) noexcept : arena_(&arena)
    {}
    template <class U>
    CANN_ASC_STL_API constexpr arena_allocator(const arena_allocator<U>& other) noexcept : arena_(other.arena())
    {}

    CANN_ASC_STL_API constexpr T* allocate(__SIZE_TYPE__ count) noexcept
    {
        if (arena_ == nullptr || count == 0) {
            return nullptr;
        }
        // Overflow-checked byte size: a wrapped count*sizeof(T) reports zero
        // and turns into a nullptr instead of a silently tiny allocation.
        const __SIZE_TYPE__ bytes = detail::buffer_element_bytes(sizeof(T), count);
        return bytes == 0 ? nullptr : static_cast<T*>(arena_->allocate(bytes, alignof(T)));
    }
    CANN_ASC_STL_API constexpr void deallocate(T*, __SIZE_TYPE__) noexcept
    {}
    CANN_ASC_STL_API constexpr monotonic_arena* arena() const noexcept
    {
        return arena_;
    }

    template <class U>
    CANN_ASC_STL_API constexpr bool operator==(const arena_allocator<U>& other) const noexcept
    {
        return arena_ == other.arena();
    }
    template <class U>
    CANN_ASC_STL_API constexpr bool operator!=(const arena_allocator<U>& other) const noexcept
    {
        return !(*this == other);
    }

private:
    template <class>
    friend class arena_allocator;
    monotonic_arena* arena_{};
};

}  // namespace asc

#endif  // asc_stl_lib_guard_detail_memory_arena_h
