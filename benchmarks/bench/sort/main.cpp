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
#include "../../support/bench_host.hpp"
#include <algorithm>
#include <charconv>
#include <cstdint>
#include <cstdio>
#include <random>
#include <string_view>
#include <vector>

void launch_sort(int*,int*,int,bool,void*);

int main(int argc,char** argv)
{
    if(argc!=3) return 2;
    const std::string_view size(argv[2]);
    std::string_view variant(argv[1]);
    const bool compare=variant.substr(0,5)=="pred-";
    if(!compare && variant.substr(0,5)!="base-") return 2;
    variant.remove_prefix(5);
    const bool sparse=variant=="e0201";
    if(!sparse && variant!="e1000") return 2;
    int n=0;
    const auto parsed=std::from_chars(size.data(),size.data()+size.size(),n);
    if(parsed.ec!=std::errc{} || parsed.ptr!=size.data()+size.size() || n<1 || n>(1<<28)) return 2;
    std::mt19937 random(42);
    std::vector<int> expected(n);
    for(auto& item:expected) {
        std::uint32_t bits=random();
        if(sparse) for(int k=0;k<4;++k) bits &= random();
        item=static_cast<int>(bits);
    }
    bench::Session session;
    bench::Buffer<int> in(n),work(n);
    in.upload(expected.data(),n);
    session.measure_once([&]{ launch_sort(in.get(),work.get(),n,compare,session.stream()); });
    std::sort(expected.begin(),expected.end());
    std::vector<int> observed(n);
    in.download(observed.data(),n);
    if(observed!=expected) {
        const auto mismatch=std::mismatch(expected.begin(),expected.end(),observed.begin());
        std::fprintf(stderr,"mismatch at %zu\n",static_cast<size_t>(mismatch.first-expected.begin()));
        return 1;
    }
    std::printf("PASS %s %d\n",argv[1],n);
}
