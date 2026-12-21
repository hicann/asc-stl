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

#ifndef asc_stl_lib_experimental_mdspan_layout_stride_relaxed_h
#define asc_stl_lib_experimental_mdspan_layout_stride_relaxed_h

#include "../__detail/compiler_config.h"

#if defined(asc_stl_lib_experimental_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_experimental_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include "strides.h"

namespace asc {

namespace detail {

template <class M, class = void>
inline constexpr bool mdspan_mapping_v = false;
template <class M>
inline constexpr bool mdspan_mapping_v<M,
    asc::std::void_t<typename M::layout_type, typename M::extents_type,
        decltype(asc::std::declval<const M&>().extents())>> = true;

template <class L>
inline constexpr bool standard_mdspan_layout_v = asc::std::is_same_v<L, asc::std::layout_left> ||
    asc::std::is_same_v<L, asc::std::layout_right> || asc::std::is_same_v<L, asc::std::layout_stride>;

}  // namespace detail

struct layout_stride_relaxed {
    template <class E, class S = dstrides<asc::std::make_signed_t<typename E::index_type>, E::rank()>,
        class O = asc::std::ptrdiff_t>
    class mapping {
    public:
        using extents_type = E;
        using strides_type = S;
        using layout_type = layout_stride_relaxed;
        using index_type = typename E::index_type;
        using size_type = typename E::size_type;
        using rank_type = typename E::rank_type;
        using offset_type = decltype(asc::std::__de_ice(O{}));

    private:
        static_assert(asc::std::__mdspan_detail::__is_asc_std_extents_v<E>, "mapping requires extents");
        static_assert(
            detail::is_mdspan_strides_v<S> && S::rank() == E::rank(), "the extents and strides ranks must match");
        static_assert(detail::standard_integer<offset_type>, "mapping requires an integer offset");
        static constexpr bool constant_offset = asc::std::__mdspan_detail::__integral_constant_like_v<O>;

        E extents_;
        CANN_ASC_STL_NO_UNIQUE_ADDRESS S strides_;
        CANN_ASC_STL_NO_UNIQUE_ADDRESS O offset_;

        template <class M>
        asc_stl_lib_experimental_host_device static constexpr bool accepts_mapping() noexcept
        {
            if constexpr (!detail::mdspan_mapping_v<M>) {
                return false;
            } else if constexpr (M::extents_type::rank() != E::rank() ||
                !asc::std::is_constructible_v<E, const typename M::extents_type&>) {
                return false;
            } else if constexpr (asc::std::is_same_v<typename M::layout_type, layout_stride_relaxed>) {
                return asc::std::is_constructible_v<S, const typename M::strides_type&>;
            } else {
                return detail::standard_mdspan_layout_v<typename M::layout_type>;
            }
        }

        template <class M>
        asc_stl_lib_experimental_host_device static constexpr bool implicit_mapping() noexcept
        {
            if constexpr (accepts_mapping<M>()) {
                return asc::std::is_convertible_v<const typename M::extents_type&, E>;
            }
            return false;
        }

        template <class Integer>
        asc_stl_lib_experimental_host_device static constexpr O make_offset(Integer value) noexcept
        {
            if (!detail::representable<offset_type>(value)) {
                detail::invalid_layout();
            }
            if constexpr (constant_offset) {
                if (static_cast<offset_type>(value) != O::value) {
                    detail::invalid_layout();
                }
                return {};
            } else {
                return static_cast<O>(value);
            }
        }

        template <class M>
        asc_stl_lib_experimental_host_device static constexpr S make_strides(const M& source) noexcept
        {
            if constexpr (asc::std::is_same_v<typename M::layout_type, layout_stride_relaxed>) {
                return S(source.strides());
            } else {
                asc::std::array<typename M::index_type, E::rank()> result{};
                if constexpr (E::rank() != 0) {
                    for (rank_type i = 0; i < E::rank(); ++i) {
                        result[i] = source.stride(i);
                    }
                }
                return S(result);
            }
        }

