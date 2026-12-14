# asc::std::uniform_real_distribution::max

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

Header: `<asc/std/random>`.

`asc::std::uniform_real_distribution::max` returns the upper bound b() of the current distribution parameters. The real sampling interval is half-open and does not include this upper bound.

Standard semantics reference: [cppreference `random`](https://en.cppreference.com/w/cpp/header/random).

## Function Prototype

```cpp
constexpr float asc::std::uniform_real_distribution<float>::max() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `float` | Returns the upper bound b() of the current distribution parameters. The real sampling interval is half-open and does not include this upper bound. |

## Constraints

- Only `uniform_real_distribution<float>` is provided.
- Results lie within the specified half-open interval; no double, long double, or other statistical distributions are provided.

## Example

### SIMT programming: Gate augmentation with a distribution bound

Use the record seed to sample a continuous gain in [0.5,1.5). Apply jitter only below the upper endpoint and keep other amplitudes unchanged. Each thread reads one token and value and writes to the matching output position.

```cpp
#include <asc/std/random>

__global__ void process_uniform_real_distribution_max(const unsigned* tokens, const float* input,
                               float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned token = tokens[i];
    const float value = input[i];
    using Engine = asc::std::minstd_rand;
    using Distribution = asc::std::uniform_real_distribution<float>;
    Engine engine(token);
    Distribution distribution(0.5f, 1.5f);
    const auto bound = distribution.max();
    const float gain = value < bound ? static_cast<float>(distribution(engine)) : 1.0f;
    output[i] = value * gain;
}
```

## Related APIs

- [API list for this header](asc_std_random.md)
