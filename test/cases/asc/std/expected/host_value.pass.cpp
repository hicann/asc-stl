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

#include <asc/std/expected>

#include <exception>
#include <memory>
#include <type_traits>
#include <utility>

namespace a = asc::std;
using result = a::expected<int, short>;
using failure = a::bad_expected_access<short>;
using base_error = a::bad_expected_access<void>;
static_assert(std::is_base_of_v<std::exception, base_error> && std::is_base_of_v<base_error, failure>);
static_assert(std::is_same_v<decltype(std::declval<result&>().value()), int&>);
static_assert(std::is_same_v<decltype(std::declval<const result&>().value()), const int&>);
static_assert(std::is_same_v<decltype(std::declval<result&&>().value()), int&&>);
static_assert(std::is_same_v<decltype(std::declval<const result&&>().value()), const int&&>);
static_assert(std::is_same_v<decltype(std::declval<failure&>().error()), short&>);
static_assert(std::is_same_v<decltype(std::declval<const failure&>().error()), const short&>);
static_assert(std::is_same_v<decltype(std::declval<failure&&>().error()), short&&>);
static_assert(std::is_same_v<decltype(std::declval<const failure&&>().error()), const short&&>);
static_assert(!noexcept(std::declval<result&>().value()));
static_assert(noexcept(std::declval<failure&>().error()));
static_assert(!std::is_default_constructible_v<base_error>);
static_assert(!std::is_destructible_v<base_error>);
static_assert(!std::is_convertible_v<short, failure>);
static_assert(result(7).value() == 7);
static_assert(std::is_same_v<decltype(&failure::what), const char* (failure::*)() const noexcept>);

template <class T>
bool rejects_error(T&& arg)
{
    try {
        (void)std::forward<T>(arg).value();
    } catch (failure& e) {
        const base_error& base = e;
        if (base.what() == nullptr || e.error() != -7)
            return false;
        e.error() = 9;
        return !arg && arg.error() == -7;
    }
    return false;
}

struct payload {
    int code;
    explicit payload(int value) : code(value)
    {}
    payload(const payload&) = default;
    payload(payload&& from) noexcept : code(std::exchange(from.code, 0))
    {}
};

bool check_transfer()
{
    a::expected<int, payload> src(a::unexpect, 42);
    try {
        (void)std::move(src).value();
    } catch (const a::bad_expected_access<payload>& e) {
        return e.error().code == 42 && !src && src.error().code == 0;
    }
    return false;
}

struct copy_failure {
    copy_failure() = default;
    copy_failure(const copy_failure&)
    {
        throw 19;
    }
    copy_failure(copy_failure&&) noexcept = default;
};

bool check_copy_exception()
{
    const a::expected<int, copy_failure> failed(a::unexpect);
    try {
        (void)failed.value();
    } catch (int code) {
        return code == 19 && !failed.has_value();
    }
    return false;
}

bool check_base()
{
    try {
        (void)result(a::unexpect, short{11}).value();
    } catch (const base_error& e) {
        return e.what() != nullptr;
    }
    return false;
}

// The exception owns a distinct payload, even after the expected object dies.
struct tracked_error {
    inline static int instances = 0;
    int code;
    explicit tracked_error(int value) : code(value)
    {
        ++instances;
    }
    tracked_error(const tracked_error& from) : tracked_error(from.code)
    {}
    tracked_error(tracked_error& from) : tracked_error(-from.code)
    {}
    tracked_error(tracked_error&& from) noexcept : tracked_error(std::exchange(from.code, 0))
    {}
    tracked_error(const tracked_error&& from) : tracked_error(from.code + 1)
    {}
    ~tracked_error()
    {
        --instances;
    }
};

bool check_lifetime(bool const_rvalue)
{
    try {
        a::expected<int, tracked_error> src(a::unexpect, 23);
        if (const_rvalue)
            (void)std::move(std::as_const(src)).value();
        else
            (void)src.value();
        return false;
    } catch (const a::bad_expected_access<tracked_error>& e) {
        if (tracked_error::instances != 1 || e.error().code != (const_rvalue ? 24 : 23))
            return false;
    }
    return tracked_error::instances == 0;
}

int main()
{
    result ok(2);
    const auto& view = ok;
    ok.value() = 13;
    if (view.value() != 13 || &ok.value() != &*view || std::move(view).value() != 13)
        return 1;
    a::expected<std::unique_ptr<int>, int> owner(std::make_unique<int>(3));
    auto value = std::move(owner).value();
    if (!value || *value != 3 || !owner || owner.value())
        return 2;
    result bad(a::unexpect, short{-7});
    const auto& c = bad;
    if (!rejects_error(bad) || !rejects_error(c) || !rejects_error(std::move(bad)) || !rejects_error(std::move(c)))
        return 3;
    if (!check_lifetime(false) || !check_lifetime(true))
        return 4;
    return !check_transfer() || !check_base() || !check_copy_exception();
}