        asc_stl_lib_experimental_host_device static constexpr S make_dense_strides(const E& extents) noexcept
        {
            using Step = typename S::offset_type;
            using Limit = asc::std::make_unsigned_t<Step>;
            asc::std::array<Step, E::rank()> values{};
            Limit step = 1;
            for (rank_type dim = E::rank(); dim != 0; --dim) {
                values[dim - 1] = static_cast<Step>(step);
                const auto extent = extents.extent(dim - 1);
                if (dim > 1 && step != 0 &&
                    (!detail::representable<Limit>(extent) ||
                        !detail::checked_multiply(step, static_cast<Limit>(extent), step) ||
                        !detail::representable<Step>(step))) {
                    detail::invalid_layout();
                }
            }
            return S(values);
        }

        template <class M>
        asc_stl_lib_experimental_host_device static constexpr auto source_offset(const M& source) noexcept
        {
            if constexpr (asc::std::is_same_v<typename M::layout_type, layout_stride_relaxed>) {
                return source.offset();
            } else {
                return 0;
            }
        }

        asc_stl_lib_experimental_host_device constexpr auto stride_values() const noexcept
        {
            asc::std::array<typename S::offset_type, E::rank()> values{};
            for (rank_type i = 0; i < E::rank(); ++i) {
                values[i] = strides_.stride(i);
            }
            return values;
        }

        asc_stl_lib_experimental_host_device constexpr detail::affine_bounds<E> validated_bounds() const noexcept
        {
            detail::affine_bounds<E> bounds;
            const auto values = stride_values();
            for (rank_type i = 0; i < E::rank(); ++i) {
                if (!detail::representable<offset_type>(values[i])) {
                    detail::invalid_layout();
                }
            }
            constexpr auto max = (asc::std::numeric_limits<index_type>::max)();
            if (offset() < 0 || !detail::representable<index_type>(offset()) || !bounds.measure(extents_, values) ||
                static_cast<size_type>(offset()) < bounds.down ||
                (!detail::empty_extents(extents_) && bounds.up >= static_cast<size_type>(max) - offset())) {
                detail::invalid_layout();
            }
            return bounds;
        }

        template <class M>
        asc_stl_lib_experimental_host_device constexpr bool equal(const M& right) const noexcept
        {
            if (extents_ != right.extents() || offset() != source_offset(right)) {
                return false;
            }
            if constexpr (E::rank() != 0) {
                for (rank_type i = 0; i < E::rank(); ++i) {
                    if (!detail::representable<offset_type>(right.stride(i)) ||
                        stride(i) != static_cast<offset_type>(right.stride(i))) {
                        return false;
                    }
                }
            }
            return true;
        }

        template <class M>
        asc_stl_lib_experimental_host_device static constexpr bool comparable_mapping() noexcept
        {
            if constexpr (detail::mdspan_mapping_v<M>) {
                return M::extents_type::rank() == E::rank() &&
                    (asc::std::is_same_v<typename M::layout_type, layout_stride_relaxed> ||
                        detail::standard_mdspan_layout_v<typename M::layout_type>);
            }
            return false;
        }

    public:
        asc_stl_lib_experimental_host_device constexpr mapping() noexcept
            : mapping(E{}, make_dense_strides(E{}), make_offset(0))
        {}

        asc_stl_lib_experimental_host_device constexpr mapping(
            const E& extents, const S& strides, O offset = O{}) noexcept
            : extents_(extents), strides_(strides), offset_(offset)
        {
            (void)validated_bounds();
        }

        template <class M, asc::std::enable_if_t<implicit_mapping<M>(), int> = 0>
        asc_stl_lib_experimental_host_device constexpr mapping(const M& source) noexcept
            : mapping(E(source.extents()), make_strides(source), make_offset(source_offset(source)))
        {}

        template <class M, asc::std::enable_if_t<accepts_mapping<M>() && !implicit_mapping<M>(), int> = 0>
        asc_stl_lib_experimental_host_device explicit constexpr mapping(const M& source) noexcept
            : mapping(E(source.extents()), make_strides(source), make_offset(source_offset(source)))
        {}

