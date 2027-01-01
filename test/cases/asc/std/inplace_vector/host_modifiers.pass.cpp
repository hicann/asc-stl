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

#include <asc/std/inplace_vector>

#include <cstddef>
#include <iterator>
#include <limits>
#include <memory>
#include <new>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace {

template <class T, std::size_t N>
using fixed = asc::std::inplace_vector<T, N>;

using vector = fixed<int, 4>;
static_assert(std::is_same_v<decltype(std::declval<vector&>().at(0)), int&>);
static_assert(std::is_same_v<decltype(std::declval<const vector&>().at(0)), const int&>);
static_assert(std::is_same_v<decltype(std::declval<vector&>().emplace_back(1)), int&>);
static_assert(std::is_same_v<decltype(std::declval<vector&>().push_back(1)), int&>);
static_assert(std::is_same_v<decltype(vector::reserve(4)), void>);
static_assert(!noexcept(vector::reserve(5)));

template <class Error, class Operation>
bool throws(Operation operation)
{
    try {
        operation();
    } catch (const Error&) {
        return true;
    }
    return false;
}

bool access_and_growth()
{
    vector values;
    const auto& read = values;
    int* const origin = values.data();
    if (!throws<std::out_of_range>([&] { (void)values.at(0); }))
        return false;
    vector::reserve(4);
    const int initial = 9;
    if (&values.push_back(initial) != origin || &values.emplace_back(8) != origin + 1)
        return false;
    values.at(0) = 17;
    if (read.at(0) != 17 || &read.at(1) != origin + 1 || !throws<std::out_of_range>([&] { (void)read.at(2); }))
        return false;
    values.resize(4, values[0]);
    values.reserve(0);
    if (values.size() != 4 || values[2] != 17 || values[3] != 17 || values.data() != origin)
        return false;
    values.resize(1);
    values.resize(3);
    if (values.at(0) != 17 || values[1] != 0 || values[2] != 0)
        return false;
    values.resize(0);
    return values.empty() && values.data() == origin && values.capacity() == 4;
}

bool capacity_errors()
{
    vector v;
    v.resize(4, 11);
    const auto huge = std::numeric_limits<std::size_t>::max();
    if (!throws<std::bad_alloc>([&] { v.push_back(v.front()); }) ||
        !throws<std::bad_alloc>([&] { v.emplace_back(2); }) ||
        !throws<std::bad_alloc>([&] { v.insert(v.end(), 12); }) ||
        !throws<std::bad_alloc>([&] { v.insert(v.begin(), huge, 2); }) ||
        !throws<std::bad_alloc>([&] { v.reserve(huge); }) || !throws<std::bad_alloc>([&] { v.resize(huge); }) ||
        !throws<std::bad_alloc>([&] { v.resize(5, 1); }) || !throws<std::out_of_range>([&] { (void)v.at(huge); }))
        return false;
    if (v.try_push_back(1) || v.size() != 4 || v.insert(v.begin(), 0, 8) != v.begin())
        return false;
    for (int n : v)
        if (n != 11)
            return false;
    fixed<int, 0> zero;
    zero.reserve(0);
    zero.resize(0);
    zero.resize(0, 3);
    return zero.insert(zero.begin(), {}) == zero.end() && zero.insert(zero.end(), 0, 4) == zero.begin() &&
        throws<std::out_of_range>([&] { (void)zero.at(0); }) && throws<std::bad_alloc>([&] { zero.push_back(1); }) &&
        throws<std::bad_alloc>([&] { zero.emplace_back(); }) && throws<std::bad_alloc>([&] { zero.reserve(1); }) &&
        throws<std::bad_alloc>([&] { zero.insert(zero.begin(), {1}); }) &&
        throws<std::bad_alloc>([&] { zero.resize(1); }) && zero.empty();
}

bool insertion_order()
{
    fixed<int, 12> v;
    if (v.insert(v.begin(), {1, 4}) != v.begin())
        return false;
    const int source[] = {2, 3};
    if (v.insert(v.begin() + 1, source, source + 2) != v.begin() + 1)
        return false;
    if (v.insert(v.cbegin(), v.back()) != v.begin() || v.insert(v.end(), 9) != v.begin() + 5)
        return false;
    if (v.insert(v.begin() + 1, 2, v[3]) != v.begin() + 1)
        return false;
    std::istringstream stream("5 6");
    using input = std::istream_iterator<int>;
    if (v.insert(v.cend() - 1, input(stream), input()) != v.begin() + 7)
        return false;
    const int expected[] = {4, 3, 3, 1, 2, 3, 4, 5, 6, 9};
    if (v.size() != std::size(expected) || v.insert(v.begin() + 3, source, source) != v.begin() + 3)
        return false;
    std::istringstream too_many("7 8 9");
    if (!throws<std::bad_alloc>([&] { v.insert(v.begin() + 2, input(too_many), input()); }) ||
        v.size() != std::size(expected))
        return false;
    for (std::size_t i = 0; i < v.size(); ++i)
        if (v[i] != expected[i])
            return false;
    return true;
}

bool move_only()
{
    fixed<std::unique_ptr<int>, 3> v;
    auto two = std::make_unique<int>(2);
    v.push_back(std::move(two));
    auto head = v.insert(v.begin(), std::make_unique<int>(1));
    if (two || head != v.begin() || **head != 1 || *v[1] != 2)
        return false;
    v.emplace_back(std::make_unique<int>(3));
    auto extra = std::make_unique<int>(4);
    return throws<std::bad_alloc>([&] { v.insert(v.begin(), std::move(extra)); }) && extra && *extra == 4 &&
        *v.back() == 3;
}

