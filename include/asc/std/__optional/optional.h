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

#ifndef asc_stl_lib_guard_std_detail_optional_optional_h
#define asc_stl_lib_guard_std_detail_optional_optional_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/assert.h>
#include <asc/__detail/attributes.h>
#include <asc/std/__concepts/concept_macros.h>
#include <asc/std/__concepts/invocable.h>
#include <asc/std/__functional/invoke.h>
#include <asc/std/__fwd/optional.h>
#include <asc/std/__memory/addressof.h>
#include <asc/std/__optional/nullopt.h>
#include <asc/std/__optional/optional_base.h>
#include <asc/std/__type_traits/disjunction.h>
#include <asc/std/__type_traits/is_assignable.h>
#include <asc/std/__type_traits/is_constructible.h>
#include <asc/std/__type_traits/is_convertible.h>
#include <asc/std/__type_traits/is_copy_constructible.h>
#include <asc/std/__type_traits/is_move_constructible.h>
#include <asc/std/__type_traits/is_object.h>
#include <asc/std/__type_traits/is_reference.h>
#include <asc/std/__type_traits/is_same.h>
#include <asc/std/__type_traits/is_swappable.h>
#include <asc/std/__type_traits/remove_cv.h>
#include <asc/std/__type_traits/remove_cvref.h>
#include <asc/std/__utility/declval.h>
#include <asc/std/__utility/exception_guard.h>
#include <asc/std/__utility/forward.h>
#include <asc/std/__utility/in_place.h>
#include <asc/std/__utility/move.h>
#include <asc/std/__utility/swap.h>
#if !asc_stl_lib_detail_device_compilation()
// In-place list construction/emplace overloads go through the host initializer_list
// (the device side does not participate).
#include <initializer_list>
#endif

#if asc_stl_lib_detail_hosted() && !asc_stl_lib_detail_device_compilation() && asc_stl_lib_detail_has_exceptions() && \
    __has_include(<optional>)
#include <optional>
#define asc_stl_lib_detail_has_host_checked_optional() 1
#else
#define asc_stl_lib_detail_has_host_checked_optional() 0
#endif

asc_stl_lib_begin_namespace

#if asc_stl_lib_detail_has_host_checked_optional()
using ::std::bad_optional_access;
#endif

// Converting-construction constraint pieces: separate constructibility and
// implicit-conversion discriminants for the value form and the optional<U>
// form. If any of the four value categories of optional<U> can construct or
// convert to T, the pair counts as "T and optional interconvertible" and is
// excluded from converting construction, preventing accidental wrapping into
// a nested optional.
template <class T, class U>
struct __opt_check_constructible_from_opt
    : disjunction<is_constructible<T, optional<U>&>, is_constructible<T, const optional<U>&>,
          is_constructible<T, optional<U>&&>, is_constructible<T, const optional<U>&&>, is_convertible<optional<U>&, T>,
          is_convertible<const optional<U>&, T>, is_convertible<optional<U>&&, T>,
          is_convertible<const optional<U>&&, T>> {};

template <class T, class U>
inline constexpr bool __opt_is_implicitly_constructible = is_constructible_v<T, U> && is_convertible_v<U, T>;

template <class T, class U>
inline constexpr bool __opt_is_explicitly_constructible = is_constructible_v<T, U> && !is_convertible_v<U, T>;

template <class T, class U>
inline constexpr bool __opt_is_constructible_from_value =
    !is_same_v<remove_cvref_t<U>, in_place_t> && !is_same_v<remove_cvref_t<U>, optional<T>> &&
    !(is_same_v<remove_cv_t<T>, bool> && __is_asc_std_optional_v<remove_cvref_t<U>>);

template <class T, class U>
inline constexpr bool __opt_is_constructible_from_opt =
    !is_same_v<U, T> && (is_same_v<remove_cv_t<T>, bool> || !__opt_check_constructible_from_opt<T, U>::value);

