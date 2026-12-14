# asc::std::source_location::function_name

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

头文件路径为：`<asc/std/source_location>`。

`asc::std::source_location::function_name`返回源代码位置保存的函数名。

标准语义参考：[cppreference `source_location`](https://en.cppreference.com/w/cpp/header/source_location)。

## 函数原型

所属类型：[`asc::std::source_location`](source_location.md)。

```cpp
[[nodiscard]] constexpr const char* function_name() const noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `const char *` | 返回保存的名称指针。其有效期由所指字符串的存储决定；显式传入 nullptr 时返回 nullptr。 |

## 约束说明

默认构造的名称指向空字符串。显式传入 nullptr 时，须先判空再读取字符。复制位置会复制指针值，调用方提供的字符串须在读取时有效。

## 调用示例

### SIMT · 在失败记录中写入校验函数名

每项分配 16 字节的诊断槽。正增益写空串，非正增益写编译器提供的当前函数名，最多 15 个字符并补零。在本例的毕昇编译结果中，`[2, 0]` 得到 `""` 和 `"check_gain"`。使用一维网格覆盖 `count` 条记录，输入与各输出缓冲区独立。

```cpp
#include <asc/std/source_location>
#include <asc/std/cstddef>

__global__ void check_gain(const int* values, char* names, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    char* slot = names + 16 * i;
    const char* name = asc::std::source_location::current().function_name();
    unsigned written = 0;
    if (values[i] <= 0) {
        while (written < 15 && name[written]) {
            slot[written] = name[written];
            ++written;
        }
    }
    slot[written] = '\0';
}
```

## 关联API

- [`asc::std::source_location`](source_location.md)
- [本头文件的接口列表](asc_std_source_location.md)
