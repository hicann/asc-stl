# asc::std::counting_semaphore::max

## 产品支持情况

<!-- npu="950" id1 -->
- Ascend 950PR&950DT系列产品：支持
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3系列产品：不支持
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2系列产品：不支持
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2推理产品：不支持
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas推理系列产品AI Core：不支持
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas推理系列产品Vector Core：不支持
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas训练系列产品：不支持
<!-- end id7 -->

## 功能说明

头文件为 `<asc/std/semaphore>`。

`asc::std::counting_semaphore::max`返回该类型允许的最大值。

标准语义参考：[cppreference `semaphore`](https://en.cppreference.com/w/cpp/header/semaphore)。

## 函数原型

所属类型：[`asc::std::counting_semaphore`](counting_semaphore.md)。

```cpp
static constexpr long long max() noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `long long` | 返回该类型允许的最大值。 |

## 约束说明

在 Host 或 AI Core SIMT 代码中直接调用静态成员 `max()` 即可，无需创建同步对象。

## 调用示例

以一个 SIMT 线程执行，out 指向可写 4 个 int 的全局内存。max() 返回 long long。二元信号量的容量为 1；显式模板实参 3、0 分别给出 3、0。省略模板实参使用 INT_MAX，最后将比较结果写成 1。预期写入 `[1, 3, 0, 1]`。

```cpp
#include <asc/std/semaphore>

namespace s = asc::std;

extern "C" __global__ void example_semaphore_counting_semaphore_max(int* out)
{
    out[0] = static_cast<int>(s::binary_semaphore::max());
    out[1] = static_cast<int>(s::counting_semaphore<3>::max());
    out[2] = static_cast<int>(s::counting_semaphore<0>::max());
    out[3] = s::counting_semaphore<>::max() == INT_MAX;
}
```

## 关联API

- [`asc::std::counting_semaphore`](counting_semaphore.md)
- [本头文件的接口列表](asc_std_semaphore.md)
