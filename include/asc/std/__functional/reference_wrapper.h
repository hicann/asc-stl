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

#ifndef asc_stl_lib_guard_std_detail_functional_reference_wrapper_h
#define asc_stl_lib_guard_std_detail_functional_reference_wrapper_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__functional/invoke.h>
#include <asc/std/__functional/weak_result_type.h>
#include <asc/std/__fwd/reference_wrapper.h>
#include <asc/std/__memory/addressof.h>
#include <asc/std/__type_traits/enable_if.h>
#include <asc/std/__type_traits/is_same.h>
#include <asc/std/__type_traits/remove_cvref.h>
#include <asc/std/__utility/declval.h>
#include <asc/std/__utility/forward.h>

asc_stl_lib_begin_namespace

template <class T>
class reference_wrapper : public __weak_result_type<T> {
    static asc_stl_lib_api constexpr T& __accept(T& value) noexcept
    {
        return value;
    }
    static asc_stl_lib_api void __accept(T&&) = delete;

public:
    using type = T;

    template <class U, class = enable_if_t<!is_same_v<remove_cvref_t<U>, reference_wrapper>>,
        class = decltype(__accept(::asc::std::declval<U>()))>
    asc_stl_lib_api constexpr reference_wrapper(U&& value) noexcept(
        noexcept(reference_wrapper::__accept(::asc::std::forward<U>(value))))
        : pointer_(::asc::std::addressof(__accept(::asc::std::forward<U>(value))))
    {}

    asc_stl_lib_api constexpr operator T&() const noexcept
    {
        return *pointer_;
    }

    asc_stl_lib_api constexpr T& get() const noexcept
    {
        return *pointer_;
    }

    template <class... Args>
    asc_stl_lib_api constexpr invoke_result_t<T&, Args...> operator()(Args&&... args) const
        noexcept(is_nothrow_invocable_v<T&, Args...>)
    {
        return ::asc::std::invoke(get(),          // NOLINT(build/include_what_you_use)
            ::asc::std::forward<Args>(args)...);  // NOLINT(build/include_what_you_use)
    }

private:
    T* pointer_;
};

template <class T>
reference_wrapper(T&) -> reference_wrapper<T>;

template <class T>
asc_stl_lib_api constexpr reference_wrapper<T> ref(T& value) noexcept
{
    return reference_wrapper<T>(value);
}
template <class T>
void ref(const T&&) = delete;
template <class T>
asc_stl_lib_api constexpr reference_wrapper<T> ref(reference_wrapper<T> value) noexcept
{
    return value;
}

template <class T>
asc_stl_lib_api constexpr reference_wrapper<const T> cref(const T& value) noexcept
{
    return reference_wrapper<const T>(value);
}
template <class T>
void cref(const T&&) = delete;
template <class T>
asc_stl_lib_api constexpr reference_wrapper<const T> cref(reference_wrapper<T> value) noexcept
{
    return reference_wrapper<const T>(value.get());
}

asc_stl_lib_end_namespace

#endif  // asc_stl_lib_guard_std_detail_functional_reference_wrapper_h
