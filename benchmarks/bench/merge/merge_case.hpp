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
#include "../../support/bench_host.hpp"
#include "../../support/int_selection.hpp"
#include <functional>
#include <vector>

void launch_merge(const int*, unsigned, int*, unsigned, bool, void*);

inline int run_merge_case(int argc, char** argv)
{
    if(argc != 3) return 2;
    std::string_view v(argv[1]), size(argv[2]);
    const bool descending = v.substr(0,5) == "desc-";
    if(descending) v.remove_prefix(5);
    else if(v.substr(0,4) == "asc-") v.remove_prefix(4);
    else return 2;
    const unsigned steps = v.substr(0,5) == "e0201" ? 4 : 0;
    if(v.substr(0,6) != (steps ? "e0201-" : "e1000-")) return 2;
    v.remove_prefix(6);
    const unsigned ratio = v=="r25" ? 25 : v=="r50" ? 50 : v=="r75" ? 75 : 0;
    unsigned n{};
    auto p=std::from_chars(size.data(),size.data()+size.size(),n);
    if(!ratio || p.ec!=std::errc{} || p.ptr!=size.data()+size.size() || n<2 || n>(1u<<28)) return 2;
    const unsigned split=static_cast<unsigned>((std::uint64_t(n)*ratio)/100);
    std::vector<int> input(n);
    for(unsigned i=0;i<n;++i) {
        auto bits=selection_bits(i);
        for(unsigned j=1;j<=steps;++j) bits &= selection_bits(i+j*0x85ebca6bu);
        input[i]=static_cast<int>(bits);
    }
    auto cmp=[descending](int a,int b) {return descending ? a>b : a<b;};
    std::sort(input.begin(),input.begin()+split,cmp);
    std::sort(input.begin()+split,input.end(),cmp);
    std::vector<int> output(n,-1);
    bench::Session session;
    bench::Buffer<int> in(n),out(n);
    in.upload(input.data(),n);
    out.upload(output.data(),n);
    session.sync();
    session.measure([&] {launch_merge(in.get(),split,out.get(),n,descending,session.stream());});
    session.sync();
    out.download(output.data(),n);
    // Stream the independent host merge to avoid another N-element allocation.
    unsigned left=0,right=split;
    for(unsigned i=0;i<n;++i) {
        const bool take_left=right==n || (left<split && !cmp(input[right],input[left]));
        const int value = take_left ? input[left++] : input[right++];
        if(output[i]!=value) { std::fprintf(stderr,"merge mismatch at %u\n",i); return 1; }
    }
    std::printf("PASS %s %u\n",argv[1],n);
    return 0;
}
