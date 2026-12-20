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
#include <asc/argument>
#include <asc/hierarchy>
#include <asc/iterator>
#include <asc/mdspan>
#include <asc/memory>
#include <asc/std/ranges>
#include <asc/tensor_copy>
#include <asc/warp>
#include <asc/work_queue>

#include <cstring>
#include <limits>

#include "support/b011_semantics.h"

static_assert(asc::aligned_size(std::numeric_limits<int>::max(), 1) == std::numeric_limits<int>::max());
static_assert(asc::aligned_size(std::numeric_limits<unsigned>::max(), 3u) == std::numeric_limits<unsigned>::max());
static_assert(asc::aligned_size(11, 7) == 14 && asc::aligned_size(11, 0) == 11);
static_assert(asc::is_aligned(std::numeric_limits<int>::min(), -1));
static_assert(!asc::is_aligned(0, 0));

constexpr bool check_views()
{
    int data[2] = {1, 2};
    const asc::gm_span<int> gm(data, 2);
    const asc::ub_span<int> ub(data, 2);
    return gm[1] == 2 && ub[0] == 1 && gm.size_bytes() == sizeof(data) && ub.size_bytes() == sizeof(data) &&
        gm.subspan(2, 0).empty() && ub.last(3).empty() && gm.first(3).empty() && ub.subspan(1, 2).empty();
}
static_assert(check_views());

static int check_runtime_precondition(const char* name)
{
    const auto limit = (std::numeric_limits<__UINT64_TYPE__>::max)();
    asc::work_cursor cursor(limit - 1, limit, 2);
    asc::work_chunk<__UINT64_TYPE__> chunk;
    if (std::strcmp(name, "extent") == 0)
        return asc::extent3d(~0U, ~0U, 2).count() == 0;
    if (std::strcmp(name, "shift") == 0)
        return (asc::lane_mask(1u) << 32).value();
    if (std::strcmp(name, "bounds") == 0)
        return asc::args::bounds(3, 2).upper();
    if (std::strcmp(name, "queue") == 0)
        return asc::work_queue_ref<__UINT32_TYPE__>(cursor).end_value() == 0;
    if (std::strcmp(name, "claim") == 0)
        return asc::acquire_work(asc::work_queue_ref<__UINT64_TYPE__>(cursor), chunk);
    if (std::strcmp(name, "iterator") == 0)
        return asc::strided_iterator<int*>{}.base() == nullptr;
    if (std::strcmp(name, "distance") == 0)
        return asc::detail::parallel_range_count(-1) == 0;
    return 2;
}

static int check_precondition(const char* name)
{
    volatile int maximum = (std::numeric_limits<int>::max)();
    int data[3] = {1, 2, 3};
    const asc::gm_span<int> gm(data, 2);
    const asc::ub_span<int> ub(data, 2);
    using extents = asc::std::extents<int, 2>;
    using layout = asc::layout_stride_relaxed::mapping<extents, asc::steps<1, int>, int>;
    const layout mapping(extents{}, asc::steps<1, int>(1), maximum);

    if (std::strcmp(name, "valid") == 0)
        return gm[0] == 1 && ub[1] == 2 && gm.first(3).empty() && ub.last(3).empty() &&
                asc::aligned_size(maximum, 1) == maximum && mapping(0) == maximum ?
            0 :
            1;
    if (!CANN_ASC_STL_DETAIL_ASSERTIONS_ENABLED)
        return 2;
    if (std::strcmp(name, "alignment") == 0)
        return asc::aligned_size(maximum, 2);
    if (std::strcmp(name, "negative") == 0)
        return asc::aligned_size(-1, 1);
    if (std::strcmp(name, "gm") == 0)
        return gm[2];
    if (std::strcmp(name, "ub") == 0)
        return ub[2];
    if (std::strcmp(name, "bytes") == 0)
        return asc::gm_span<int>(data, static_cast<__SIZE_TYPE__>(-1)).size_bytes() == 0;
    if (std::strcmp(name, "dimension") == 0) {
        asc::tensor_copy_descriptor<1> d;
        d.set_dimension(1, 2, 1, 1, 0, 0);
        return 0;
    }
    if (std::strcmp(name, "coordinate") == 0)
        return mapping(2);
    if (std::strcmp(name, "wide_coordinate") == 0)
        return mapping(1ULL << 32);
    if (std::strcmp(name, "offset") == 0)
        return mapping(1);
    if (std::strcmp(name, "stride") == 0)
        return mapping.stride(1);
    return check_runtime_precondition(name);
}

int main(int argc, char** argv)
{
    if (argc == 2)
        return check_precondition(argv[1]);
    return asc_stl_b011_test::evaluate_runtime();
}
