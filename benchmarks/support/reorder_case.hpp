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
#include "int_selection.hpp"
#include <vector>

namespace reorder {
enum class Op { replace, replace_copy, replace_if, replace_copy_if, reverse, reverse_copy,
                rotate, rotate_copy, shift_left, shift_right, swap_ranges };
}
void launch_reorder(int* input,int* output,unsigned n,unsigned point,bool alternate,void* stream);

namespace reorder {
template<Op O>
int run(int argc,char** argv)
{
    if(argc!=3) return 2;
    const std::string_view v(argv[1]),s(argv[2]);
    unsigned n=0;
    auto p=std::from_chars(s.data(),s.data()+s.size(),n);
    if(p.ec!=std::errc{} || p.ptr!=s.data()+s.size() || !n || n>(1u<<28)) return 2;
    constexpr bool mapped=O==Op::rotate || O==Op::rotate_copy || O==Op::shift_left || O==Op::shift_right;
    constexpr bool replacement=O==Op::replace || O==Op::replace_if || O==Op::replace_copy || O==Op::replace_copy_if;
    constexpr bool separate=O==Op::rotate_copy || O==Op::replace_copy || O==Op::replace_copy_if || O==Op::reverse_copy;
    const bool alternate=O==Op::swap_ranges && v=="with_iter_swap";
    unsigned point=0;
    if constexpr(mapped) {
        unsigned ratio=v=="p90"?90:v=="p01"?1:v=="p50" && O!=Op::shift_right?50:
                       v=="p60" && O==Op::shift_right?60:v=="p45" && O==Op::shift_right?45:0;
        if(!ratio) return 2;
        point=static_cast<unsigned>((std::uint64_t(n)*ratio)/100);
    } else if(v!="base" && !alternate) return 2;
    auto source=[](unsigned i){return replacement?static_cast<int>(selection_bits(i)%43):static_cast<int>(selection_bits(i));};
    auto second=[](unsigned i){return static_cast<int>(selection_bits(i+0x619d42ddu));};
    bench::Session session;
    const unsigned output_items=separate || O==Op::swap_ranges ? n : O==Op::rotate ? std::max(point,1u) : 1u;
    bench::Buffer<int> input(n),output(output_items);
    std::vector<int> data(n);
    for(unsigned i=0;i<n;++i) data[i]=source(i);
    input.upload(data.data(),n);
    if constexpr(separate || O==Op::swap_ranges) {
        for(unsigned i=0;i<n;++i) data[i]=O==Op::swap_ranges?second(i):-1;
        output.upload(data.data(),n);
    }
    session.sync();
    auto launch=[&]{launch_reorder(input.get(),output.get(),n,point,alternate,session.stream());};
    if constexpr(separate) session.measure(launch);
    else session.measure_once(launch);
    session.sync();
    auto& result=separate?output:input;
    result.download(data.data(),n);
    for(unsigned i=0;i<n;++i) {
        int expected;
        if constexpr(replacement) { const int value=source(i); expected=value==42?1337:value; }
        else if constexpr(O==Op::reverse || O==Op::reverse_copy) expected=source(n-1-i);
        else if constexpr(O==Op::rotate || O==Op::rotate_copy) expected=source((i+point)%n);
        else if constexpr(O==Op::shift_left) {if(i>=n-point) continue; expected=source(i+point);}
        else if constexpr(O==Op::shift_right) {if(i<point) continue; expected=source(i-point);}
        else expected=second(i);
        if(data[i]!=expected) {std::fprintf(stderr,"reorder mismatch at %u\n",i);return 1;}
    }
    if constexpr(O==Op::swap_ranges) {
        output.download(data.data(),n);
        for(unsigned i=0;i<n;++i) if(data[i]!=source(i)) return 1;
    }
    std::printf("PASS %s %u\n",argv[1],n);
    return 0;
}
}
