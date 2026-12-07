// SPDX-License-Identifier: Apache-2.0
#include "../../support/numeric_asc_main.hpp"

int main(int argc,char** argv)
{
    return numeric_bench::asc_main<numeric_bench::Op::inclusive>(argc,argv);
}
