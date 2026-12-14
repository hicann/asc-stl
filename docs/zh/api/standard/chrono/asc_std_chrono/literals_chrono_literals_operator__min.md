# asc::std::literals::chrono_literals::operator""min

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

头文件路径为：`<asc/std/chrono>`。

`operator"" min`以分钟为单位构造时长；整数形式返回对应整数duration，浮点形式返回double计数的duration。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 函数原型

位于asc::std::literals::chrono_literals命名空间。

```cpp
constexpr chrono::minutes operator"" min(unsigned long long value) noexcept;
```

```cpp
constexpr chrono::duration<double, ratio<60, 1>> operator"" min(long double value) noexcept;
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 字面量的计数值，单位由后缀确定。整数形式须可由对应整数时长的rep表示；浮点形式转换为double计数，不先取整。 |

## 返回值说明

| 形式 | 返回值 |
| --- | --- |
| 整数 | 对应整数duration，计数取自value。 |
| 浮点 | duration<double, ratio<60, 1>>，保留double可表示的分数计数。 |

## 约束说明

- 不同后缀分别表示小时、分钟、秒、毫秒、微秒和纳秒。
- 浮点输入转换到double时可能舍入；不保证保留long double的全部精度或范围。

## 调用示例

### SIMT

每批预留两个 min 单位，SIMT 按输入批数计算整型预算。 输入 [1, 2, 5]，按行输出 [2, 4, 10]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_literals_chrono_literals_operator__min(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using asc::std::literals::chrono_literals::operator"" min;
    constexpr auto per_batch = 2min;
    const auto total = per_batch * input[row];
    output[row] = static_cast<int>(total.count());
}
```

### HOST

Host 为每批在完整单位之外增加半单位保护间隔。用整数和浮点字面量计算排程预算，再以半个 min 为单位输出整型描述符。批数 1、2、5 返回 3、6、15。

```cpp
#include <asc/std/chrono>

long long prepare_host_min(int batches)
{
    using asc::std::literals::chrono_literals::operator"" min;
    constexpr auto per_batch = 1min + 0.5min;
    return static_cast<long long>(per_batch.count() * 2) * batches;
}
```

## 关联API

- [本头文件的接口列表](asc_std_chrono.md)
