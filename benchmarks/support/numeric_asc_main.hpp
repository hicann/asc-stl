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
