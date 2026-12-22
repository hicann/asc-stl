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

#ifndef asc_stl_lib_guard_std_detail_deque_deque_h
#define asc_stl_lib_guard_std_detail_deque_deque_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/assert.h>
#include <asc/std/__deque/block_map.h>
#include <asc/std/__exception/terminate.h>
#include <asc/std/__iterator/iterator_traits.h>
#include <asc/std/__new/nonallocating_new.h>

#if !CANN_ASC_STL_DETAIL_DEVICE_COMPILATION()
#include <stdexcept>
#endif

namespace asc::std {

// Fixed-capacity deque over a finite block map: block_count blocks of
// elements_per_block elements each (16 element slots). End positions wrap
// over the same blocks so that slots freed at either end can be reused. The
// block table itself lives in detail::deque_block_map.  Growth beyond the
// block map and block allocation failure are rejected with a diagnostic
// instead of indexing out of bounds.
template <class T, class Allocator>
class deque {
    static constexpr __SIZE_TYPE__ elements_per_block = 4;
    static constexpr __SIZE_TYPE__ block_count = 4;
    static constexpr __SIZE_TYPE__ element_capacity = elements_per_block * block_count;
    static constexpr __SIZE_TYPE__ initial_position = 8;

    struct block {
        alignas(T) unsigned char storage[sizeof(T) * elements_per_block];
    };

public:
    using value_type = T;
    using allocator_type = Allocator;
    using size_type = __SIZE_TYPE__;
    using difference_type = __PTRDIFF_TYPE__;
    using reference = T&;
    using const_reference = const T&;

    class iterator {
    public:
        using iterator_category = random_access_iterator_tag;
        using value_type = T;
        using difference_type = __PTRDIFF_TYPE__;
        using pointer = T*;
        using reference = T&;

        CANN_ASC_STL_API iterator() = default;
        CANN_ASC_STL_API iterator(deque* owner, size_type position) : owner_(owner), position_(position)
        {}
        CANN_ASC_STL_API reference operator*() const
        {
            CANN_ASC_STL_DETAIL_ASSERT(owner_ != nullptr, "deque::operator*: invalid iterator");
            return owner_->value_at(position_);
        }
        CANN_ASC_STL_API iterator& operator++()
        {
            CANN_ASC_STL_DETAIL_ASSERT(__in_range(position_ + 1), "deque: cannot increment end");
            ++position_;
            return *this;
        }
        CANN_ASC_STL_API iterator operator++(int)
        {
            iterator previous = *this;
            ++*this;
            return previous;
        }
        CANN_ASC_STL_API iterator& operator--()
        {
            CANN_ASC_STL_DETAIL_ASSERT(__in_range(position_ - 1), "deque: cannot decrement begin");
            --position_;
            return *this;
        }
        CANN_ASC_STL_API iterator operator--(int)
        {
            iterator previous = *this;
            --*this;
            return previous;
        }
        CANN_ASC_STL_API iterator& operator+=(difference_type offset)
        {
            CANN_ASC_STL_DETAIL_ASSERT(
                __in_range(position_ + static_cast<size_type>(offset)), "deque: invalid iterator offset");
            position_ += static_cast<size_type>(offset);
            return *this;
        }
        CANN_ASC_STL_API iterator& operator-=(difference_type offset)
        {
            CANN_ASC_STL_DETAIL_ASSERT(
                __in_range(position_ - static_cast<size_type>(offset)), "deque: invalid iterator offset");
            position_ -= static_cast<size_type>(offset);
            return *this;
        }
        CANN_ASC_STL_API reference operator[](difference_type offset) const
        {
            iterator value = *this;
            value += offset;
            return *value;
        }
        friend CANN_ASC_STL_API iterator operator+(iterator value, difference_type offset)
        {
            value += offset;
            return value;
        }
        friend CANN_ASC_STL_API iterator operator+(difference_type offset, iterator value)
        {
            return value + offset;
        }
        friend CANN_ASC_STL_API iterator operator-(iterator value, difference_type offset)
        {
            value -= offset;
            return value;
        }
        friend CANN_ASC_STL_API difference_type operator-(iterator left, iterator right)
        {
            CANN_ASC_STL_DETAIL_ASSERT(left.owner_ == right.owner_, "deque: iterators have different owners");
            // Valid iterators are at most one deque capacity apart, even when
            // their unsigned positions straddle zero.
            const size_type forward = left.position_ - right.position_;
            return forward <= element_capacity ? static_cast<difference_type>(forward) :
                                                 -static_cast<difference_type>(right.position_ - left.position_);
        }
        friend CANN_ASC_STL_API bool operator==(iterator left, iterator right)
        {
            return left.owner_ == right.owner_ && left.position_ == right.position_;
        }
        friend CANN_ASC_STL_API bool operator!=(iterator left, iterator right)
        {
            return !(left == right);
        }
        friend CANN_ASC_STL_API bool operator<(iterator left, iterator right)
        {
            return left - right < 0;
        }
        friend CANN_ASC_STL_API bool operator>(iterator left, iterator right)
        {
            return right < left;
        }
        friend CANN_ASC_STL_API bool operator<=(iterator left, iterator right)
        {
            return !(right < left);
        }
        friend CANN_ASC_STL_API bool operator>=(iterator left, iterator right)
        {
            return !(left < right);
        }

    private:
        CANN_ASC_STL_API bool __in_range(size_type position) const noexcept
        {
            return owner_ != nullptr && position - owner_->begin_ <= owner_->size();
        }