// Preserve a source wrapper when T itself accepts it, except that bool must always use the contained value.
template <class T, class U>
inline constexpr bool __opt_is_assignable_from_opt = __opt_is_constructible_from_opt<T, U> &&
    (is_same_v<remove_cv_t<T>, bool> ||
        !disjunction<is_assignable<T&, optional<U>&>, is_assignable<T&, const optional<U>&>,
            is_assignable<T&, optional<U>&&>, is_assignable<T&, const optional<U>&&>>::value);

template <class T>
class optional : private __optional_base<T> {
    static_assert(is_object_v<T>, "asc::std::optional requires a non-reference object type");
    static_assert(!is_reference_v<T>, "asc::std::optional<T&> is not in the frozen product boundary");
    using base = __optional_base<T>;

    template <class>
    friend class optional;

public:
    using value_type = T;
    asc_stl_lib_api constexpr optional() noexcept = default;
    asc_stl_lib_api constexpr optional(nullopt_t) noexcept
    {}

    asc_stl_lib_api constexpr optional(const optional&) = default;
    asc_stl_lib_api constexpr optional(optional&&) = default;

    // Converting construction splits on convertibility: implicitly convertible
    // combinations support copy initialization; the rest stay explicit.
    template <class U,
        enable_if_t<__opt_is_constructible_from_opt<T, U> && __opt_is_implicitly_constructible<T, const U&>, int> = 0>
    asc_stl_lib_api constexpr optional(const optional<U>& other)
    {
        if (other.has_value()) {
            this->construct(*other);
        }
    }
    template <class U,
        enable_if_t<__opt_is_constructible_from_opt<T, U> && __opt_is_explicitly_constructible<T, const U&>, int> = 0>
    asc_stl_lib_api constexpr explicit optional(const optional<U>& other)
    {
        if (other.has_value()) {
            this->construct(*other);
        }
    }
    template <class U,
        enable_if_t<__opt_is_constructible_from_opt<T, U> && __opt_is_implicitly_constructible<T, U>, int> = 0>
    asc_stl_lib_api constexpr optional(optional<U>&& other)
    {
        if (other.has_value()) {
            this->construct(*::asc::std::move(other));
        }
    }
    template <class U,
        enable_if_t<__opt_is_constructible_from_opt<T, U> && __opt_is_explicitly_constructible<T, U>, int> = 0>
    asc_stl_lib_api constexpr explicit optional(optional<U>&& other)
    {
        if (other.has_value()) {
            this->construct(*::asc::std::move(other));
        }
    }
    template <class U = T,
        enable_if_t<__opt_is_constructible_from_value<T, U> && __opt_is_implicitly_constructible<T, U>, int> = 0>
    asc_stl_lib_api constexpr optional(U&& value) : base(in_place, ::asc::std::forward<U>(value))
    {}
    template <class U = T,
        enable_if_t<__opt_is_constructible_from_value<T, U> && __opt_is_explicitly_constructible<T, U>, int> = 0>
    asc_stl_lib_api constexpr explicit optional(U&& value) : base(in_place, ::asc::std::forward<U>(value))
    {}
    template <class... Args>
    asc_stl_lib_api constexpr explicit optional(in_place_t, Args&&... args)
        : base(in_place, ::asc::std::forward<Args>(args)...)
    {}
#if !asc_stl_lib_detail_device_compilation()
    template <class U, class... Args, enable_if_t<is_constructible_v<T, ::std::initializer_list<U>&, Args...>, int> = 0>
    asc_stl_lib_api constexpr explicit optional(in_place_t, ::std::initializer_list<U> list, Args&&... args)
        : base(in_place, list, ::asc::std::forward<Args>(args)...)
    {}
#endif

    asc_stl_lib_api constexpr optional& operator=(nullopt_t) noexcept
    {
        reset();
        return *this;
    }
    asc_stl_lib_api constexpr optional& operator=(const optional&) = default;
    asc_stl_lib_api constexpr optional& operator=(optional&&) = default;

