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

#include "bench_host.hpp"
#include "numeric_types.hpp"
#include <algorithm>
#include <charconv>
#include <cstdint>
#include <cstdio>
#include <limits>
#include <string_view>
#include <vector>

namespace numeric_bench {
inline int input_value(Op op, int i)
{
    // Restrict sums/products so every legal parallel reduction tree fits in int32.
    std::uint32_t bits = static_cast<std::uint32_t>(i) * 2654435761u;
    bits ^= bits >> 16;
    if (maximum(op) || op == Op::difference) return static_cast<int>(bits % 2049u)-1024;
    if (op == Op::binary_reduce && i % 16 != 0) return 0;
    return static_cast<int>(bits % (op == Op::binary_reduce ? 3u : 7u)) - (op == Op::binary_reduce ? 1 : 3);
}

inline bool parse_form(Op op, std::string_view variant, Form& form)
{
    if (variant == "base") {
        form = Form::basic;
        return op != Op::exclusive_max && op != Op::inclusive_max;
    }
    if (variant == "op") {
        form = Form::explicit_op;
        return op == Op::difference || op == Op::exclusive || op == Op::inclusive || maximum(op);
    }
    if (variant == "init") {
        form = Form::with_init;
        return op == Op::inclusive || op == Op::inclusive_max || op == Op::transform_inclusive;
    }
    return false;
}

template <Op Operation, class Run>
int run_case(int argc,char** argv,Run run)
{
    if (argc != 3) return 2;
    Form form{};
    const std::string_view size(argv[2]);
    int n = 0;
    const auto parsed = std::from_chars(size.data(),size.data()+size.size(),n);
    if (!parse_form(Operation,argv[1],form) || parsed.ec != std::errc{} || parsed.ptr != size.data()+size.size()
        || n < 1 || n > (1<<28)) return 2;

    bench::Session session;
    constexpr bool single = scalar(Operation);
    bench::Buffer<int> input(n), output(single ? 1 : n);
    std::vector<int> host(n);
    for (int i=0;i<n;++i) host[i]=input_value(Operation,i);
    input.upload(host.data(),n);
    const int outputs = single ? 1 : n;
    std::fill_n(host.data(), outputs, std::numeric_limits<int>::min());
    output.upload(host.data(),outputs);
    run(session,input.get(),output.get(),n,form);
    output.download(host.data(),outputs);

    int previous=0;
    int acc = maximum(Operation) ? std::numeric_limits<int>::min() : 0;
    if (exclusive(Operation) || form == Form::with_init || Operation == Op::unary_reduce || Operation == Op::binary_reduce) acc=42;
    for (int i=0;i<n;++i) {
        const int x=input_value(Operation,i);
        int expected;
        if constexpr (Operation == Op::difference) {
            expected = i == 0 ? x : (form == Form::explicit_op ? int(x>previous) : x-previous);
            previous=x;
        } else {
            int term=x;
            if constexpr (doubled(Operation)) term*=2;
            if constexpr (Operation==Op::binary_reduce) term*=42;
            if constexpr (Operation==Op::unary_reduce) ++term;
            const int next=maximum(Operation) ? std::max(acc,term) : acc+term;
            expected=exclusive(Operation) ? acc : next;
            acc=next;
        }
        if constexpr (!single) {
            if (host[i]!=expected) {
                std::fprintf(stderr,"element %d: expected %d, got %d\n",i,expected,host[i]);
                return 1;
            }
        }
    }
    if constexpr (single) {
        if (host[0]!=acc) { std::fprintf(stderr,"expected %d, got %d\n",acc,host[0]); return 1; }
    }
    std::printf("PASS %s %d\n",argv[1],n);
    return 0;
}
}  // namespace numeric_bench
