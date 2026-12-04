# ::operator new[]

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

头文件路径为：`<asc/std/new>`。

全局数组placement `operator new[]`使用调用方提供的存储地址，接口不分配内存。

标准语义参考：[cppreference `new`](https://en.cppreference.com/w/cpp/header/new)。

## 函数原型

```cpp
void* operator new[](__SIZE_TYPE__, void* ptr) noexcept;
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| 未命名的 `size_t` | 输入 | 请求构造的数组占用的字节数。函数直接返回第二个参数，无需按此大小申请空间。 |
| `ptr` | 输入 | 类型为 `void*`，指向调用方准备的存储。该区域须容纳整个数组，并满足元素类型的对齐要求。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `void*` | 返回调用方提供的定位存储地址。 |

## 约束说明

- 该重载支持 Host、AI Core SIMD 和 AI Core SIMT。`ptr` 须指向具有足够大小和对齐的存储。

字节数应覆盖全部元素。定位 new[] 表达式负责逐个构造；管理非平凡析构类型时，应按构造的逆序析构各元素，再释放底层存储。长度为零时仍须提供有效的存储地址，不能访问其元素。

## 调用示例

`out` 指向可容纳 6 个 `int` 的全局内存。调用方提供能容纳三个 int 的对齐字节区。直接调用 operator new[] 返回起始地址；随后用数组 placement new 初始化三个 int，依次读到 −1、0、4。最后在同一区域构造零元素数组，只比较返回地址。预期写入 `[1, 1, -1, 0, 4, 1]`。

```cpp
#include <asc/std/new>

extern "C" __global__ __vector__ void example_new_operator_new_array(__gm__ int* out)
{
    alignas(int) unsigned char storage[3 * sizeof(int)];
    void* address = static_cast<void*>(storage);
    void* returned = ::operator new[](sizeof(storage), address);
    out[0] = returned == address;
    int* values = ::new (returned) int[3]{-1, 0, 4};
    out[1] = static_cast<void*>(values) == address;
    out[2] = values[0];
    out[3] = values[1];
    out[4] = values[2];
    int* empty = ::new (address) int[0];
    out[5] = static_cast<void*>(empty) == address;
}
```

## 关联API

- [本头文件的接口列表](asc_std_new.md)