    template <class U,
        enable_if_t<__opt_is_constructible_from_value<T, U> && is_constructible_v<T, U> && is_assignable_v<T&, U>,
            int> = 0>
    asc_stl_lib_api constexpr optional& operator=(U&& value)
    {
        if (this->engaged_) {
            this->storage_.value_ = ::asc::std::forward<U>(value);
        } else {
            this->construct(::asc::std::forward<U>(value));
        }
        return *this;
    }
    template <class U,
        enable_if_t<__opt_is_assignable_from_opt<T, U> && is_constructible_v<T, const U&> &&
                is_assignable_v<T&, const U&>,
            int> = 0>
    asc_stl_lib_api constexpr optional& operator=(const optional<U>& other)
    {
        assign(other);
        return *this;
    }
    template <class U,
        enable_if_t<__opt_is_assignable_from_opt<T, U> && is_constructible_v<T, U> && is_assignable_v<T&, U>, int> = 0>
    asc_stl_lib_api constexpr optional& operator=(optional<U>&& other)
    {
        assign(::asc::std::move(other));
        return *this;
    }

    template <class... Args>
    asc_stl_lib_api constexpr T& emplace(Args&&... args)
    {
        reset();
        return this->construct(::asc::std::forward<Args>(args)...);
    }
#if !asc_stl_lib_detail_device_compilation()
    template <class U, class... Args, enable_if_t<is_constructible_v<T, ::std::initializer_list<U>&, Args...>, int> = 0>
    asc_stl_lib_api constexpr T& emplace(::std::initializer_list<U> list, Args&&... args)
    {
        reset();
        return this->construct(list, ::asc::std::forward<Args>(args)...);
    }
#endif
    asc_stl_lib_api constexpr void reset() noexcept
    {
        base::reset();
    }
    asc_stl_lib_api constexpr void swap(optional& other) noexcept(
        is_nothrow_move_constructible_v<T> && is_nothrow_swappable_v<T>)
    {
        if (this->engaged_ && other.engaged_) {
            using ::asc::std::swap;
            swap(this->storage_.value_, other.storage_.value_);
        } else if (this->engaged_) {
            other.construct(::asc::std::move(this->storage_.value_));
            reset();
        } else if (other.engaged_) {
            this->construct(::asc::std::move(other.storage_.value_));
            other.reset();
        }
    }

    asc_stl_lib_api constexpr T* operator->() noexcept
    {
        asc_stl_lib_detail_assert(has_value(), "optional has no value");
        return ::asc::std::addressof(this->storage_.value_);
    }
    asc_stl_lib_api constexpr const T* operator->() const noexcept
    {
        asc_stl_lib_detail_assert(has_value(), "optional has no value");
        return ::asc::std::addressof(this->storage_.value_);
    }
#if asc_stl_lib_detail_has_host_checked_optional()
    asc_stl_lib_host_api constexpr T& value() &
    {
        if (!has_value())
            throw bad_optional_access();
        return this->storage_.value_;
    }
    asc_stl_lib_host_api constexpr const T& value() const&
    {
        if (!has_value())
            throw bad_optional_access();
        return this->storage_.value_;
    }
    asc_stl_lib_host_api constexpr T&& value() &&
    {
        if (!has_value())
            throw bad_optional_access();
        return ::asc::std::move(this->storage_.value_);
    }
    asc_stl_lib_host_api constexpr const T&& value() const&&
    {
        if (!has_value())
            throw bad_optional_access();
        return ::asc::std::move(this->storage_.value_);
    }
#endif