        deque* owner_ = nullptr;
        size_type position_ = 0;
    };

    CANN_ASC_STL_API explicit deque(const Allocator& allocator) noexcept : blocks_(allocator)
    {}
    deque(const deque&) = delete;
    deque& operator=(const deque&) = delete;
    deque(deque&&) = delete;
    deque& operator=(deque&&) = delete;
    CANN_ASC_STL_API ~deque()
    {
        release();
    }

    CANN_ASC_STL_API bool empty() const noexcept
    {
        return begin_ == end_;
    }
    CANN_ASC_STL_API size_type size() const noexcept
    {
        return end_ - begin_;
    }
    CANN_ASC_STL_API reference front() noexcept
    {
        return value_at(begin_);
    }
    CANN_ASC_STL_API const_reference front() const noexcept
    {
        return value_at(begin_);
    }
    CANN_ASC_STL_API reference back() noexcept
    {
        return value_at(end_ - 1);
    }
    CANN_ASC_STL_API const_reference back() const noexcept
    {
        return value_at(end_ - 1);
    }
    CANN_ASC_STL_API reference operator[](size_type index) noexcept
    {
        return value_at(begin_ + index);
    }
    CANN_ASC_STL_API const_reference operator[](size_type index) const noexcept
    {
        return value_at(begin_ + index);
    }
    CANN_ASC_STL_API iterator begin() noexcept
    {
        return iterator(this, begin_);
    }
    CANN_ASC_STL_API iterator end() noexcept
    {
        return iterator(this, end_);
    }
    CANN_ASC_STL_API void push_front(const T& value)
    {
        emplace_front(value);
    }
    CANN_ASC_STL_API void push_front(T&& value)
    {
        emplace_front(static_cast<T&&>(value));
    }
    CANN_ASC_STL_API void push_back(const T& value)
    {
        emplace_back(value);
    }
    CANN_ASC_STL_API void push_back(T&& value)
    {
        emplace_back(static_cast<T&&>(value));
    }
    template <class... Args>
    CANN_ASC_STL_API reference emplace_front(Args&&... args)
    {
        if (size() == element_capacity)
            raise_capacity_overflow();
        const size_type position = begin_ - 1;
        T* address = address_at(position, true);
        ::new (static_cast<void*>(address)) T(static_cast<Args&&>(args)...);
        begin_ = position;
        return *address;
    }
    template <class... Args>
    CANN_ASC_STL_API reference emplace_back(Args&&... args)
    {
        if (size() == element_capacity)
            raise_capacity_overflow();
        T* address = address_at(end_, true);
        ::new (static_cast<void*>(address)) T(static_cast<Args&&>(args)...);
        ++end_;
        return *address;
    }
    CANN_ASC_STL_API void pop_front()
    {
        CANN_ASC_STL_DETAIL_ASSERT(!empty(), "deque::pop_front: empty container");
        address_at(begin_, false)->~T();
        ++begin_;
    }
    CANN_ASC_STL_API void pop_back()
    {
        CANN_ASC_STL_DETAIL_ASSERT(!empty(), "deque::pop_back: empty container");
        --end_;
        address_at(end_, false)->~T();
    }
    CANN_ASC_STL_API void clear() noexcept
    {
        while (!empty())
            pop_back();
    }

private:
    CANN_ASC_STL_API void raise_capacity_overflow() const
    {
#if !CANN_ASC_STL_DETAIL_DEVICE_COMPILATION()
        throw ::std::length_error("asc::std::deque: fixed block map exhausted");
#else
        ::asc::std::terminate();
#endif
    }
    CANN_ASC_STL_API void raise_allocation_failure() const
    {
#if !CANN_ASC_STL_DETAIL_DEVICE_COMPILATION()
        throw ::std::bad_alloc();
#else
        ::asc::std::terminate();
#endif
    }
    CANN_ASC_STL_API T* address_at(size_type position, bool create)
    {
        const size_type block_index = (position / elements_per_block) % block_count;
        block* target = create ? blocks_.ensure_allocated(block_index) : blocks_.at(block_index);
        if (create && target == nullptr)
            raise_allocation_failure();
        unsigned char* bytes = target->storage;
        return reinterpret_cast<T*>(bytes) + position % elements_per_block;
    }
    CANN_ASC_STL_API const T* address_at(size_type position, bool) const
    {
        const size_type block_index = (position / elements_per_block) % block_count;
        const unsigned char* bytes = blocks_.at(block_index)->storage;
        return reinterpret_cast<const T*>(bytes) + position % elements_per_block;
    }
    CANN_ASC_STL_API reference value_at(size_type position)
    {
        CANN_ASC_STL_DETAIL_ASSERT(position - begin_ < size(), "deque::value_at: position out of range");
        return *address_at(position, false);
    }
    CANN_ASC_STL_API const_reference value_at(size_type position) const
    {
        CANN_ASC_STL_DETAIL_ASSERT(position - begin_ < size(), "deque::value_at: position out of range");
        return *address_at(position, false);
    }
    CANN_ASC_STL_API void release() noexcept
    {
        clear();
        blocks_.release();
        begin_ = initial_position;
        end_ = initial_position;
    }

    detail::deque_block_map<block, block_count, Allocator> blocks_;
    size_type begin_ = initial_position;
    size_type end_ = initial_position;
};

}  // namespace asc::std

#endif  // asc_stl_lib_guard_std_detail_deque_deque_h
