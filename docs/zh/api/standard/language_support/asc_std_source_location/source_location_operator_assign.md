# asc::std::source_location::operator=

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

同类型赋值用右侧对象覆盖接收对象的文件名指针、函数名指针、行号和列号。

## 函数原型

```cpp
constexpr source_location& operator=(const source_location&) noexcept;
constexpr source_location& operator=(source_location&&) noexcept;
```

## 参数说明

复制赋值接收现有对象的 const 左值引用。移动赋值接收右值引用。两者均由编译器隐式生成。

## 返回值说明

返回接收对象自身的引用，类型为 `source_location&`。

## 约束说明

接收对象必须可修改。行号和列号按值赋给目标对象；对于两个名称，赋值复制指针，不复制字符串。调用者提供的名称字符串在读取时必须仍然有效。

## 调用示例

`out` 指向可容纳 6 个 `int` 的全局内存。先从具名 const 来源复制，再从记录另一组坐标的临时位置移动赋值。两次操作都返回目标对象的引用。预期写入 `[1, 27, 3, 1, 41, 2]`。

```cpp
#include <asc/std/source_location>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_source_location_source_location_operator_assign(__gm__ int* out)
{
    using Location = s::source_location;
    const Location source = Location::current(nullptr, nullptr, 27, 3);
    Location target{};
    Location& first = (target = source);
    out[0] = &first == &target;
    out[1] = target.line();
    out[2] = target.column();
    Location& second = (target = Location::current(nullptr, nullptr, 41, 2));
    out[3] = &second == &target;
    out[4] = target.line();
    out[5] = target.column();
}
```

## 关联API

- [本头文件的接口列表](asc_std_source_location.md)
