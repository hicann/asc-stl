# asc::std::chrono::duration::`operator%=`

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

`asc::std::chrono::duration::operator%=`按`duration`的可用运算符规则处理当前对象及操作数。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 函数原型

所属类型：[`asc::std::chrono::duration`](chrono_duration.md)。

### 原型1

```cpp
// asc::std::chrono::duration 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr duration<Rep, Period>& operator%=(const duration<Rep, Period>& divisor);
```

### 原型2

```cpp
// asc::std::chrono::duration 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr duration<Rep, Period>& operator%=(const rep& scalar);
```

## 参数说明

### 原型1的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `divisor` | 输入 | 提供“按`duration`的可用运算符规则处理当前对象及操作数”使用的对象引用；被引用对象须在调用期间有效。 |

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `scalar` | 输入 | 提供“按`duration`的可用运算符规则处理当前对象及操作数”使用的对象引用；被引用对象须在调用期间有效。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `duration<Rep, Period> &` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型2 | `duration<Rep, Period> &` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |

## 约束说明

- 标量形式使用rep计数，时长形式使用相同duration类型的计数。
- rep须支持`%=`；内建浮点计数不支持取模。
- 整型除数转换后必须非零，整型除法和取余的商必须可表示。开启断言时检查这两项。关闭时，零除数仍按 `1` 处理。
- 有符号最小值除以-1不可表示时不得调用；结果和中间值须可表示。

## 调用示例

每条记录读取一个已知毫秒数。输出相对整秒的有符号余量。 输入 [1500, 2500, -1500]，按行输出 [500, 500, -500]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_duration_operator_modulo_assign(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Window = asc::std::chrono::milliseconds;
    Window ticks{input[row]};
    ticks %= Window{1000};
    output[row] = static_cast<int>(ticks.count());
}
```

## 关联API

- [`asc::std::chrono::duration`](chrono_duration.md)
- [本头文件的接口列表](asc_std_chrono.md)
