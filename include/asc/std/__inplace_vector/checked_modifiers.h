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

#ifndef asc_stl_lib_guard_std_detail_inplace_vector_checked_modifiers_h
#define asc_stl_lib_guard_std_detail_inplace_vector_checked_modifiers_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/std/__exception/out_of_range.h>

#if asc_stl_lib_detail_has_host_out_of_range()
#include <asc/std/__iterator/reverse_iterator.h>
#include <asc/std/__numeric/gcd_lcm.h>
#include <asc/std/__utility/exception_guard.h>
#include <asc/std/__utility/forward.h>
#include <asc/std/__utility/move.h>

#include <new>

asc_stl_lib_begin_namespace

namespace detail {

// Work through the container's existing public operations. The helper owns no storage.
template <class Vector>
struct inplace_vector_checked_modifiers {
    using T = typename Vector::value_type;
    using size_type = typename Vector::size_type;
    using iterator = typename Vector::iterator;
    using const_iterator = typename Vector::const_iterator;
    using pointer = typename Vector::pointer;

    template <class... Args>
    asc_stl_lib_host_api static constexpr T& emplace_back(Vector& values, Args&&... args)
    {
        if constexpr (Vector::capacity() == 0) {
            throw ::std::bad_alloc();
        } else {
            if (values.size() == Vector::capacity())
                throw ::std::bad_alloc();
            return values.unchecked_emplace_back(
                ::asc::std::forward<Args>(args)...);  // NOLINT(build/include_what_you_use)
        }
    }

    asc_stl_lib_host_api static constexpr iterator insert_copies(
        Vector& values, const_iterator position, size_type count, const T& value)
    {
        if (count > Vector::capacity() - values.size())
            throw ::std::bad_alloc();
        return insert(values, position, [&] {
            for (size_type i = 0; i < count; ++i)
                values.emplace_back(value);
        });
    }

    template <class InputIt>
    asc_stl_lib_host_api static constexpr iterator insert_range(
        Vector& values, const_iterator position, InputIt& first, InputIt& last)
    {
        // The legacy category can still promise multipass traversal when the
        // iterator concept is only input. Reject overflow before consuming any values.
        if constexpr (__reverse_iterator_detail::__has_forward_traversal<InputIt>) {
            size_type remaining = Vector::capacity() - values.size();
            for (auto probe = first; probe != last; ++probe) {
                if (remaining == 0)
                    throw ::std::bad_alloc();
                --remaining;
            }
        }
        return insert(values, position, [&] {
            for (; first != last; ++first) {
                if (values.size() == Vector::capacity())
                    throw ::std::bad_alloc();
                values.emplace_back(*first);
            }
        });
    }

    template <class... Args>
    asc_stl_lib_host_api static constexpr void resize(Vector& values, size_type count, const Args&... args)
    {
        values.reserve(count);
        if constexpr (Vector::capacity() != 0) {
            while (values.size() > count)
                values.pop_back();
            auto guard = growth_guard(values);
            while (values.size() < count)
                values.unchecked_emplace_back(args...);
            guard.__complete();
        }
    }

    template <class Append>
    asc_stl_lib_host_api static constexpr iterator insert(Vector& values, const_iterator position, Append append)
    {
        // Search from the end so appending is constant time, even with position checks.
        size_type offset = values.size();
        while (offset != 0 && position != values.data() + offset)
            --offset;
        if (offset == 0 && position != values.data())
            ::asc::std::__throw_out_of_range("asc::std::inplace_vector::insert");

        // Materialize aliased values and single-pass input before rearranging the suffix.
        const size_type original = values.size();
        auto guard = growth_guard(values);
        append();
        if constexpr (Vector::capacity() != 0) {
            if (offset != original && original != values.size())
                rotate_inserted(values, offset, original);
        }
        guard.__complete();
        return offset == 0 ? values.begin() : values.begin() + offset;
    }

private:
    asc_stl_lib_host_api static constexpr auto growth_guard(Vector& values)
    {
        return ::asc::std::__make_exception_guard([&values, original = values.size()] {
            while (values.size() > original)
                values.pop_back();
        });
    }

    // Rotate the two blocks by moving each cycle through one temporary.
    // Inserting move-assignable elements must not depend on a user-provided swap.
    asc_stl_lib_host_api static constexpr void rotate_inserted(Vector& values, size_type offset, size_type original)
    {
        const size_type left = original - offset;
        const size_type right = values.size() - original;
        const size_type cycles = ::asc::std::gcd(left, right);
        pointer first = values.data() + offset;
        for (size_type start = 0; start < cycles; ++start) {
            T saved(::asc::std::move(first[start]));  // NOLINT(build/include_what_you_use)
            size_type hole = start;
            for (;;) {
                const size_type next = hole < right ? hole + left : hole - right;
                if (next == start)
                    break;
                first[hole] = ::asc::std::move(first[next]);  // NOLINT(build/include_what_you_use)
                hole = next;
            }
            first[hole] = ::asc::std::move(saved);  // NOLINT(build/include_what_you_use)
        }
    }
};

}  // namespace detail

asc_stl_lib_end_namespace

#endif

#endif  // asc_stl_lib_guard_std_detail_inplace_vector_checked_modifiers_h
