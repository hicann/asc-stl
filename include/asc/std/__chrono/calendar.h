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

#ifndef asc_stl_lib_guard_std_detail_chrono_calendar_h
#define asc_stl_lib_guard_std_detail_chrono_calendar_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/attributes.h>
#include <asc/std/__chrono/duration.h>
#include <asc/std/__chrono/time_point.h>

// asc/__detail/visibility.h provides no such macro, so define it here,
// keeping only the inline semantics for hiding from the ABI.
#ifndef CANN_ASC_STL_DETAIL_HIDE_FROM_ABI
#define CANN_ASC_STL_DETAIL_HIDE_FROM_ABI inline
#endif

CANN_ASC_STL_BEGIN_NAMESPACE

namespace chrono {

struct local_t {};

template <class Duration>
using local_time = time_point<local_t, Duration>;
using local_seconds = local_time<seconds>;
using local_days = local_time<days>;

struct last_spec {
    CANN_ASC_STL_DETAIL_HIDE_FROM_ABI explicit last_spec() = default;
};

inline constexpr last_spec last{};

}  // namespace chrono

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_chrono_calendar_h
