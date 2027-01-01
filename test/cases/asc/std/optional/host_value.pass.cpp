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

#include <asc/std/optional>

#include <exception>
#include <memory>
#include <optional>
#include <type_traits>
#include <utility>

using maybe = asc::std::optional<int>;
using failure = asc::std::bad_optional_access;
static_assert(std::is_same_v<failure, std::bad_optional_access>);
static_assert(std::is_base_of_v<std::exception, failure>);
static_assert(std::is_same_v<decltype(std::declval<maybe&>().value()), int&>);
static_assert(std::is_same_v<decltype(std::declval<const maybe&>().value()), const int&>);
static_assert(std::is_same_v<decltype(std::declval<maybe&&>().value()), int&&>);
static_assert(std::is_same_v<decltype(std::declval<const maybe&&>().value()), const int&&>);
static_assert(!noexcept(std::declval<maybe&>().value()));
static_assert(maybe(7).value() == 7);

template <class T>
bool rejects_empty(T&& arg)
{
    try {
        (void)std::forward<T>(arg).value();
    } catch (const failure& error) {
        return error.what() != nullptr && !arg.has_value();
    }
    return false;
}

int main()
{
    maybe m(3);
    const auto& c = m;
    m.value() = 17;
    if (c.value() != 17 || &m.value() != &*c || std::move(c).value() != 17)
        return 1;
    asc::std::optional<std::unique_ptr<int>> owner(std::make_unique<int>(23));
    auto value = std::move(owner).value();
    if (!value || *value != 23 || !owner.has_value() || owner.value())
        return 2;
    m.reset();
    return !rejects_empty(m) || !rejects_empty(c) || !rejects_empty(std::move(m)) || !rejects_empty(std::move(c));
}
