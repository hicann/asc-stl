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

#include <asc/latch>
#include <asc/std/cstddef>
#include <type_traits>

template <asc::memory_scope Scope>
void check_latch()
{
    using gate_type = asc::latch<Scope>;
    static_assert(gate_type::max() == 2147483647);
    static_assert(noexcept(gate_type::max()));
    static_assert(std::is_same_v<decltype(gate_type::max()), asc::std::ptrdiff_t>);
    static_assert(!std::is_constructible_v<gate_type, asc::std::ptrdiff_t>);
    static_assert(!std::is_default_constructible_v<gate_type>);
    static_assert(!std::is_copy_constructible_v<gate_type> && !std::is_copy_assignable_v<gate_type>);
    static_assert(!std::is_move_constructible_v<gate_type> && !std::is_move_assignable_v<gate_type>);
    static_assert(std::is_trivially_destructible_v<gate_type>);
}

int main()
{
    check_latch<asc::memory_scope::block>();
    check_latch<asc::memory_scope::device>();
    return 0;
}
