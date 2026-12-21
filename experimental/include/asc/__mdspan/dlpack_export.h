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

#ifndef asc_stl_lib_experimental_mdspan_dlpack_export_h
#define asc_stl_lib_experimental_mdspan_dlpack_export_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "dlpack_support.h"
#include <asc/std/array>

#if asc_stl_lib_experimental_mdspan_dlpack
namespace asc {

namespace detail {
struct dlpack_export;
}

template <asc::std::size_t Rank>
class dlpack_tensor {
    static_assert(Rank <= 0x7fffffff);
    DLTensor tensor_{};
    mutable asc::std::array<asc::std::int64_t, Rank> shape_{};
    mutable asc::std::array<asc::std::int64_t, Rank> strides_{};

    dlpack_tensor() noexcept = default;
    friend struct detail::dlpack_export;

public:
    DLTensor get() const& noexcept
    {
        auto descriptor = tensor_;
        if constexpr (Rank != 0) {
            descriptor.shape = shape_.data();
            descriptor.strides = strides_.data();
        }
        return descriptor;
    }

    DLTensor get() const&& = delete;
};

namespace detail {

struct dlpack_export {
    template <class View>
    static dlpack_tensor<View::rank()> make(const View& view, DLDeviceType device_type)
    {
        using Element = typename View::element_type;
        using Layout = typename View::layout_type;
        using Handle = typename View::data_handle_type;
        using Address = asc::std::uintptr_t;
        constexpr auto rank = View::rank();

        if constexpr (!dl_scalar<Element> || asc::std::is_const_v<Element> || !dl_layout<Layout> ||
            !asc::std::is_convertible_v<Handle, void*>) {
            throw ::std::invalid_argument("DLPack export requires a supported writable pointer-based view");
        } else {
            dlpack_tensor<rank> output;
            auto& tensor = output.tensor_;
            const bool empty = empty_extents(view.extents());
            if (!empty) {
                const auto base = reinterpret_cast<Address>(view.data_handle());
                const auto origin = zero_offset(view.mapping(), asc::std::make_index_sequence<rank>{});
                const auto span = view.mapping().required_span_size();
                Address bytes = 0, end = 0;
                if (!view.data_handle() || base % alignof(Element) != 0 || !representable<Address>(origin) ||
                    !representable<Address>(span) ||
                    !checked_multiply<asc::std::uint64_t>(origin, sizeof(Element), tensor.byte_offset) ||
                    !checked_multiply<Address>(span, sizeof(Element), bytes) || !checked_add(base, bytes, end)) {
                    throw ::std::invalid_argument("DLPack export cannot represent the view's byte range");
                }
                tensor.data = view.data_handle();
            }
            if constexpr (rank != 0) {
                for (asc::std::size_t i = 0; i < rank; ++i) {
                    const auto extent = view.extent(i);
                    if (!representable<asc::std::int64_t>(extent)) {
                        throw ::std::invalid_argument("DLPack export cannot represent the view's extents");
                    }
                    output.shape_[i] = static_cast<asc::std::int64_t>(extent);
                    if (!empty) {
                        const auto stride = view.mapping().stride(i);
                        if (!representable<asc::std::int64_t>(stride)) {
                            throw ::std::invalid_argument("DLPack export cannot represent the view's strides");
                        }
                        output.strides_[i] = static_cast<asc::std::int64_t>(stride);
                    }
                }
            }
            tensor.ndim = static_cast<asc::std::int32_t>(rank);
            tensor.dtype = dl_dtype<Element>();
            tensor.device = {device_type, 0};
#if asc_stl_lib_experimental_acl
            if (device_type == kDLExtDev) {
                tensor.device.device_id = empty ? dl_current_device() : dl_pointer_device(tensor.data);
            }
#endif
            return output;
        }
    }
};

}  // namespace detail

template <class T, class E, class L, class A>
dlpack_tensor<E::rank()> to_dlpack_tensor(const host_mdspan<T, E, L, A>& view)
{
    return detail::dlpack_export::make(view, kDLCPU);
}

#if asc_stl_lib_experimental_acl
template <class T, class E, class L, class A>
dlpack_tensor<E::rank()> to_dlpack_tensor(const asc::std::mdspan<T, E, L, device_accessor<A>>& view)
{
    return detail::dlpack_export::make(view, kDLExtDev);
}
#endif

}  // namespace asc
#endif

#endif  // asc_stl_lib_experimental_mdspan_dlpack_export_h