    asc_stl_lib_api constexpr T& operator*() & noexcept
    {
        asc_stl_lib_detail_assert(has_value(), "optional has no value");
        return this->storage_.value_;
    }
    asc_stl_lib_api constexpr const T& operator*() const& noexcept
    {
        asc_stl_lib_detail_assert(has_value(), "optional has no value");
        return this->storage_.value_;
    }
    asc_stl_lib_api constexpr T&& operator*() && noexcept
    {
        asc_stl_lib_detail_assert(has_value(), "optional has no value");
        return ::asc::std::move(this->storage_.value_);
    }
    asc_stl_lib_api constexpr const T&& operator*() const&& noexcept
    {
        asc_stl_lib_detail_assert(has_value(), "optional has no value");
        return ::asc::std::move(this->storage_.value_);
    }
    asc_stl_lib_api constexpr explicit operator bool() const noexcept
    {
        return this->engaged_;
    }
    asc_stl_lib_api constexpr bool has_value() const noexcept
    {
        return this->engaged_;
    }
    template <class U>
    asc_stl_lib_api constexpr T value_or(U&& default_value) const&
    {
        return this->engaged_ ? this->storage_.value_ : static_cast<T>(::asc::std::forward<U>(default_value));
    }
    template <class U>
    asc_stl_lib_api constexpr T value_or(U&& default_value) &&
    {
        return this->engaged_ ? ::asc::std::move(this->storage_.value_) :
                                static_cast<T>(::asc::std::forward<U>(default_value));
    }

private:
    template <class Other>
    asc_stl_lib_api constexpr void assign(Other&& other)
    {
        if (!other.has_value()) {
            reset();
        } else if (this->engaged_) {
            this->storage_.value_ = *::asc::std::forward<Other>(other);  // NOLINT(build/include_what_you_use)
        } else {
            this->construct(*::asc::std::forward<Other>(other));  // NOLINT(build/include_what_you_use)
        }
    }
};

// Copy assignment copies the binding. An implicit conversion from a compatible
// lvalue can therefore rebind the wrapper without writing through the old reference.
template <class T>
class optional<T&> {
public:
    using value_type = T;

    asc_stl_lib_api constexpr optional() noexcept = default;
    asc_stl_lib_api constexpr optional(nullopt_t) noexcept
    {}
    asc_stl_lib_api constexpr optional(const optional&) noexcept = default;
    template <class U, enable_if_t<is_same_v<remove_cv_t<U>, remove_cv_t<T>> && is_convertible_v<U*, T*>, int> = 0>
    asc_stl_lib_api constexpr optional(U& value) noexcept : pointer_(::asc::std::addressof(value))
    {}

    asc_stl_lib_api constexpr optional& operator=(nullopt_t) noexcept
    {
        pointer_ = nullptr;
        return *this;
    }
    asc_stl_lib_api constexpr optional& operator=(const optional&) noexcept = default;

    asc_stl_lib_api constexpr explicit operator bool() const noexcept
    {
        return pointer_ != nullptr;
    }
    asc_stl_lib_api constexpr bool has_value() const noexcept
    {
        return pointer_ != nullptr;
    }
    asc_stl_lib_api constexpr T& operator*() const noexcept
    {
        asc_stl_lib_detail_assert(has_value(), "optional has no value");
        return *pointer_;
    }
    asc_stl_lib_api constexpr T* operator->() const noexcept
    {
        asc_stl_lib_detail_assert(has_value(), "optional has no value");
        return pointer_;
    }

private:
    T* pointer_ = nullptr;
};

template <class T, class U>
asc_stl_lib_api constexpr bool operator==(const optional<T>& left, const optional<U>& right)
{
    return left ? (right && *left == *right) : !right;
}
template <class T, class U>
asc_stl_lib_api constexpr bool operator!=(const optional<T>& left, const optional<U>& right)
{
    return left ? (!right || *left != *right) : static_cast<bool>(right);
}
template <class T, class U>
asc_stl_lib_api constexpr bool operator<(const optional<T>& left, const optional<U>& right)
{
    return right && (!left || *left < *right);
}
template <class T, class U>
asc_stl_lib_api constexpr bool operator<=(const optional<T>& left, const optional<U>& right)
{
    return !left || (right && *left <= *right);
}
template <class T, class U>
asc_stl_lib_api constexpr bool operator>(const optional<T>& left, const optional<U>& right)
{
    return left && (!right || *left > *right);
}
template <class T, class U>
asc_stl_lib_api constexpr bool operator>=(const optional<T>& left, const optional<U>& right)
{
    return !right || (left && *left >= *right);
}

