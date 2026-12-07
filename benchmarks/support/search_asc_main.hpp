// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "search_case.hpp"

void launch_search(const int*, int, bool, int*, void*);

namespace search_bench {
template <Operation Op>
int asc_main(int argc, char** argv)
{
    return main_case<Op>(argc, argv, [](bench::Session& session, const int* data, Input test) {
        bench::Buffer<int> result(1);
        const int initial = Op == Operation::any ? -1 : test.elements + 1;
        result.upload(&initial, 1);
        session.measure([&] { launch_search(data, test.elements, test.alternate, result.get(), session.stream()); });
        int observed;
        result.download(&observed, 1);
        return observed;
    });
}
}  // namespace search_bench
