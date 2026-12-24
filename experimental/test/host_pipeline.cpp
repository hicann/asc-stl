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

#include <asc/pipeline>
#include <asc/__semaphore/timeout.h>
#include <asc/std/chrono>
#include <limits>
#include <type_traits>

using State = asc::pipeline_shared_state<asc::thread_scope_block, 2>;
using Size = asc::std::size_t;
using Aligned = asc::aligned_size_t<16>;
static_assert(std::is_same_v<asc::thread_scope, asc::memory_scope>);
static_assert(asc::thread_scope_block == asc::memory_scope::block);
static_assert(static_cast<unsigned>(asc::thread_scope_thread) == 2);
static_assert(!std::is_default_constructible_v<State>);
static_assert(std::is_standard_layout_v<State>);
static_assert(sizeof(State) >= 5 * sizeof(unsigned));
static_assert(sizeof(asc::pipeline_shared_state<asc::thread_scope_block, 255>) > sizeof(State));
static_assert(!std::is_copy_constructible_v<State> && !std::is_move_constructible_v<State>);
static_assert(!std::is_copy_assignable_v<State> && !std::is_move_assignable_v<State>);
static_assert(asc::none == 0 && asc::async == 1);
static_assert(Aligned::align == 16 && Aligned{32}.value == 32 && Size(Aligned{0}) == 0);
static_assert(std::is_same_v<decltype(Aligned::value), Size>);
static_assert(!std::is_convertible_v<Size, Aligned> && std::is_convertible_v<Aligned, Size>);

#if asc_stl_lib_detail_assertions_enabled
template <Size N, Size = Aligned{N}.value>
constexpr bool valid_aligned_bytes(int)
{
    return true;
}
template <Size>
constexpr bool valid_aligned_bytes(...)
{
    return false;
}
static_assert(valid_aligned_bytes<0>(0) && valid_aligned_bytes<32>(0) && !valid_aligned_bytes<15>(0));
#endif

namespace chrono = asc::std::chrono;
static_assert(asc::detail::semaphore_ticks<3>(chrono::milliseconds(-1)) == 0);
static_assert(asc::detail::semaphore_ticks<3>(chrono::milliseconds(500)) == 2);
static_assert(
    asc::detail::semaphore_ticks<3>(chrono::seconds::max()) == std::numeric_limits<asc::std::uint64_t>::max() / 2);

int main()
{
    return 0;
}
