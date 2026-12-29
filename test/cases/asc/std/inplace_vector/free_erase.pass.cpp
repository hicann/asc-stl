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
#include <type_traits>

namespace s = asc::std;

namespace {
struct item {
    int key;
    int* live;
    item(int value, int& count) noexcept : key(value), live(&count)
    {
        ++*live;
    }
    item(const item&) = delete;
    item& operator=(item&& other) noexcept
    {
        key = other.key;
        return *this;
    }
    ~item()
    {
        --*live;
    }
    bool operator==(int target) const noexcept
    {
        return key == target;
    }
};

struct decision {
    bool remove;
    explicit operator bool() const noexcept
    {
        return remove;
    }
    bool operator!() const = delete;
};

struct select_odd {
    int& calls;
    decision operator()(const item& current) noexcept
    {
        ++calls;
        return {current.key % 2 != 0};
    }
};

bool check_lifetimes()
{
    int live = 0;
    int calls = 0;
    {
        s::inplace_vector<item, 4> values;
        values.unchecked_emplace_back(2, live);
        values.unchecked_emplace_back(1, live);
        values.unchecked_emplace_back(4, live);
        values.unchecked_emplace_back(3, live);
        item* first = values.data();
        static_assert(noexcept(s::erase_if(values, select_odd{calls})));
        static_assert(noexcept(s::erase(values, 2)));
        if (s::erase_if(values, select_odd{calls}) != 2 || calls != 4 || values.size() != 2 || live != 2)
            return false;
        if (values.data() != first || first->key != 2 || values[1].key != 4)
            return false;
        if (s::erase(values, 2) != 1 || live != 1 || values.front().key != 4)
            return false;
    }
    return live == 0;
}

bool check_aliasing()
{
    s::inplace_vector<int, 4> values;
    values.unchecked_push_back(1);
    values.unchecked_push_back(2);
    values.unchecked_push_back(1);
    values.unchecked_push_back(3);
    // Moving the second element into slot zero changes the referenced comparison value.
    if (s::erase(values, values.front()) != 1 || values.size() != 3 || values[0] != 2 || values[1] != 1 ||
        values[2] != 3)
        return false;
    if (s::erase(values, {1}) != 1 || values.size() != 2)
        return false;
    return s::erase_if(values, [](int) { return true; }) == 2 && values.empty();
}

#if defined(__cpp_exceptions)
struct throwing_result {
    explicit operator bool() const
    {
        throw 1;
    }
};
struct key {
    friend bool operator==(int, key)
    {
        throw 2;
    }
};

bool check_exceptions()
{
    s::inplace_vector<int, 2> values;
    values.unchecked_push_back(1);
    auto test = [](const int&) noexcept { return throwing_result{}; };
    static_assert(!noexcept(s::erase_if(values, test)));
    static_assert(!noexcept(s::erase(values, key{})));
    try {
        s::erase_if(values, test);
        return false;
    } catch (int reason) {
        if (reason != 1)
            return false;
    }
    try {
        s::erase(values, key{});
        return false;
    } catch (int reason) {
        return reason == 2 && values.size() == 1 && values.front() == 1;
    }
}
#endif
}  // namespace

int main()
{
    if (!check_lifetimes() || !check_aliasing())
        return 1;
#if defined(__cpp_exceptions)
    if (!check_exceptions())
        return 2;
#endif
    return 0;
}
