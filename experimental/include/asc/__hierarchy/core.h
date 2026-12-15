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

#ifndef asc_stl_lib_experimental_hierarchy_core_h
#define asc_stl_lib_experimental_hierarchy_core_h

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

#if CANN_ASC_STL_DETAIL_SIMD_COMPILATION()
#include <c_api/asc_simd.h>
#endif

namespace asc {

#if CANN_ASC_STL_DETAIL_SIMD_COMPILATION()

CANN_ASC_STL_DEVICE inline unsigned int sub_block_count() noexcept
{
    return static_cast<unsigned>(asc_get_sub_block_num());
}

CANN_ASC_STL_DEVICE inline unsigned int sub_block_index() noexcept
{
    if ASC_IS_AIC {
        return 0;
    }
    return static_cast<unsigned>(asc_get_sub_block_id());
}

CANN_ASC_STL_DEVICE inline unsigned core_count() noexcept
{
    return static_cast<unsigned>(block_num);
}

CANN_ASC_STL_DEVICE inline unsigned core_index() noexcept
{
    return static_cast<unsigned>(block_idx);
}

#endif

}  // namespace asc

#endif  // asc_stl_lib_experimental_hierarchy_core_h