struct failure {};

struct tracked {
    inline static int live = 0;
    inline static int remaining = -1;
    int value;

    explicit tracked(int n = 0) : value(n)
    {
        if (remaining == 0)
            throw failure{};
        if (remaining > 0)
            --remaining;
        ++live;
    }
    tracked(const tracked& other) : tracked(other.value)
    {}
    tracked(tracked&& other) noexcept : value(other.value)
    {
        ++live;
    }
    tracked& operator=(tracked&&) = default;
    ~tracked()
    {
        --live;
    }
};

bool rollback()
{
    fixed<tracked, 5> v;
    v.emplace_back(31);
    v.emplace_back(42);
    auto intact = [&] { return tracked::live == 2 && v.size() == 2 && v[0].value == 31 && v[1].value == 42; };
    tracked::remaining = 0;
    if (!throws<failure>([&] { v.emplace_back(99); }) || !throws<failure>([&] { v.push_back(v[1]); }) || !intact())
        return false;
    tracked::remaining = 1;
    if (!throws<failure>([&] { v.resize(5); }) || !intact())
        return false;
    tracked::remaining = 1;
    if (!throws<failure>([&] { v.resize(5, v[1]); }) || !intact())
        return false;
    tracked::remaining = 1;
    if (!throws<failure>([&] { v.insert(v.cbegin(), 3, v[1]); }) || !intact())
        return false;
    tracked::remaining = -1;
    v.resize(5, v[0]);
    v.resize(2);
    return intact();
}

// A single-pass iterator can fail after some tail elements have been constructed.
struct input_cursor {
    using iterator_category = std::input_iterator_tag;
    using value_type = int;
    using difference_type = std::ptrdiff_t;
    using reference = int;
    using pointer = void;
    int current;

    int operator*() const
    {
        return current;
    }
    input_cursor& operator++()
    {
        if (++current == 3)
            throw failure{};
        return *this;
    }
    input_cursor operator++(int)
    {
        auto previous = *this;
        ++*this;
        return previous;
    }
    bool operator==(input_cursor other) const
    {
        return current == other.current;
    }
    bool operator!=(input_cursor other) const
    {
        return !(*this == other);
    }
};

bool input_rollback()
{
    fixed<tracked, 5> v;
    v.emplace_back(11);
    v.emplace_back(23);
    const auto origin = v.data();
    if (!throws<failure>([&] { v.insert(v.cbegin() + 1, input_cursor{1}, input_cursor{5}); }))
        return false;
    return v.data() == origin && v.size() == 2 && v[0].value == 11 && v[1].value == 23 && tracked::live == 2;
}

struct move_key {
    int value;
    explicit move_key(int i) : value(i)
    {}
    move_key(move_key&&) = default;
    move_key& operator=(move_key&&) = default;
    friend void swap(move_key&, move_key&) = delete;
};

bool movable_input()
{
    fixed<move_key, 5> v;
    v.emplace_back(1);
    v.emplace_back(4);
    move_key source[] = {move_key(2), move_key(3)};
    const auto first = v.insert(v.cbegin() + 1, std::make_move_iterator(source), std::make_move_iterator(source + 2));
    return first == v.begin() + 1 && v[0].value == 1 && v[1].value == 2 && v[2].value == 3 && v[3].value == 4;
}

struct multipass_cursor {
    using iterator_category = std::forward_iterator_tag;
    using iterator_concept = std::input_iterator_tag;
    using value_type = int;
    using difference_type = std::ptrdiff_t;
    using pointer = const int*;
    using reference = const int&;
    pointer current = nullptr;

    reference operator*() const
    {
        return *current;
    }
    multipass_cursor& operator++()
    {
        ++current;
        return *this;
    }
    multipass_cursor operator++(int)
    {
        auto previous = *this;
        ++*this;
        return previous;
    }
    bool operator==(multipass_cursor other) const
    {
        return current == other.current;
    }
    bool operator!=(multipass_cursor other) const
    {
        return !(*this == other);
    }
};

bool forward_capacity()
{
    fixed<tracked, 2> v;
    v.emplace_back(1);
    const int extra[] = {2, 3};
    tracked::remaining = 0;
    // A known oversized source is rejected before constructing its first element.
    const auto refused = throws<std::bad_alloc>([&] { v.insert(v.begin(), extra, extra + 2); });
    const auto multipass_refused =
        throws<std::bad_alloc>([&] { v.insert(v.begin(), multipass_cursor{extra}, multipass_cursor{extra + 2}); });
    tracked::remaining = -1;
    return refused && multipass_refused && v.size() == 1 && v.front().value == 1 && tracked::live == 1;
}

bool zero_storage()
{
    fixed<move_key, 0> empty;
    empty.resize(0);
    const move_key key(1);
    empty.resize(0, key);
    return empty.insert(empty.end(), 0, key) == empty.end() && empty.insert(empty.end(), &key, &key) == empty.end() &&
        throws<std::bad_alloc>([&] { empty.emplace_back(9); }) && empty.empty();
}

}  // namespace

int main()
{
    if (!access_and_growth())
        return 1;
    if (!capacity_errors())
        return 2;
    if (!insertion_order())
        return 3;
    if (!move_only())
        return 4;
    if (!rollback() || tracked::live != 0)
        return 5;
    if (!input_rollback() || tracked::live != 0 || !movable_input())
        return 6;
    if (!forward_capacity() || tracked::live != 0 || !zero_storage())
        return 7;
    return 0;
}
