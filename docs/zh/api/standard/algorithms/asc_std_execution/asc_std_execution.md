# 头文件asc/std/execution

提供标准执行策略（execution policy）类型和对应常量

## 使用方式

```cpp
#include <asc/std/execution>
```

这四个常量分别是 `seq`、`par`、`par_unseq`、`unseq`。Kernel 可以根据参数类型区分它们。查看 [par](execution_par.md) 了解按值传递策略时如何选择重载，或查看 [is_execution_policy](is_execution_policy.md) 了解常量和引用的判断结果。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::execution::par](execution_par.md) | 变量 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::execution::par_unseq](execution_par_unseq.md) | 变量 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::execution::parallel_policy](execution_parallel_policy.md) | 类 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::execution::parallel_unsequenced_policy](execution_parallel_unsequenced_policy.md) | 类 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::execution::seq](execution_seq.md) | 变量 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::execution::sequenced_policy](execution_sequenced_policy.md) | 类 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::execution::unseq](execution_unseq.md) | 变量 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::execution::unsequenced_policy](execution_unsequenced_policy.md) | 类 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::is_execution_policy](is_execution_policy.md) | 类模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::is_execution_policy_v](is_execution_policy_v.md) | 变量模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
