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

#include <asc/mdspan>
#include <asc/execution>
#include <asc/std/algorithm>

#include <stdexcept>
#include <utility>

constexpr bool check_layouts()
{
    namespace st = asc::std;
    using Extents = st::dextents<long, 2>;
    using Stride = asc::layout_stride_relaxed::mapping<Extents>;
    using FixedRow = asc::strides<int, 3, asc::dynamic_stride>;
    constexpr FixedRow fixed(-1);
    static_assert(fixed.rank() == 2 && fixed.rank_dynamic() == 1);
    static_assert(fixed.static_stride(0) == 3 && fixed.static_stride(1) == asc::dynamic_stride);
    const Stride mirrored(Extents(2, 3), fixed, 2);
    const Stride broadcast(Extents(2, 3), asc::steps<2, long>(0, 1));
    const Stride empty(Extents(0, 3), asc::steps<2, long>(0, -1));
    using EmptyShape = st::extents<int, 100000, 100000, 0>;
    const asc::layout_stride_relaxed::mapping<EmptyShape> default_empty;
    const asc::layout_stride_relaxed::mapping<st::extents<unsigned>> scalar(
        st::extents<unsigned>{}, asc::steps<0, int>{}, 3);
    const st::layout_right::mapping<Extents> dense(Extents(2, 3));
    const Stride affine = dense;
    const auto round_trip = static_cast<st::layout_stride::mapping<Extents>>(affine);
    using ConstantOrigin =
        asc::layout_stride_relaxed::mapping<Extents, asc::steps<2, long>, st::integral_constant<int, 0>>;
    return mirrored.offset() == 2 && mirrored(1, 0) == 5 && !mirrored.is_unique() && !mirrored.is_exhaustive() &&
        !mirrored.is_strided() && mirrored.required_span_size() == 6 && broadcast.is_strided() &&
        !broadcast.is_unique() && broadcast.required_span_size() == 3 && empty.required_span_size() == 0 &&
        default_empty.required_span_size() == 0 && default_empty.stride(0) == 0 && default_empty.stride(2) == 1 &&
        scalar() == 3 && scalar.required_span_size() == 4 && affine == dense && round_trip(1, 2) == 5 &&
        ConstantOrigin::is_always_strided();
}

constexpr bool check_host_views()
{
    namespace st = asc::std;
    using Extents = st::extents<int, 2, 3>;
    int first[6]{};
    int second[6]{};
    asc::host_mdspan view(first, Extents{});
    asc::host_mdspan<const int, Extents> read = view;
    asc::restrict_mdspan restricted(second, Extents{});
    using HostPolicy = asc::host_accessor<st::default_accessor<int>>;
    using GMPolicy = asc::device_accessor<st::default_accessor<int>>;
    static_assert(asc::is_host_accessor_v<HostPolicy> && asc::is_device_accessor_v<GMPolicy>);
    static_assert(asc::is_host_device_managed_accessor_v<GMPolicy> && !asc::is_managed_accessor_v<GMPolicy>);
    static_assert(asc::is_restrict_accessor_v<decltype(restricted)::accessor_type>);
    static_assert(st::is_same_v<decltype(view), asc::host_mdspan<int, Extents>>);
    auto row = st::submdspan(view, 1, st::full_extent);
    static_assert(asc::is_host_accessible_v<decltype(row)>);
    auto output = st::submdspan(restricted, 1, st::full_extent);
    static_assert(asc::is_restrict_mdspan_v<decltype(output)>);
    row(2) = 41;
    output(2) = read(1, 2) + 1;
    asc::host_mdspan same(first, Extents{});
    using std::swap;
    swap(view, same);
    return view.data_handle() == first && first[5] == 41 && second[5] == 42;
}

static_assert(check_host_views());

template <class A, class = void>
constexpr bool can_access = false;

template <class A>
constexpr bool can_access<A,
    asc::std::void_t<decltype(asc::std::declval<const A&>().access(
        asc::std::declval<typename A::data_handle_type>(), asc::std::size_t{}))>> = true;

bool check_device_view_on_host()
{
    namespace st = asc::std;
    using Extents = st::extents<int, 2, 3>;
    using Policy = asc::device_accessor<st::default_accessor<int>>;
    using ReadPolicy = asc::device_accessor<st::default_accessor<const int>>;
    using DeviceView = st::mdspan<int, Extents, st::layout_right, Policy>;
    using ReadDeviceView = st::mdspan<const int, Extents, st::layout_right, ReadPolicy>;
    static_assert(!can_access<Policy>);
    static_assert(!st::is_convertible_v<DeviceView, st::mdspan<int, Extents>>);
    static_assert(!st::is_convertible_v<DeviceView, st::mdspan<const int, Extents>>);
    static_assert(!st::is_convertible_v<DeviceView, asc::host_mdspan<int, Extents>>);
    static_assert(!st::is_convertible_v<DeviceView, asc::host_mdspan<const int, Extents>>);

    int storage[6]{};
    const DeviceView view(storage, Extents{});
    const ReadDeviceView read = view;
    auto row = st::submdspan(read, 1, st::full_extent);
    using RowExtents = typename decltype(row)::extents_type;
    static_assert(st::is_same_v<typename decltype(row)::accessor_type, ReadPolicy>);
    static_assert(asc::is_device_accessible_v<decltype(row)> && !can_access<ReadPolicy>);
    static_assert(!st::is_convertible_v<decltype(row), st::mdspan<const int, RowExtents>>);
    static_assert(!st::is_convertible_v<decltype(row), asc::host_mdspan<const int, RowExtents>>);
    return read.extent(0) == 2 && read.extent(1) == 3 && row.extent(0) == 3 && row.data_handle() == storage + 3;
}

