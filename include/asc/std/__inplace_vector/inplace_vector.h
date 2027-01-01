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

#ifndef asc_stl_lib_guard_std_detail_inplace_vector_inplace_vector_h
#define asc_stl_lib_guard_std_detail_inplace_vector_inplace_vector_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/assert.h>
#include <asc/std/__exception/out_of_range.h>
#include <asc/std/__fwd/inplace_vector.h>
#include <asc/std/__inplace_vector/checked_modifiers.h>
#include <asc/std/__iterator/reverse_iterator.h>
#include <asc/std/__memory/construct_at.h>
#include <asc/std/__optional/optional.h>
#include <asc/std/__type_traits/enable_if.h>
#include <asc/std/__type_traits/is_nothrow_destructible.h>
#include <asc/std/__type_traits/is_nothrow_move_assignable.h>
#include <asc/std/__type_traits/is_trivially_destructible.h>
#include <asc/std/__utility/declval.h>
#include <asc/std/__utility/forward.h>
#include <asc/std/__utility/move.h>
#include <asc/std/__utility/swap.h>

#if asc_stl_lib_detail_has_host_out_of_range()
#include <initializer_list>
#endif

#if !asc_stl_lib_detail_device_compilation()
#include <new>
#endif

asc_stl_lib_begin_namespace

namespace detail {

// Fixed-capacity inline storage.  The union keeps the zero-capacity
// specialization empty and preserves trivial destruction for element types
// whose destructor is trivial.
template <class T, size_t Capacity, bool TrivialDestruction = is_trivially_destructible_v<T>>
union inplace_vector_storage {
    asc_stl_lib_api constexpr inplace_vector_storage() noexcept : empty()
    {}
    asc_stl_lib_api ~inplace_vector_storage() noexcept
    {}

    char empty;
    T elements[Capacity];
};

template <class T, size_t Capacity>
union inplace_vector_storage<T, Capacity, true> {
    asc_stl_lib_api constexpr inplace_vector_storage() noexcept : empty()
    {}
    asc_stl_lib_api ~inplace_vector_storage() noexcept = default;

    char empty;
    T elements[Capacity];
};

// The zero-capacity storage is empty and trivial in both destruction modes.
template <class T>
union inplace_vector_storage<T, 0, false> {
    asc_stl_lib_api constexpr inplace_vector_storage() noexcept : empty()
    {}
    asc_stl_lib_api ~inplace_vector_storage() noexcept
    {}

    char empty;
};

template <class T>
union inplace_vector_storage<T, 0, true> {
    asc_stl_lib_api constexpr inplace_vector_storage() noexcept : empty()
    {}
    asc_stl_lib_api ~inplace_vector_storage() noexcept = default;

    char empty;
};

// Keep the comparison argument by reference, including when it aliases a slot.
template <class U>
struct inplace_vector_matches {
    const U& value;

    template <class T>
    asc_stl_lib_api constexpr bool operator()(T& element) const noexcept(noexcept(static_cast<bool>(element == value)))
    {
        return static_cast<bool>(element == value);
    }
};

template <class Predicate>
struct inplace_vector_test {
    Predicate& predicate;

    template <class T>
    asc_stl_lib_api constexpr bool operator()(T& element) const
    {
        return static_cast<bool>(predicate(element));
    }
};

template <class T, size_t Capacity, class Predicate>
asc_stl_lib_api constexpr bool inplace_vector_erase_nothrow() noexcept
{
    if constexpr (Capacity == 0) {
        return true;
    } else {
        return is_nothrow_move_assignable_v<T> && is_nothrow_destructible_v<T> &&
            noexcept(static_cast<bool>(::asc::std::declval<Predicate&>()(::asc::std::declval<T&>())));
    }
}

}  // namespace detail

// Inline storage is shared by Host and Device. Only hosted translation units
// with exceptions expose the checked modifiers.
template <class T, size_t Capacity>
class inplace_vector {
#if asc_stl_lib_detail_has_host_out_of_range()
    using __checked = detail::inplace_vector_checked_modifiers<inplace_vector>;
#endif

public:
    using value_type = T;
    using pointer = T*;
    using const_pointer = const T*;
    using reference = T&;
    using const_reference = const T&;
    using size_type = size_t;
    using difference_type = ptrdiff_t;
    using iterator = T*;
    using const_iterator = const T*;
    using reverse_iterator = ::asc::std::reverse_iterator<iterator>;
    using const_reverse_iterator = ::asc::std::reverse_iterator<const_iterator>;

    asc_stl_lib_api constexpr inplace_vector() noexcept : size_(0)
    {}

