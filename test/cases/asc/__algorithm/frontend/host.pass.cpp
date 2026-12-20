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

#include <asc/__algorithm/byte_operations.h>
#include <asc/__algorithm/frontend.h>

int main()
{
    static_assert(asc::detail::parallel_range_count(0) == 0);
    static_assert(asc::detail::parallel_range_count(123) == 123);
    const auto empty = asc::detail::elementwise_launch_state(0);
    const auto full = asc::detail::elementwise_launch_state(static_cast<__SIZE_TYPE__>(-1));
    if (empty.threads != 1 || empty.blocks != 1 || full.threads != 256 || full.blocks != 65535)
        return 1;
    static_assert(__is_trivially_copyable(asc::device_policy));
    static_assert(__is_same(decltype(asc::copy_bytes(asc::stream_ref{}, nullptr, nullptr, 0)), asc::execution_status));
    static_assert(__is_same(decltype(asc::fill_bytes(asc::stream_ref{}, nullptr, 0, 0)), asc::execution_status));
    static_assert(asc::detail::natural_order_compare<asc::std::less<int>, int>::value);
    static_assert(asc::detail::natural_order_compare<asc::std::less<>, int>::value);
    static_assert(!asc::detail::natural_order_compare<asc::std::less<unsigned>, int>::value);
    static_assert(!asc::detail::natural_order_compare<asc::std::less<int>, unsigned>::value);
    return 0;
}
