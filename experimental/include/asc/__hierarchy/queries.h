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

#ifndef asc_stl_lib_experimental_hierarchy_queries_h
#define asc_stl_lib_experimental_hierarchy_queries_h

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#include "dimensions.h"
#include <asc/std/cstdint>
#if CANN_ASC_STL_DETAIL_DEVICE_COMPILATION()
#include <simt_api/asc_simt.h>
#if CANN_ASC_STL_DETAIL_SIMT_COMPILATION()
#define asc_stl_lib_experimental_hierarchy_simt CANN_ASC_STL_SIMT_DEVICE
#else
#define asc_stl_lib_experimental_hierarchy_simt __simt_callee__
#endif
#endif

namespace asc {

#if CANN_ASC_STL_DETAIL_DEVICE_COMPILATION()

asc_stl_lib_experimental_hierarchy_simt inline index3d thread_index_3d() noexcept
{
    return {threadIdx.x, threadIdx.y, threadIdx.z};
}

asc_stl_lib_experimental_hierarchy_simt inline index3d block_index_3d() noexcept
{
    return {blockIdx.x, blockIdx.y, blockIdx.z};
}

asc_stl_lib_experimental_hierarchy_simt inline extent3d block_extents() noexcept
{
    return {blockDim.x, blockDim.y, blockDim.z};
}

asc_stl_lib_experimental_hierarchy_simt inline extent3d grid_extents() noexcept
{
    return {gridDim.x, gridDim.y, gridDim.z};
}

asc_stl_lib_experimental_hierarchy_simt inline unsigned long long thread_index() noexcept
{
    return (static_cast<unsigned long long>(threadIdx.z) * blockDim.y + threadIdx.y) * blockDim.x + threadIdx.x;
}

asc_stl_lib_experimental_hierarchy_simt inline unsigned long long block_index() noexcept
{
    return (static_cast<unsigned long long>(blockIdx.z) * gridDim.y + blockIdx.y) * gridDim.x + blockIdx.x;
}

asc_stl_lib_experimental_hierarchy_simt inline unsigned long long thread_count() noexcept
{
    return static_cast<unsigned long long>(blockDim.x) * blockDim.y * blockDim.z;
}

asc_stl_lib_experimental_hierarchy_simt inline unsigned long long block_count() noexcept
{
    return static_cast<unsigned long long>(gridDim.x) * gridDim.y * gridDim.z;
}

asc_stl_lib_experimental_hierarchy_simt inline asc::std::uint64_t grid_thread_count() noexcept
{
    return block_count() * thread_count();
}

asc_stl_lib_experimental_hierarchy_simt inline asc::std::uint64_t grid_thread_rank() noexcept
{
    return block_index() * thread_count() + thread_index();
}

asc_stl_lib_experimental_hierarchy_simt inline unsigned int lane_id() noexcept
{
    return static_cast<unsigned>(thread_index() % warp_size);
}

asc_stl_lib_experimental_hierarchy_simt inline unsigned int warp_index() noexcept
{
    return static_cast<unsigned>(thread_index() / warp_size);
}

asc_stl_lib_experimental_hierarchy_simt inline unsigned int warp_count() noexcept
{
    return static_cast<unsigned>((thread_count() + warp_size - 1) / warp_size);
}

template <class Group>
asc_stl_lib_experimental_hierarchy_simt inline unsigned subgroup_count(const Group& group) noexcept
{
    return static_cast<unsigned>(group.meta_group_size());
}

template <class Group>
asc_stl_lib_experimental_hierarchy_simt inline unsigned subgroup_index(const Group& group) noexcept
{
    return static_cast<unsigned>(group.meta_group_rank());
}

#undef asc_stl_lib_experimental_hierarchy_simt

#endif

}  // namespace asc

#endif  // asc_stl_lib_experimental_hierarchy_queries_h
