// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <asc/std/algorithm>
#include <asc/std/functional>
#include <asc/std/iterator>

namespace reorder_device {
constexpr unsigned threads=256, tile=4;
inline unsigned blocks_for(unsigned count) {
    unsigned needed=1+(count-1)/threads;
    return needed<128?needed:128;
}
struct Equals42 { CANN_ASC_STL_API bool operator()(int value) const {return value==42;} };

template<class Action>
__global__ void ranged_kernel(int* in,int* out,unsigned n,bool alternate)
{
    for(unsigned first=(blockIdx.x*blockDim.x+threadIdx.x)*tile; first<n; first+=gridDim.x*blockDim.x*tile)
        Action{}(in,out,first,asc::std::min(n,first+tile),n,alternate);
}

template<class Action>
void ranged(int* in,int* out,unsigned n,bool alternate,void* stream)
{
    ranged_kernel<Action><<<blocks_for(1+(n-1)/tile),threads,0,stream>>>(in,out,n,alternate);
}

// Bidirectional logical chain. The end is an integer position, so constructing it
// never forms an out-of-bounds pointer for the final non-contiguous element.
struct Strided {
    using iterator_category=asc::std::bidirectional_iterator_tag;
    using difference_type=int;
    using value_type=int;
    using reference=int&;
    using pointer=int*;
    int* base;
    unsigned stride,position;
    CANN_ASC_STL_API int& operator*() const {return base[position*stride];}
    CANN_ASC_STL_API Strided& operator++(){++position;return *this;}
    CANN_ASC_STL_API Strided& operator--(){--position;return *this;}
    CANN_ASC_STL_API Strided operator++(int){Strided old=*this;++*this;return old;}
    CANN_ASC_STL_API Strided operator--(int){Strided old=*this;--*this;return old;}
    CANN_ASC_STL_API bool operator==(Strided other) const {return position==other.position && base==other.base && stride==other.stride;}
    CANN_ASC_STL_API bool operator!=(Strided other) const {return !(*this==other);}
};
}