    asc_stl_lib_api constexpr inplace_vector(const inplace_vector& other) : inplace_vector()
    {
        if constexpr (Capacity != 0) {
            while (size_ < other.size_) {
                unchecked_emplace_back(other[size_]);
            }
        }
    }

    asc_stl_lib_api constexpr inplace_vector(inplace_vector&& other) : inplace_vector()
    {
        if constexpr (Capacity != 0) {
            while (size_ < other.size_) {
                unchecked_emplace_back(::asc::std::move(other[size_]));  // NOLINT(build/include_what_you_use)
            }
        }
    }

    asc_stl_lib_api constexpr inplace_vector& operator=(const inplace_vector& other)
    {
        if constexpr (Capacity != 0) {
            if (this != &other) {
                const size_type common = size_ < other.size_ ? size_ : other.size_;
                for (size_type index = 0; index < common; ++index) {
                    (*this)[index] = other[index];
                }
                while (size_ > other.size_) {
                    pop_back();
                }
                while (size_ < other.size_) {
                    unchecked_emplace_back(other[size_]);
                }
            }
        }
        return *this;
    }

    asc_stl_lib_api constexpr inplace_vector& operator=(inplace_vector&& other)
    {
        if constexpr (Capacity != 0) {
            if (this != &other) {
                const size_type common = size_ < other.size_ ? size_ : other.size_;
                for (size_type index = 0; index < common; ++index) {
                    (*this)[index] = ::asc::std::move(other[index]);  // NOLINT(build/include_what_you_use)
                }
                while (size_ > other.size_) {
                    pop_back();
                }
                while (size_ < other.size_) {
                    unchecked_emplace_back(::asc::std::move(other[size_]));  // NOLINT(build/include_what_you_use)
                }
            }
        }
        return *this;
    }

    asc_stl_lib_api ~inplace_vector()
    {
        if constexpr (!is_trivially_destructible_v<T>) {
            while (size_ != 0) {
                pop_back();
            }
        }
    }

    asc_stl_lib_api constexpr size_type size() const noexcept
    {
        return size_;
    }
    asc_stl_lib_api static constexpr size_type max_size() noexcept
    {
        return Capacity;
    }
    asc_stl_lib_api static constexpr size_type capacity() noexcept
    {
        return Capacity;
    }
    asc_stl_lib_api constexpr bool empty() const noexcept
    {
        return size_ == 0;
    }

    asc_stl_lib_api constexpr pointer data() noexcept
    {
        if constexpr (Capacity == 0) {
            return nullptr;
        } else {
            return storage_.elements;
        }
    }
    asc_stl_lib_api constexpr const_pointer data() const noexcept
    {
        if constexpr (Capacity == 0) {
            return nullptr;
        } else {
            return storage_.elements;
        }
    }

    asc_stl_lib_api constexpr iterator begin() noexcept
    {
        return data();
    }
    asc_stl_lib_api constexpr const_iterator begin() const noexcept
    {
        return data();
    }
    asc_stl_lib_api constexpr const_iterator cbegin() const noexcept
    {
        return data();
    }
    asc_stl_lib_api constexpr iterator end() noexcept
    {
        return data() + size_;
    }
    asc_stl_lib_api constexpr const_iterator end() const noexcept
    {
        return data() + size_;
    }
    asc_stl_lib_api constexpr const_iterator cend() const noexcept
    {
        return data() + size_;
    }

    asc_stl_lib_api constexpr reverse_iterator rbegin() noexcept
    {
        return reverse_iterator(end());
    }
    asc_stl_lib_api constexpr const_reverse_iterator rbegin() const noexcept
    {
        return const_reverse_iterator(end());
    }
    asc_stl_lib_api constexpr reverse_iterator rend() noexcept
    {
        return reverse_iterator(begin());
    }
    asc_stl_lib_api constexpr const_reverse_iterator rend() const noexcept
    {
        return const_reverse_iterator(begin());
    }
    asc_stl_lib_api constexpr const_reverse_iterator crbegin() const noexcept
    {
        return const_reverse_iterator(end());
    }
    asc_stl_lib_api constexpr const_reverse_iterator crend() const noexcept
    {
        return const_reverse_iterator(begin());
    }

    asc_stl_lib_api constexpr reference front() noexcept
    {
        asc_stl_lib_detail_assert(!empty(), "inplace_vector::front: empty container");
        return data()[0];
    }
    asc_stl_lib_api constexpr const_reference front() const noexcept
    {
        asc_stl_lib_detail_assert(!empty(), "inplace_vector::front: empty container");
        return data()[0];
    }
    asc_stl_lib_api constexpr reference back() noexcept
    {
        asc_stl_lib_detail_assert(!empty(), "inplace_vector::back: empty container");
        return data()[size_ - 1];
    }
    asc_stl_lib_api constexpr const_reference back() const noexcept
    {
        asc_stl_lib_detail_assert(!empty(), "inplace_vector::back: empty container");
        return data()[size_ - 1];
    }

