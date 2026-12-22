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

#include "numeric_case.hpp"
void launch_numeric(const int*,int*,int*,int,numeric_bench::Form,void*);

namespace numeric_bench {
template <Op Operation>
int asc_main(int argc,char** argv)
{
    return run_case<Operation>(argc,argv,[](bench::Session& session,const int* in,int* out,int n,Form form) {
        bench::Buffer<int> partial(Operation == Op::difference ? 1 : 2*max_segments);
        session.measure([&] { launch_numeric(in,out,partial.get(),n,form,session.stream()); });
    });
}
}
