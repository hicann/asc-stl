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
