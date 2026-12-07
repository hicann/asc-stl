// SPDX-License-Identifier: Apache-2.0
#pragma once
namespace search_bench {
enum class Operation { adjacent, all, any, equal, find, mismatch, heap, heap_until, sorted, sorted_until, none };
template<Operation Op>
constexpr bool returns_index = Op == Operation::adjacent || Op == Operation::find || Op == Operation::heap_until || Op == Operation::sorted_until || Op == Operation::mismatch;
}