    asc_stl_lib_api constexpr reference operator[](size_type index) noexcept
    {
        asc_stl_lib_detail_assert(index < size(), "inplace_vector::operator[]: index out of range");
        return data()[index];
    }
    asc_stl_lib_api constexpr const_reference operator[](size_type index) const noexcept
    {
        asc_stl_lib_detail_assert(index < size(), "inplace_vector::operator[]: index out of range");
        return data()[index];
    }

#if asc_stl_lib_detail_has_host_out_of_range()
    asc_stl_lib_nodiscard asc_stl_lib_host_api constexpr reference at(size_type index)
    {
        if (index >= size_)
            ::asc::std::__throw_out_of_range("asc::std::inplace_vector::at");
        return data()[index];
    }
    asc_stl_lib_nodiscard asc_stl_lib_host_api constexpr const_reference at(size_type index) const
    {
        if (index >= size_)
            ::asc::std::__throw_out_of_range("asc::std::inplace_vector::at");
        return data()[index];
    }

    asc_stl_lib_host_api static constexpr void reserve(size_type count)
    {
        if (count > Capacity)
            throw ::std::bad_alloc();
    }

    template <class... Args>
    asc_stl_lib_host_api constexpr reference emplace_back(Args&&... args)
    {
        return __checked::emplace_back(
            *this, ::asc::std::forward<Args>(args)...);  // NOLINT(build/include_what_you_use)
    }
    asc_stl_lib_host_api constexpr reference push_back(const T& value)
    {
        return emplace_back(value);
    }
    asc_stl_lib_host_api constexpr reference push_back(T&& value)
    {
        return emplace_back(::asc::std::move(value));  // NOLINT(build/include_what_you_use)
    }

    asc_stl_lib_host_api constexpr iterator insert(const_iterator position, const T& value)
    {
        return __checked::insert(*this, position, [&] { push_back(value); });
    }
    asc_stl_lib_host_api constexpr iterator insert(const_iterator position, T&& value)
    {
        return __checked::insert(
            *this, position, [&] { push_back(::asc::std::move(value)); });  // NOLINT(build/include_what_you_use)
    }
    asc_stl_lib_host_api constexpr iterator insert(const_iterator position, size_type count, const T& value)
    {
        return __checked::insert_copies(*this, position, count, value);
    }
    template <class InputIt, enable_if_t<__reverse_iterator_detail::__has_input_traversal<InputIt>, int> = 0>
    asc_stl_lib_host_api constexpr iterator insert(const_iterator position, InputIt first, InputIt last)
    {
        return __checked::insert_range(*this, position, first, last);
    }
    asc_stl_lib_host_api constexpr iterator insert(const_iterator position, ::std::initializer_list<T> values)
    {
        return insert(position, values.begin(), values.end());
    }

    asc_stl_lib_host_api constexpr void resize(size_type count)
    {
        __checked::resize(*this, count);
    }
    asc_stl_lib_host_api constexpr void resize(size_type count, const T& value)
    {
        __checked::resize(*this, count, value);
    }
#endif

    template <class... Args>
    asc_stl_lib_api constexpr reference unchecked_emplace_back(Args&&... args)
    {
        asc_stl_lib_detail_assert(size_ < Capacity, "inplace_vector::unchecked_emplace_back: capacity exhausted");
        pointer result = ::asc::std::construct_at(
            data() + size_, ::asc::std::forward<Args>(args)...);  // NOLINT(build/include_what_you_use)
        ++size_;
        return *result;
    }

    template <class... Args>
    asc_stl_lib_api constexpr optional<reference> try_emplace_back(Args&&... args)
    {
        if (size_ == Capacity) {
            return nullopt;
        }
        return optional<reference>(
            unchecked_emplace_back(::asc::std::forward<Args>(args)...));  // NOLINT(build/include_what_you_use)
    }

    asc_stl_lib_api constexpr optional<reference> try_push_back(const T& value)
    {
        return try_emplace_back(value);
    }

    asc_stl_lib_api constexpr optional<reference> try_push_back(T&& value)
    {
        return try_emplace_back(::asc::std::move(value));  // NOLINT(build/include_what_you_use)
    }

    asc_stl_lib_api constexpr reference unchecked_push_back(const T& value)
    {
        return unchecked_emplace_back(value);
    }

