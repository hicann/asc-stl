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

#ifndef asc_stl_lib_guard_std_detail_numeric_device_policy_h
#define asc_stl_lib_guard_std_detail_numeric_device_policy_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/algorithm>
#include <asc/execution.policy.h>

CANN_ASC_STL_BEGIN_NAMESPACE

// Adapter entry that lets the asc::parallel numeric frontends
// (adjacent_difference, exclusive_scan, inclusive_scan, reduce,
// transform_exclusive_scan, transform_inclusive_scan, transform_reduce -
// registered under the asc/algorithm facade, defined in
// asc/__algorithm/frontend.h) and the asc::device_policy vocabulary be pulled
// in through the <asc/std/numeric> facade by including this one header. Note
// what this header is not: there is no asc::std::reduce(policy, ...) overload
// set here - the device-policy entry points live in namespace asc::parallel,
// return execution_status and write results to caller-owned GM sinks, and
// exist only on __clang__ builds that define CANN_ASC_STL_USE_SIMT_LAUNCH.
// Include-cost note: <asc/algorithm> below transitively carries the whole
// algorithm parallel/runtime stack for the sake of the numeric frontends;
// splitting a lightweight subset header is a facade-layering decision
// deferred to the facade owners (keep it in lockstep with the __algorithm
// adapter twin).

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_numeric_device_policy_h
