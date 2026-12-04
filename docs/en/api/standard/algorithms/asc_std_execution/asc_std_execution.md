# Header asc/std/execution

Provides the standard execution policy types and the corresponding constants

## Usage

```cpp
#include <asc/std/execution>
```

The four constants are `seq`, `par`, `par_unseq`, and `unseq`. A kernel can distinguish them by type. See [par](execution_par.md) for overload selection with a policy argument and [is_execution_policy](is_execution_policy.md) for the treatment of constants and references.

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
