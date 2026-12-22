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

#include <asc/std/memory>

#include <initializer_list>
#include <memory>

namespace {
struct failure {};
struct counted {
    static int live;
    static int allowed;
    static void acquire()
    {
        if (allowed-- == 0)
            throw failure{};
        ++live;
    }
    counted()
    {
        acquire();
    }
    counted(const counted&)
    {
        acquire();
    }
    counted(counted&&)
    {
        acquire();
    }
    ~counted()
    {
        --live;
    }
};
int counted::live = 0;
int counted::allowed = 4;

struct throwing_input {
    counted* value;

    counted& operator*() const
    {
        return *value;
    }
    throwing_input& operator++()
    {
        throw failure{};
    }
    bool operator!=(throwing_input other) const
    {
        return value != other.value;
    }
};

struct throwing_end {
    counted* value;
    bool advanced = false;
    explicit throwing_end(counted* first) : value(first)
    {}
    throwing_end(const throwing_end& other) : value(other.value), advanced(other.advanced)
    {
        if (advanced)
            throw failure{};
    }
    counted& operator*() const
    {
        return *value;
    }
    throwing_end& operator++()
    {
        ++value;
        advanced = true;
        return *this;
    }
};

struct copy_source {
    int value = 7;
    copy_source() = default;
    copy_source(std::initializer_list<copy_source>) : value(99)
    {}
};

template <class Construct>
bool rolled_back(Construct construct, counted* output)
{
    const int before = counted::live;
    for (int completed = 0; completed < 4; ++completed) {
        counted::allowed = completed;
        try {
            construct(output);
            return false;
        } catch (const failure&) {
            if (counted::live != before)
                return false;
        }
    }
    return true;
}
}  // namespace

int main()
{
    counted input[4]{};
    std::allocator<counted> a;
    counted* out = a.allocate(4);
    namespace s = asc::std;
    std::allocator<copy_source> copies;
    copy_source src;
    auto* dest = s::construct_at(copies.allocate(1), src);
    const bool copied = dest->value == src.value;
    s::destroy_at(dest);
    copies.deallocate(dest, 1);

    const throwing_input begin{input}, end{input + 4};
    const bool passed = copied && rolled_back([&](auto p) { s::uninitialized_copy(begin, end, p); }, out) &&
        rolled_back([&](auto p) { s::uninitialized_move(begin, end, p); }, out) &&
        rolled_back([&](auto p) { s::uninitialized_copy_n(begin, 4, p); }, out) &&
        rolled_back([&](auto p) { s::uninitialized_move_n(begin, 4, p); }, out) &&
        rolled_back([&](auto p) { s::uninitialized_move_n(throwing_end(input), 1, p); }, out) &&
        rolled_back([&](auto p) { s::uninitialized_copy(input, input + 4, p); }, out) &&
        rolled_back([&](auto p) { s::uninitialized_copy_n(input, 4, p); }, out) &&
        rolled_back([&](auto p) { s::uninitialized_move(input, input + 4, p); }, out) &&
        rolled_back([&](auto p) { s::uninitialized_move_n(input, 4, p); }, out) &&
        rolled_back([&](auto p) { s::uninitialized_fill(p, p + 4, input[0]); }, out) &&
        rolled_back([&](auto p) { s::uninitialized_fill_n(p, 4, input[0]); }, out) &&
        rolled_back([](auto p) { s::uninitialized_default_construct(p, p + 4); }, out) &&
        rolled_back([](auto p) { s::uninitialized_default_construct_n(p, 4); }, out) &&
        rolled_back([](auto p) { s::uninitialized_value_construct(p, p + 4); }, out) &&
        rolled_back([](auto p) { s::uninitialized_value_construct_n(p, 4); }, out);
    a.deallocate(out, 4);
    return passed ? 0 : 1;
}
