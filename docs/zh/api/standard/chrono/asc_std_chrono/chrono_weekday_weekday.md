# asc::std::chrono::weekday::weekday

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

`asc::std::chrono::weekday::weekday`按本页所列构造形态初始化`weekday`对象。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 函数原型

### 原型1

```cpp
constexpr weekday();
```

### 原型2

```cpp
explicit constexpr weekday(const local_days& value) noexcept;
```

### 原型3

```cpp
constexpr weekday(const sys_days& value) noexcept;
```

### 原型4

```cpp
explicit constexpr weekday(const unsigned int value) noexcept;
```

### 原型5

```cpp
constexpr weekday(const weekday& value) noexcept;
```

### 原型6

```cpp
constexpr weekday(weekday&& value) noexcept;
```

## 参数说明

### 原型1的参数

无参数。

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 以本地时区天数表示的时点天数，换算出对应星期几（0到6）构造对象。 |

### 原型3的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 以系统时点天数（sys_days）表示的日期，换算出对应星期几构造对象。 |

### 原型4的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 星期几值，0到6有效且0表示星期日；整数7规范化为0（星期日），因此ok()为true；其余不在0到6的存储值无效。 |

### 原型5的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 用于复制构造的weekday对象。 |

### 原型6的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 用于移动构造的weekday对象；这些标量字段的隐式移动保持来源字段值。 |

## 返回值说明

无返回值。

## 约束说明

- 日历字段和计时值的运算可在Host与支持的AI Core编程模式使用；日期有效性由相应`ok()`成员判断。

## 调用示例

每条排程按顺序读取星期（周日为 0）。取排程的星期编号作为路由字段。 输入 [4, 5, 0]，按行输出 [4, 5, 0]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_weekday_weekday(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const unsigned weekday = static_cast<unsigned>(input[row]);
    using Rule = asc::std::chrono::weekday;
    Rule rule{asc::std::chrono::weekday{weekday}};
    output[row] = static_cast<int>(rule.c_encoding());
}
```

## 关联API

- [本头文件的接口列表](asc_std_chrono.md)
