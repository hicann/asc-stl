# Header asc/std/execution

Provides the standard execution policy types and the corresponding constants

## Usage

```cpp
#include <asc/std/execution>
```

The caller-defined kernels use these policy objects as scheduling parameters. [seq](execution_seq.md) carries a prefix across time rows, [par](execution_par.md) distributes independent rows across cores, and [par_unseq](execution_par_unseq.md) applies a masked vector operation within each row. [is_execution_policy](is_execution_policy.md) checks the policy type after removing qualifiers.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::execution::par](execution_par.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::execution::par_unseq](execution_par_unseq.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::execution::parallel_policy](execution_parallel_policy.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::execution::parallel_unsequenced_policy](execution_parallel_unsequenced_policy.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::execution::seq](execution_seq.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::execution::sequenced_policy](execution_sequenced_policy.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::execution::unseq](execution_unseq.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::execution::unsequenced_policy](execution_unsequenced_policy.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::is_execution_policy](is_execution_policy.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::is_execution_policy_v](is_execution_policy_v.md) | Variable template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
