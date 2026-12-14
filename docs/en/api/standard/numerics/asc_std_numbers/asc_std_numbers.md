# Header asc/std/numbers

Provides standard mathematical constants such as pi and the natural constant e

## Usage

```cpp
#include <asc/std/numbers>
```

Each of the 13 mathematical constants has three declarations. A named double object holds an independently rounded binary64 value. Two variable templates, one in asc::std and one in asc::std::numbers, provide the binary32 value and accept only float. All three forms are available in C++17 and C++20. A 950 AI Core can use the named double during constant evaluation to produce integer outputs. The device compiler restricts runtime FP64 multiplication. [Header declarations](../../../../../../include/asc/std/numbers) · [Precision checks](../../../../../../test/cases/asc/std/numbers/constants.pass.cpp)

Use [pi_v](pi_v.md) to convert phase units, [ln2](numbers_ln2.md) to convert entropy from bits to nats and [inv_sqrt3](numbers_inv_sqrt3.md) to calculate the standard deviation of uniform noise. Each page shows indexed samples and contiguous vector tiles.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::e_v](e_v.md) | Variable template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::egamma_v](egamma_v.md) | Variable template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::inv_pi_v](inv_pi_v.md) | Variable template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::inv_sqrt3_v](inv_sqrt3_v.md) | Variable template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::inv_sqrtpi_v](inv_sqrtpi_v.md) | Variable template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::ln10_v](ln10_v.md) | Variable template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::ln2_v](ln2_v.md) | Variable template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::log10e_v](log10e_v.md) | Variable template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::log2e_v](log2e_v.md) | Variable template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::numbers::e](numbers_e.md) | Variable | C++17+ | Host; AI Core SIMD/SIMT constant evaluation | Ascend 950 |
| [asc::std::numbers::e_v](numbers_e_v.md) | Variable template | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::numbers::egamma](numbers_egamma.md) | Variable | C++17+ | Host; AI Core SIMD/SIMT constant evaluation | Ascend 950 |
| [asc::std::numbers::egamma_v](numbers_egamma_v.md) | Variable template | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::numbers::inv_pi](numbers_inv_pi.md) | Variable | C++17+ | Host; AI Core SIMD/SIMT constant evaluation | Ascend 950 |
| [asc::std::numbers::inv_pi_v](numbers_inv_pi_v.md) | Variable template | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::numbers::inv_sqrt3](numbers_inv_sqrt3.md) | Variable | C++17+ | Host; AI Core SIMD/SIMT constant evaluation | Ascend 950 |
| [asc::std::numbers::inv_sqrt3_v](numbers_inv_sqrt3_v.md) | Variable template | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::numbers::inv_sqrtpi](numbers_inv_sqrtpi.md) | Variable | C++17+ | Host; AI Core SIMD/SIMT constant evaluation | Ascend 950 |
| [asc::std::numbers::inv_sqrtpi_v](numbers_inv_sqrtpi_v.md) | Variable template | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::numbers::ln10](numbers_ln10.md) | Variable | C++17+ | Host; AI Core SIMD/SIMT constant evaluation | Ascend 950 |
| [asc::std::numbers::ln10_v](numbers_ln10_v.md) | Variable template | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::numbers::ln2](numbers_ln2.md) | Variable | C++17+ | Host; AI Core SIMD/SIMT constant evaluation | Ascend 950 |
| [asc::std::numbers::ln2_v](numbers_ln2_v.md) | Variable template | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::numbers::log10e](numbers_log10e.md) | Variable | C++17+ | Host; AI Core SIMD/SIMT constant evaluation | Ascend 950 |
| [asc::std::numbers::log10e_v](numbers_log10e_v.md) | Variable template | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::numbers::log2e](numbers_log2e.md) | Variable | C++17+ | Host; AI Core SIMD/SIMT constant evaluation | Ascend 950 |
| [asc::std::numbers::log2e_v](numbers_log2e_v.md) | Variable template | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::numbers::phi](numbers_phi.md) | Variable | C++17+ | Host; AI Core SIMD/SIMT constant evaluation | Ascend 950 |
| [asc::std::numbers::phi_v](numbers_phi_v.md) | Variable template | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::numbers::pi](numbers_pi.md) | Variable | C++17+ | Host; AI Core SIMD/SIMT constant evaluation | Ascend 950 |
| [asc::std::numbers::pi_v](numbers_pi_v.md) | Variable template | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::numbers::sqrt2](numbers_sqrt2.md) | Variable | C++17+ | Host; AI Core SIMD/SIMT constant evaluation | Ascend 950 |
| [asc::std::numbers::sqrt2_v](numbers_sqrt2_v.md) | Variable template | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::numbers::sqrt3](numbers_sqrt3.md) | Variable | C++17+ | Host; AI Core SIMD/SIMT constant evaluation | Ascend 950 |
| [asc::std::numbers::sqrt3_v](numbers_sqrt3_v.md) | Variable template | `C++17+` | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::phi_v](phi_v.md) | Variable template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::pi_v](pi_v.md) | Variable template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::sqrt2_v](sqrt2_v.md) | Variable template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::sqrt3_v](sqrt3_v.md) | Variable template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
