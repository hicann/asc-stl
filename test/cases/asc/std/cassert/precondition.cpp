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

#ifdef asc_stl_lib_test_span_first
#include <asc/std/span>
#include <asc/std/numeric>
#else
#include <asc/std/numeric>
#include <asc/std/span>
#endif
#include <asc/std/cassert>
#include <asc/std/mdspan>
#include <asc/std/latch>
#include <asc/std/__algorithm/comp_ref_type.h>

constexpr bool extent_overflow()
{
    using asc::std::__mdspan_detail::__mul_overflow;
    long long product = 0;
    const auto limit = (asc::std::numeric_limits<long long>::max)();
    return !__mul_overflow(limit, 1LL, &product) && product == limit && __mul_overflow(limit, 2LL, &product) &&
        __mul_overflow(1LL << 32, 1LL << 32, &product) && !__mul_overflow(0LL, limit, &product) && product == 0;
}
static_assert(extent_overflow());

using E = asc::std::dextents<int, 3>;
constexpr E empty(65536, 65536, 0);
static_assert(asc::std::layout_right::mapping<E>(empty).required_span_size() == 0);
static_assert(asc::std::layout_left::mapping<E>(empty).required_span_size() == 0);

using Line = asc::std::dextents<int, 1>;
static_assert(asc::std::layout_stride::mapping<Line>(Line(char{3}), asc::std::array<int, 1>{2})(char{1}) == 2);
using Large = asc::std::dextents<int, 4>;
static_assert(asc::std::layout_right::mapping<Large>(Large(2, 0, 65536, 65536)).stride(0) == 0);
static_assert(asc::std::layout_left::mapping<Large>(Large(65536, 65536, 0, 2)).stride(3) == 0);
using Empty = asc::std::extents<int, 0, 0, 65536, 65536>;
static_assert(asc::std::layout_stride::mapping<Empty>{}.stride(0) == 0);
static_assert(asc::std::layout_stride::mapping<Empty>{}.stride(2) == 65536);

constexpr int lowest = (asc::std::numeric_limits<int>::min)();
static_assert(asc::std::gcd(lowest, 0LL) == -static_cast<long long>(lowest));
static_assert(asc::std::lcm(0LL, lowest) == 0);
static_assert(asc::std::gcd(lowest, 0u) == 0u - static_cast<unsigned>(lowest));

bool check_slice_strides()
{
    namespace st = asc::std;
    int data[] = {0, 1, 2, 3, 4, 5};
    using Rows = st::extents<int, 2, 3>;
    using Columns = st::extents<int, 3, 2>;
    const st::strided_slice<int, int, int> every_other{0, 3, 2};
    const auto right = st::submdspan(st::mdspan<int, Rows>(data), st::full_extent, every_other);
    const auto left = st::submdspan(st::mdspan<int, Columns, st::layout_left>(data), every_other, st::full_extent);
    const st::layout_stride::mapping<Rows> map(Rows{}, st::array<int, 2>{3, 1});
    const auto stepped =
        st::submdspan(st::mdspan<int, Rows, st::layout_stride>(data, map), st::full_extent, every_other);
    return right.stride(0) == 3 && right.stride(1) == 2 && right(0, 1) == 2 && right(1, 0) == 3 && left(1, 0) == 2 &&
        left(0, 1) == 3 && stepped(1, 1) == 5 && stepped.mapping().required_span_size() == 6;
}

int main(int argc, char** argv)
{
    if (!check_slice_strides())
        return 2;
    int calls = 0;
    CANN_ASC_STL_DETAIL_ASSERT(++calls == 1, "evaluate once");
    if (calls != asc_stl_lib_test_expect_check)
        return 1;
    if (argc > 1) {
        using Ext = asc::std::dextents<int, 1>;
        constexpr int limit = (asc::std::numeric_limits<int>::max)();
        using Slice = asc::std::strided_slice<int, int, int>;
        const Ext shape(3);
        const asc::std::layout_right::mapping<Ext> mapping(shape);
        switch (argv[1][0]) {
            case 'd':
                return asc::std::layout_stride::mapping<Ext>(shape, asc::std::array<int, 1>{1})(3);
            case 'f':
                return mapping(asc::std::integral_constant<int, -1>{});
            case 'v':
                return asc::std::layout_left::mapping<Ext>(shape)(asc::std::integral_constant<long long, 1LL << 32>{});
            case 'g':
                return asc::std::gcd(lowest, 1);
            case 'm':
                return asc::std::lcm(0, lowest);
            case 'z':
                return asc::std::submdspan_extents(shape, Slice{0, 2, 0}).extent(0);
            case 't':
                return asc::std::submdspan_mapping(mapping, Slice{1, 3, 2}).mapping.extents().extent(0);
            case 'p':
                return asc::std::submdspan_mapping(mapping, asc::std::pair<int, int>{0, 4}).mapping.extents().extent(0);
            case 'i':
                return asc::std::submdspan_mapping(mapping, 3).offset;
            case 'n':
                return asc::std::submdspan_extents(shape, Slice{0, 2, -1}).extent(0);
            case 'w':
                return asc::std::submdspan_extents(shape, Slice{limit, limit, 1}).extent(0);
            case 'r':
                return asc::std::submdspan_extents(shape, asc::std::pair<int, int>{2, 1}).extent(0);
            case 'b':
                return asc::std::submdspan_extents(shape, asc::std::pair<int, long long>{0, 1LL << 32}).extent(0);
            case 'e':
                return Ext(-1).extent(0);
            case 'l':
                return asc::std::latch(-1).try_wait();
            case 'a':
                return asc::std::layout_stride::mapping<Ext>(Ext(2), asc::std::array<int, 1>{limit}).stride(0);
            case 's': {
                using Ext2 = asc::std::dextents<int, 2>;
                return asc::std::layout_stride::mapping<Ext2>(Ext2(2, 1), asc::std::array<int, 2>{limit / 2 + 1, limit})
                    .stride(1);
            }
            case 'c': {
                auto invalid = [](int, int) { return true; };
                asc::std::__comp_ref_type<decltype(invalid)> compare(invalid);
                return compare(1, 2);
            }
        }
    }
    int data[] = {42};
    asc::std::span<int> view(data, 1);
    return view[argc > 1 ? 1 : 0] == 42 ? 0 : 2;
}