#if asc_stl_lib_experimental_mdspan_dlpack
template <asc::std::size_t Rank, class Layout = asc::layout_stride_relaxed>
bool rejects_dlpack(const DLTensor& descriptor)
{
    try {
        (void)asc::to_host_mdspan<int, Rank, Layout>(descriptor);
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

bool check_dlpack_reverse()
{
    namespace st = asc::std;
    using Extents = st::dims<1, st::int64_t>;
    using Layout = asc::layout_stride_relaxed;
    alignas(256) int data[]{7, 2, 3, 4, 5};
    const asc::host_mdspan<int, Extents, Layout> view(
        data, Layout::mapping<Extents>(Extents(5), asc::steps<1, st::int64_t>(-1), 4));
    const auto holder = asc::to_dlpack_tensor(view);
    auto descriptor = holder.get();
    if (descriptor.byte_offset != 4 * sizeof(int) || descriptor.strides[0] != -1) {
        return false;
    }
    const auto imported = asc::to_host_mdspan<int, 1>(descriptor);
    if (imported.data_handle() != data || imported(0) != 5 || imported(4) != 7) {
        return false;
    }

    descriptor.byte_offset = 1;
    if (!rejects_dlpack<1>(descriptor)) {
        return false;
    }
    descriptor = holder.get();
    descriptor.strides = nullptr;
    return rejects_dlpack<1>(descriptor);
}

bool check_dlpack_empty_and_scalar()
{
    using Extents = asc::std::dims<1, asc::std::int64_t>;
    const asc::host_mdspan<int, Extents> empty(nullptr, Extents(0));
    const auto empty_holder = asc::to_dlpack_tensor(empty);
    const auto empty_descriptor = empty_holder.get();
    if (empty_descriptor.data != nullptr || !asc::to_host_mdspan<int, 1>(empty_descriptor).empty()) {
        return false;
    }

    int value = 2;
    const asc::host_mdspan scalar(&value);
    const auto scalar_holder = asc::to_dlpack_tensor(scalar);
    return asc::to_host_mdspan<int, 0>(scalar_holder.get())() == 2;
}

template <class T>
bool check_dlpack_float16(DLDataTypeCode code)
{
    T values[2]{};
    const auto holder = asc::to_dlpack_tensor(asc::host_mdspan(values));
    const auto descriptor = holder.get();
    return descriptor.dtype.code == code && descriptor.dtype.bits == 16 &&
        asc::to_host_mdspan<T, 1>(descriptor).size() == 2;
}

bool check_dlpack_strides()
{
    namespace st = asc::std;
    int data[]{7, 2, 3, 4};
    st::int64_t shape[]{2, 2};
    st::int64_t strides[]{1, 1};
    DLTensor dense{data, {kDLCPU, 0}, 2, {kDLInt, 32, 1}, shape, strides, 0};
    if (!rejects_dlpack<2, st::layout_stride>(dense)) {
        return false;
    }
    strides[0] = 2;
    const auto strided = asc::to_host_mdspan<int, 2, st::layout_stride>(dense);
    return strided(1, 1) == 4;
}

bool check_dlpack_empty_overflow()
{
    namespace st = asc::std;
    const auto max = (st::numeric_limits<st::int64_t>::max)();
    st::int64_t empty_shape[]{max, 2, 0};
    st::int64_t empty_strides[]{2, 1, 1};
    DLTensor large_empty{nullptr, {kDLCPU, 0}, 3, {kDLInt, 32, 1}, empty_shape, empty_strides, 0};
    if (!asc::to_host_mdspan<int, 3>(large_empty).empty() || !rejects_dlpack<3, st::layout_right>(large_empty)) {
        return false;
    }

    empty_shape[0] = 2;
    empty_strides[0] = max - 1;
    return rejects_dlpack<3, st::layout_stride>(large_empty);
}
#endif

static_assert(check_layouts());

int main()
{
    if (!check_device_view_on_host()) {
        return 1;
    }
#if asc_stl_lib_experimental_mdspan_dlpack
    if (!check_dlpack_reverse() || !check_dlpack_empty_and_scalar()) {
        return 2;
    }
    if (!check_dlpack_float16<asc::float16>(kDLFloat) || !check_dlpack_float16<asc::bfloat16>(kDLBfloat)) {
        return 3;
    }
    if (!check_dlpack_strides() || !check_dlpack_empty_overflow()) {
        return 4;
    }
#endif
    return 0;
}