        asc_stl_lib_experimental_host_device constexpr const E& extents() const noexcept
        {
            return extents_;
        }

        asc_stl_lib_experimental_host_device constexpr const S& strides() const noexcept
        {
            return strides_;
        }

        asc_stl_lib_experimental_host_device constexpr offset_type offset() const noexcept
        {
            return asc::std::__de_ice(offset_);
        }

        asc_stl_lib_experimental_host_device constexpr offset_type stride(rank_type dim) const noexcept
        {
            return static_cast<offset_type>(strides_.stride(dim));
        }

        asc_stl_lib_experimental_host_device constexpr index_type required_span_size() const noexcept
        {
            if (detail::empty_extents(extents_)) {
                return 0;
            }
            return static_cast<index_type>(static_cast<size_type>(offset()) + validated_bounds().up + 1);
        }

        template <class... I,
            asc::std::enable_if_t<sizeof...(I) == E::rank() &&
                    ((asc::std::is_convertible_v<I, index_type> &&
                         asc::std::is_nothrow_constructible_v<index_type, I>) &&
                        ...),
                int> = 0>
        asc_stl_lib_experimental_host_device constexpr index_type operator()(I... coordinates) const noexcept
        {
            if (!asc::std::__mdspan_detail::__is_multidimensional_index_in(extents_, coordinates...)) {
                detail::invalid_layout();
            }
            const asc::std::array<index_type, E::rank()> indices{static_cast<index_type>(coordinates)...};
            auto result = static_cast<size_type>(offset());
            for (rank_type i = 0; i < E::rank(); ++i) {
                const auto step = strides_.stride(i);
                const auto distance =
                    static_cast<size_type>(indices[i]) * static_cast<size_type>(detail::magnitude(step));
                result = static_cast<size_type>(step < 0 ? result - distance : result + distance);
            }
            return static_cast<index_type>(result);
        }

        asc_stl_lib_experimental_host_device static constexpr bool is_always_unique() noexcept
        {
            return false;
        }
        asc_stl_lib_experimental_host_device static constexpr bool is_always_exhaustive() noexcept
        {
            return false;
        }
        asc_stl_lib_experimental_host_device static constexpr bool is_always_strided() noexcept
        {
            return constant_offset && asc::std::__de_ice(O{}) == 0;
        }
        asc_stl_lib_experimental_host_device constexpr bool is_unique() const noexcept
        {
            return false;
        }
        asc_stl_lib_experimental_host_device constexpr bool is_exhaustive() const noexcept
        {
            return false;
        }
        asc_stl_lib_experimental_host_device constexpr bool is_strided() const noexcept
        {
            return offset() == 0;
        }

        asc_stl_lib_experimental_host_device explicit constexpr operator asc::std::layout_stride::mapping<E>()
            const noexcept
        {
            asc::std::array<index_type, E::rank()> values{};
            for (rank_type i = 0; i < E::rank(); ++i) {
                if (!detail::representable<index_type>(stride(i))) {
                    detail::invalid_layout();
                }
                values[i] = static_cast<index_type>(stride(i));
            }
            if (offset() != 0 || !detail::valid_positive_strides(extents_, values)) {
                detail::invalid_layout();
            }
            return asc::std::layout_stride::mapping<E>(extents_, values);
        }

        template <class M, asc::std::enable_if_t<comparable_mapping<M>(), int> = 0>
        asc_stl_lib_experimental_host_device friend constexpr bool operator==(
            const mapping& left, const M& right) noexcept
        {
            return left.equal(right);
        }

#if CANN_ASC_STL_DETAIL_STD_VER <= 2017
        template <class M, asc::std::enable_if_t<comparable_mapping<M>(), int> = 0>
        asc_stl_lib_experimental_host_device friend constexpr bool operator!=(
            const mapping& left, const M& right) noexcept
        {
            return !left.equal(right);
        }
#endif
    };
};

}  // namespace asc

#endif  // asc_stl_lib_experimental_mdspan_layout_stride_relaxed_h