template <class T>
asc_stl_lib_api constexpr bool operator==(const optional<T>& value, nullopt_t) noexcept
{
    return !value;
}
template <class T>
asc_stl_lib_api constexpr bool operator==(nullopt_t, const optional<T>& value) noexcept
{
    return !value;
}
template <class T>
asc_stl_lib_api constexpr bool operator!=(const optional<T>& value, nullopt_t) noexcept
{
    return static_cast<bool>(value);
}
template <class T>
asc_stl_lib_api constexpr bool operator!=(nullopt_t, const optional<T>& value) noexcept
{
    return static_cast<bool>(value);
}
template <class T>
asc_stl_lib_api constexpr bool operator<(const optional<T>&, nullopt_t) noexcept
{
    return false;
}
template <class T>
asc_stl_lib_api constexpr bool operator<(nullopt_t, const optional<T>& value) noexcept
{
    return static_cast<bool>(value);
}
template <class T>
asc_stl_lib_api constexpr bool operator<=(const optional<T>& value, nullopt_t) noexcept
{
    return !value;
}
template <class T>
asc_stl_lib_api constexpr bool operator<=(nullopt_t, const optional<T>&) noexcept
{
    return true;
}
template <class T>
asc_stl_lib_api constexpr bool operator>(const optional<T>& value, nullopt_t) noexcept
{
    return static_cast<bool>(value);
}
template <class T>
asc_stl_lib_api constexpr bool operator>(nullopt_t, const optional<T>&) noexcept
{
    return false;
}
template <class T>
asc_stl_lib_api constexpr bool operator>=(const optional<T>&, nullopt_t) noexcept
{
    return true;
}
template <class T>
asc_stl_lib_api constexpr bool operator>=(nullopt_t, const optional<T>& value) noexcept
{
    return !value;
}

template <class T, class U>
asc_stl_lib_api constexpr bool operator==(const optional<T>& left, const U& right)
{
    return left && *left == right;
}
template <class T, class U>
asc_stl_lib_api constexpr bool operator==(const T& left, const optional<U>& right)
{
    return right && left == *right;
}
template <class T, class U>
asc_stl_lib_api constexpr bool operator!=(const optional<T>& left, const U& right)
{
    return !left || *left != right;
}
template <class T, class U>
asc_stl_lib_api constexpr bool operator!=(const T& left, const optional<U>& right)
{
    return !right || left != *right;
}
template <class T, class U>
asc_stl_lib_api constexpr bool operator<(const optional<T>& left, const U& right)
{
    return !left || *left < right;
}
template <class T, class U>
asc_stl_lib_api constexpr bool operator<(const T& left, const optional<U>& right)
{
    return right && left < *right;
}
template <class T, class U>
asc_stl_lib_api constexpr bool operator<=(const optional<T>& left, const U& right)
{
    return !left || *left <= right;
}
template <class T, class U>
asc_stl_lib_api constexpr bool operator<=(const T& left, const optional<U>& right)
{
    return right && left <= *right;
}
template <class T, class U>
asc_stl_lib_api constexpr bool operator>(const optional<T>& left, const U& right)
{
    return left && *left > right;
}
template <class T, class U>
asc_stl_lib_api constexpr bool operator>(const T& left, const optional<U>& right)
{
    return !right || left > *right;
}
template <class T, class U>
asc_stl_lib_api constexpr bool operator>=(const optional<T>& left, const U& right)
{
    return left && *left >= right;
}
template <class T, class U>
asc_stl_lib_api constexpr bool operator>=(const T& left, const optional<U>& right)
{
    return !right || left >= *right;
}

// Free-function swap: ADL and unqualified swap call sites resolve to this
// overload, which forwards to member swap. The restricted optional<T&>
// specialization has no swap member, so it uses ordinary wrapper exchange.
template <class T>
asc_stl_lib_api constexpr enable_if_t<!is_reference_v<T> && is_move_constructible_v<T> && is_swappable_v<T>, void> swap(
    optional<T>& left, optional<T>& right) noexcept(noexcept(left.swap(right)))
{
    left.swap(right);
}

asc_stl_lib_end_namespace

#endif  // asc_stl_lib_guard_std_detail_optional_optional_h
