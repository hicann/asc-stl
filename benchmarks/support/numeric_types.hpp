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

// SPDX-License-Identifier: Apache-2.0
#pragma once

namespace numeric_bench {
enum class Op { difference, exclusive, exclusive_max, inclusive, inclusive_max, reduce,
                transform_exclusive, transform_inclusive, binary_reduce, unary_reduce };
enum class Form { basic, explicit_op, with_init };

constexpr bool scalar(Op op) { return op == Op::reduce || op == Op::unary_reduce || op == Op::binary_reduce; }
constexpr bool maximum(Op op) { return op == Op::exclusive_max || op == Op::inclusive_max; }
constexpr bool exclusive(Op op) { return op == Op::exclusive || op == Op::exclusive_max || op == Op::transform_exclusive; }
constexpr bool doubled(Op op) { return op == Op::transform_exclusive || op == Op::transform_inclusive; }
constexpr int max_segments = 32768;
}  // namespace numeric_bench
