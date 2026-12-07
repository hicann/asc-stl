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
