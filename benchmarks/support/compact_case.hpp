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
#include "compact_types.hpp"
#include <limits>
#include <vector>

void launch_compact(int* input, int* output, unsigned* offsets, unsigned n, unsigned span,
                    unsigned partitions, int threshold, bool custom, unsigned& selected, void* stream);

namespace compact {
template <Op O>
int run(int argc,char** argv)
{
    if(argc!=3) return 2;
    const std::string_view variant(argv[1]),arg(argv[2]);
    unsigned n{};
    auto parsed=std::from_chars(arg.data(),arg.data()+arg.size(),n);
    if(parsed.ec!=std::errc{} || parsed.ptr!=arg.data()+arg.size() || !n || n>(1u<<28)) return 2;
    constexpr bool grouped=O==Op::partition || O==Op::partition_copy || O==Op::stable_partition;
    constexpr bool runs=O==Op::unique || O==Op::unique_copy;
    constexpr bool inplace=O==Op::partition || O==Op::stable_partition || O==Op::remove || O==Op::remove_if || O==Op::unique;
    int threshold=0;
    if constexpr (grouped) {
        if(variant=="e1000") threshold=std::numeric_limits<int>::max();
        else if(variant=="e0544")
            threshold=static_cast<int>(double(std::numeric_limits<int>::min())+0.544*4294967295.0);
        else if(variant=="e0000") threshold=std::numeric_limits<int>::min();
        else return 2;
    } else if(variant!="base" && !(runs && variant=="with_comp")) return 2;
    const bool custom=variant=="with_comp";
    auto original=[](unsigned i) {
        if constexpr (runs) return static_cast<int>(i/2);
        else if constexpr (grouped) return static_cast<int>(selection_bits(i));
        else return static_cast<int>(selection_bits(i)%43);
    };
    auto keep=[&](unsigned i) {
        if constexpr (runs) return i==0 || original(i)!=original(i-1);
        else if constexpr(grouped) return original(i)<threshold;
        else if constexpr(O==Op::remove || O==Op::remove_copy) return original(i)!=42;
        else return (original(i)&1)!=0;
    };

    bench::Session session;
    SelectionGrid grid(n);
    if constexpr(O==Op::stable_partition) {
        const unsigned estimated=1+(n-1)/32;
        grid.span=((estimated+127)/128)*128;
        grid.partitions=1+(n-1)/grid.span;
    }
    const unsigned stats_count=(O==Op::stable_partition?128:1)*grid.partitions+1;
    bench::Buffer<int> input(n),output(n);
    bench::Buffer<unsigned> offsets(stats_count);
    std::vector<int> host(n);
    for(unsigned i=0;i<n;++i) host[i]=original(i);
    input.upload(host.data(),n);
    std::fill(host.begin(),host.end(),-1);
    output.upload(host.data(),n);
    unsigned selected=n+1;
    session.sync();
    auto launch=[&]{launch_compact(input.get(),output.get(),offsets.get(),n,grid.span,grid.partitions,
                                   threshold,custom,selected,session.stream());};
    if constexpr(inplace) session.measure_once(launch);
    else session.measure(launch);
    session.sync();
    std::vector<unsigned> prefix(stats_count);
    offsets.download(prefix.data(),prefix.size());
    selected=prefix.back();
    auto& observed=inplace?input:output;
    observed.download(host.data(),n);
    unsigned expected=0;
    for(unsigned i=0;i<n;++i) expected+=keep(i);
    if(selected!=expected) {std::fprintf(stderr,"wrong returned length %u vs %u\n",selected,expected);return 1;}
    if constexpr(O==Op::partition) {
        for(unsigned i=0;i<n;++i) if((host[i]<threshold)!=(i<expected)) return 1;
        // Unstable partition may permute both groups. Compare multisets exactly.
        std::sort(host.begin(),host.end());
        std::vector<int> reference(n);
        for(unsigned i=0;i<n;++i) reference[i]=original(i);
        std::sort(reference.begin(),reference.end());
        if(host!=reference) return 1;
    } else {
        unsigned yes=0,no=0;
        for(unsigned i=0;i<n;++i) {
            if(keep(i)) {
                if(host[yes++]!=original(i)) return 1;
            } else if constexpr(grouped) {
                unsigned index=O==Op::partition_copy ? n-1-no : expected+no;
                ++no;
                if(host[index]!=original(i)) return 1;
            }
        }
        if constexpr(!inplace && !grouped)
            if(!std::all_of(host.begin()+expected,host.end(),[](int v){return v==-1;})) return 1;
    }
    std::printf("PASS %s %u\n",argv[1],n);
    return 0;
}
}
