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
#include "scalar_case.hpp"

void launch_scalar_case(const int*, int, bool, int*, int*, void*);

namespace scalar_bench {
template <bool Minimum, bool Highest = false>
int asc_main(int argc, char** argv)
{
    return run_case<Minimum, Highest>(argc,argv,[](bench::Session& s,const int* in,int n,bool alternate) {
        bench::Buffer<int> partial(128*8), output(1);
        s.measure([&] { launch_scalar_case(in,n,alternate,partial.get(),output.get(),s.stream()); });
        int value;
        output.download(&value,1);
        return value;
    });
}
}
