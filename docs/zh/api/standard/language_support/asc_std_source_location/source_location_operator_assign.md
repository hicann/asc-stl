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

### SIMT · 按优先级保留形状校验的错误位置

位 0 表示秩非法，位 1 表示轴非法。秩错误从已命名的规则位置复制赋值，轴错误从临时位置移动赋值，保留优先级较高的错误。标志 `[0, 2, 3]` 得到规则行号 `[0, 31, 12]`。使用一维网格覆盖 `count` 条记录，输入与各输出缓冲区独立。

```cpp
#include <asc/std/source_location>
#include <asc/std/cstddef>

__global__ void select_issue_site(const int* values, unsigned* audit, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr auto bad_rank = asc::std::source_location::current("shape.rules", "rank", 12, 4);
    asc::std::source_location selected{};
    if (values[i] & 1) {
        selected = bad_rank;
    } else if (values[i] & 2) {
        selected = asc::std::source_location::current("shape.rules", "axis", 31, 6);
    }
    audit[i] = selected.line();
}
```

## 关联API

- [本头文件的接口列表](asc_std_source_location.md)