    asc_stl_lib_api constexpr reference unchecked_push_back(T&& value)
    {
        return unchecked_emplace_back(::asc::std::move(value));  // NOLINT(build/include_what_you_use)
    }

    asc_stl_lib_api constexpr void pop_back() noexcept
    {
        asc_stl_lib_detail_assert(!empty(), "inplace_vector::pop_back: empty container");
        --size_;
        ::asc::std::__destroy_at(data() + size_);
    }

    asc_stl_lib_api constexpr void clear() noexcept
    {
        while (size_ != 0) {
            pop_back();
        }
    }

    asc_stl_lib_api constexpr iterator erase(const_iterator position)
    {
        asc_stl_lib_detail_assert(
            __contains(position) && position != cend(), "inplace_vector::erase: invalid position");
        iterator where = data() + (position - data());
        for (iterator moved = where + 1; moved != end(); ++moved) {
            *(moved - 1) = ::asc::std::move(*moved);  // NOLINT(build/include_what_you_use)
        }
        pop_back();
        return where;
    }

    asc_stl_lib_api constexpr iterator erase(const_iterator first, const_iterator last)
    {
        asc_stl_lib_detail_assert(
            __contains(first) && __contains(last) && first <= last, "inplace_vector::erase: invalid range");
        iterator head = data() + (first - data());
        const size_type removed = static_cast<size_type>(last - first);
        if (removed == 0) {
            return head;
        }
        for (iterator moved = data() + (last - data()); moved != end(); ++moved) {
            *head = ::asc::std::move(*moved);  // NOLINT(build/include_what_you_use)
            ++head;
        }
        for (size_type index = 0; index < removed; ++index) {
            pop_back();
        }
        return data() + (first - data());
    }

    template <class Predicate>
    asc_stl_lib_api constexpr size_type erase_if(Predicate predicate)
    {
        if constexpr (Capacity == 0) {
            (void)predicate;
            return 0;
        } else {
            const size_type original = size_;
            size_type kept = 0;
            for (size_type index = 0; index < original; ++index) {
                if (!predicate(storage_.elements[index])) {
                    if (index != kept) {
                        storage_.elements[kept] =
                            ::asc::std::move(storage_.elements[index]);  // NOLINT(build/include_what_you_use)
                    }
                    ++kept;
                }
            }
            while (size_ > kept) {
                pop_back();
            }
            return original - kept;
        }
    }

    asc_stl_lib_api constexpr void swap(inplace_vector& other)
    {
        if constexpr (Capacity != 0) {
            if (this == &other) {
                return;
            }
            const size_type common = size_ < other.size_ ? size_ : other.size_;
            for (size_type index = 0; index < common; ++index) {
                using ::asc::std::swap;
                swap((*this)[index], other[index]);
            }
            inplace_vector& smaller = size_ < other.size_ ? *this : other;
            inplace_vector& larger = size_ < other.size_ ? other : *this;
            const size_type smaller_original = smaller.size_;
            for (size_type index = smaller_original; index < larger.size_; ++index) {
                smaller.unchecked_emplace_back(::asc::std::move(larger[index]));  // NOLINT(build/include_what_you_use)
            }
            while (larger.size_ > smaller_original) {
                larger.pop_back();
            }
        }
    }

private:
    // Equality is defined even if the caller accidentally supplies a pointer to another array.
    asc_stl_lib_api constexpr bool __contains(const_iterator it) const noexcept
    {
        for (auto current = cbegin(); current != cend(); ++current) {
            if (current == it)
                return true;
        }
        return it == cend();
    }

    detail::inplace_vector_storage<T, Capacity> storage_;
    size_type size_;
};

template <class T, size_t Capacity, class U = T>
asc_stl_lib_api constexpr size_t erase(inplace_vector<T, Capacity>& values, const U& value) noexcept(
    detail::inplace_vector_erase_nothrow<T, Capacity, detail::inplace_vector_matches<U>>())
{
    return values.erase_if(detail::inplace_vector_matches<U>{value});
}

template <class T, size_t Capacity, class Predicate>
asc_stl_lib_api constexpr size_t erase_if(inplace_vector<T, Capacity>& values, Predicate predicate) noexcept(
    is_nothrow_destructible_v<Predicate> && detail::inplace_vector_erase_nothrow<T, Capacity, Predicate>())
{
    return values.erase_if(detail::inplace_vector_test<Predicate>{predicate});
}

asc_stl_lib_end_namespace

#endif  // asc_stl_lib_guard_std_detail_inplace_vector_inplace_vector_h
