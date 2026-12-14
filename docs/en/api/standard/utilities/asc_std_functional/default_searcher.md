# asc::std::default_searcher

## Product Support

<!-- npu="950" id1 -->
- Ascend 950PR&950DT series products: Supported
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3 series products: Not supported
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2 series products: Not supported
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2 inference products: Not supported
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas inference series products AI Core: Not supported
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas inference series products Vector Core: Not supported
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas training series products: Not supported
<!-- end id7 -->

## Description

Header: `<asc/std/functional>`.

`asc::std::default_searcher` stores the search pattern and the comparison condition for subsequence searching.

Standard semantics reference: [cppreference `functional`](https://en.cppreference.com/w/cpp/header/functional).

## Declaration

```cpp
namespace asc::std {
template<class ForwardIterator, class BinaryPredicate = asc::std::equal_to<>> class default_searcher;
} // namespace asc::std
```

## Constraints

- The pattern iterators must designate a valid forward range; the underlying storage of that range must remain valid while the searcher is in use. The predicate and the searched range must satisfy the comparison and iteration requirements; whether a user predicate itself allocates is determined by its implementation.

## Example

### SIMT programming: Locate a channel-tag sequence

A packed input word stores four four-bit tags from low to high. Find adjacent A and B tags. Return a starting index or four when absent.

```cpp
#include <asc/std/functional>

namespace functional_default_searcher {
CANN_ASC_STL_API int apply(int x, int y)
{
    const unsigned word = static_cast<unsigned>(x);
    unsigned tags[4];
    for (unsigned j = 0; j < 4; ++j) {
        tags[j] = (word >> (4 * j)) & 15u;
    }
    const unsigned marker[] = {10, 11};
    const asc::std::default_searcher<const unsigned*> search(marker, marker + 2);
    const auto match = search(tags, tags + 4);
    return static_cast<int>(match.first - tags);
}
}

__global__ void apply_default_searcher(const int* input, const int* parameter, int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = functional_default_searcher::apply(input[i], parameter[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_functional.md)
