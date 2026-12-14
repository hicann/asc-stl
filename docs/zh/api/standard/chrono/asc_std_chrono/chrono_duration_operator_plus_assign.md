# asc::std::chrono::duration::`operator+=`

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

`asc::std::chrono::duration::operator+=`按给定距离或操作数更新当前值。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 函数原型

所属类型：[`asc::std::chrono::duration`](chrono_duration.md)。

```cpp
// asc::std::chrono::duration 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr duration<Rep, Period>& operator+=(const duration<Rep, Period>& other);
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `other` | 输入 | 构造来源对象；本对象由其对应成员或底层状态初始化，右值形式可移动该状态。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `duration<Rep, Period> &` | 返回更新后的当前对象引用，可继续进行赋值或复合操作。 |

## 约束说明

- 提供值运算以及六个显式关系运算符。

## 调用示例

每条记录读取一个已知毫秒数。在窗口尾增加 125 毫秒保护间隔。 输入 [1500, 2500, -1500]，按行输出 [1625, 2625, -1375]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_duration_operator_plus_assign(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Window = asc::std::chrono::milliseconds;
    Window ticks{input[row]};
    ticks += Window{125};
    output[row] = static_cast<int>(ticks.count());
}
```

## 关联API

- [`asc::std::chrono::duration`](chrono_duration.md)
- [本头文件的接口列表](asc_std_chrono.md)
