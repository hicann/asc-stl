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

#ifndef asc_stl_lib_experimental_memory_ordering_h
#define asc_stl_lib_experimental_memory_ordering_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__memory/storage_ref.h>
#include <asc/std/type_traits>
#if asc_stl_lib_detail_simd_compilation()
#include <c_api/asc_simd.h>
#if defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510 && __has_include(<tensor_api/arch/sync/data_barrier.h>)
#include <tensor_api/arch/sync/data_barrier.h>
#define asc_stl_lib_experimental_detail_te_data_barrier 1
#endif
#if defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510 && \
    __has_include(<tensor_api/experimental/arch/vector/control/register_sync.h>)
#include <tensor_api/experimental/arch/vector/control/register_sync.h>
#define asc_stl_lib_experimental_detail_te_vector_barrier 1
#endif
#endif

namespace asc {

#if asc_stl_lib_detail_simd_compilation()

template <memory_space Space,
    asc::std::enable_if_t<Space == memory_space::global || Space == memory_space::unified_buffer, int> = 0>
__aicore__ inline void wait_memory() noexcept
{
    constexpr auto scope = Space == memory_space::global ? mem_dsb_t::DSB_DDR : mem_dsb_t::DSB_UB;
#if defined(asc_stl_lib_experimental_detail_te_data_barrier)
    te::sync_data_barrier(scope);
#else
    asc_sync_data_barrier(scope);
#endif
}

#endif

#if asc_stl_lib_detail_simd_compilation() && defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510

template <class Dependency>
__simd_callee__ inline void vector_memory_barrier(Dependency kind) noexcept
{
#if defined(asc_stl_lib_experimental_detail_te_vector_barrier)
    if constexpr (asc::std::is_same_v<Dependency, asc::std::remove_cv_t<decltype(VST_VLD)>>) {
        using te::experimental::mem_type;
        te::experimental::mem_bar<mem_type::vec_store, mem_type::vec_load>();
    } else
#endif
    {
        asc_mem_bar(kind);
    }
}

#endif
}  // namespace asc

#undef asc_stl_lib_experimental_detail_te_vector_barrier
#undef asc_stl_lib_experimental_detail_te_data_barrier
#endif  // asc_stl_lib_experimental_memory_ordering_h
