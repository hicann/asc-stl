# WEOF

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

头文件路径为：`<asc/std/cwchar>`、`<asc/std/cwctype>`。

`WEOF`表示宽字符输入输出的结束或错误状态。

该接口的可用位置为Host（完整接口）、Device（C locale相关接口）。

标准语义参考：[cppreference `cwchar`](https://en.cppreference.com/w/cpp/header/cwchar)。

## 声明

Host定义来自系统标准库，具体展开形式随实现而异；不要依赖其确切宏文本。以下仅为Device在未预定义时采用的回退。

```cpp
#define WEOF (static_cast<asc::std::wint_t>(-1))
```

此原型对应头文件：`<asc/std/cwchar>`、`<asc/std/cwctype>`。

## 约束说明

- Host行为遵循系统`<cwchar>`提供的同名接口；字符转换和排序受当前C语言区域设置影响。
- 类型宽度、取值范围和哨兵值由编译目标决定，不应假设与另一平台相同。

## 调用示例

### SIMT · 识别输入结束标记与普通零字符

源字段中的 -1 编码流结束。按 wint_t 比较 WEOF 保留零字符，输出有效标志。 一维网格每线程处理一条。`[-1,0,65]` 对应 `[0,1,1]`。

```cpp
#include <asc/std/cwchar>
#include <asc/std/cstddef>

__global__ void detect_end_of_labels(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto unit = static_cast<asc::std::wint_t>(input[i]);
    output[i] = unit != WEOF;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cwchar.md)
