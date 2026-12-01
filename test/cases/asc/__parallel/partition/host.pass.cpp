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

#include <asc/__algorithm/frontend.h>

namespace {
struct item {
    int id{};
    item() = default;
    item(item&&) = default;
    item& operator=(item&&) = default;
};
static_assert(__is_trivially_copyable(item));

struct select_by_id {
    unsigned mask;
    int* visits;
    bool operator()(const item& value) const
    {
        ++visits[value.id];
        return (mask & (1U << value.id)) != 0;
    }
};

bool check_stable_partition(int count, unsigned mask, bool buffered)
{
    item input[6]{};
    item scratch[6]{};
    int visits[6]{};
    for (int index = 0; index < count; ++index)
        input[index].id = index;
    __SIZE_TYPE__ selected = 99;
    asc::detail::stable_partition_operation<item*, select_by_id>{
        input, input + count, &selected, {mask, visits}, buffered ? scratch : nullptr}();

    int position = 0;
    for (int group = 1; group >= 0; --group) {
        for (int index = 0; index < count; ++index) {
            const bool matches = (mask & (1U << index)) != 0;
            if (visits[index] != 1)
                return false;
            if (matches == (group != 0) && input[position++].id != index)
                return false;
        }
        if (group == 1 && selected != static_cast<__SIZE_TYPE__>(position))
            return false;
    }
    return true;
}
}  // namespace

int main()
{
    static_assert(__is_trivially_copyable(asc::device_policy));
    for (int count = 0; count <= 6; ++count) {
        for (unsigned mask = 0; mask < (1U << count); ++mask) {
            if (!check_stable_partition(count, mask, true) || !check_stable_partition(count, mask, false))
                return 1;
        }
    }
    return 0;
}
