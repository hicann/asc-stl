# asc::std::chrono::hh_mm_ss::hh_mm_ss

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

`asc::std::chrono::hh_mm_ss::hh_mm_ss`按本页所列构造形态初始化`hh_mm_ss`对象。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 函数原型

### 原型1

```cpp
constexpr hh_mm_ss() noexcept;
```

### 原型2

```cpp
explicit constexpr hh_mm_ss(Duration duration) noexcept;
```

## 参数说明

### 原型1的参数

无参数。

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `duration` | 输入 | 待拆分为时、分、秒的时长；计时单位由其period决定，负时长记录符号并按绝对值拆分。 |

## 返回值说明

无返回值。

## 约束说明

- Duration须为duration，其计数须满足chrono::abs的有符号条件；当前实现不接受无符号计数。
- 原始时长的绝对值及拆分后的字段必须可表示；有符号最小负值不能取绝对值时不得传入。
- 负号单独保存，时、分、秒与小数秒字段保存绝对值的各部分。

## 调用示例

每条记录读取一个已知毫秒数。将拆分出的时分秒还原为带符号的毫秒数。 输入 [3661234, -2500, 0]，按行输出 [3661234, -2500, 0]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_hh_mm_ss_hh_mm_ss(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Parts = asc::std::chrono::hh_mm_ss<asc::std::chrono::milliseconds>;
    const Parts parts{asc::std::chrono::milliseconds{input[row]}};
    const Parts::precision interval = parts.to_duration();
    output[row] = static_cast<int>(interval.count());
}
```

## 关联API

- [本头文件的接口列表](asc_std_chrono.md)
