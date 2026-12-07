// SPDX-License-Identifier: Apache-2.0
#include "../../support/search_asc_main.hpp"

int main(int argc, char** argv)
{
    return search_bench::asc_main<search_bench::Operation::sorted_until>(argc, argv);
}
