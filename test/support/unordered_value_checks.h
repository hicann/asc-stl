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

#ifndef asc_stl_lib_guard_test_support_unordered_value_checks_h
#define asc_stl_lib_guard_test_support_unordered_value_checks_h

#include <asc/__config>

namespace asc_stl_test {

// The arena-backed tables live in the calling SIMT thread. Keep all
// observations inline so BiSheng does not pass local table addresses out of line.

template <class Table>
CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_force_inline int check_empty_table(Table& a)
{
    const Table& observed = a;
    if (observed.bucket_count() == 0 || observed.size() != 0)
        return 13;
    if (!a.empty() || a.begin() != a.end() || a.count(9) || a.find(9) != a.end())
        return 1;
    return 0;
}

template <class Table, class Key>
CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_force_inline int check_table_members(Table& a, Key key_of)
{
    if (a.bucket_count() < a.size())
        return 4;
    unsigned visited = 0;
    unsigned members = 0;
    for (auto it = a.begin(); it != a.end(); ++it) {
        const int key = key_of(it);
        if (key < 0 || key >= 19 || (members & (1u << key)))
            return 6;
        members |= 1u << key;
        ++visited;
    }
    if (visited != a.size() || members != (1u << 19) - 1 || a.find(23) != a.end())
        return 7;
    return 0;
}

template <class Table>
CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_force_inline int check_table_clear(Table& target, int seed)
{
    const auto buckets = target.bucket_count();
    target.clear();
    target.clear();
    if (target.bucket_count() != buckets || target.count(seed) != 0)
        return 15;
    if (!target.empty() || target.begin() != target.end() || target.find(7) != target.end())
        return 11;
    return 0;
}

template <class Table, class Inserted>
CANN_ASC_STL_HOST_SIMT_API asc_stl_lib_detail_force_inline int check_reinserted(Table& target, Inserted& fresh)
{
    typename Table::iterator current = target.begin();
    if (!fresh.second || current != fresh.first || ++current != target.end() || target.size() != 1)
        return 16;
    return 0;
}

}  // namespace asc_stl_test

#endif  // asc_stl_lib_guard_test_support_unordered_value_checks_h
