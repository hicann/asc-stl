# asc::std::inplace_vector::emplace_back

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

头文件为 `<asc/std/inplace_vector>`。

`asc::std::inplace_vector::emplace_back` 在尾部直接以转发的参数构造一个元素。

## 函数原型

所属类型为 [`inplace_vector<T, Capacity>`](inplace_vector.md)。下列声明位于类内。

```cpp
template<class... Args>
constexpr reference emplace_back(Args&&... args);
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `args` | 输入 | 转发给 `T` 构造函数的参数包，可以为空。 |

## 返回值说明

返回新元素的引用 `T&`。

## 约束说明

- 从 C++17 起，仅在开启异常且能使用系统 `<stdexcept>` 的纯 Host 编译单元中提供。请勿定义 `asc_stl_lib_disable_exceptions`。freestanding 模式、AI Core SIMD、纯 SIMT 和毕昇混合编译单元均不提供此成员。
- `T` 必须能由传入的参数构造。容量已满时抛出 `std::bad_alloc`，不构造新元素。
- 构造失败时异常向上传播，容器长度不增加。追加成功后，已有元素的引用和迭代器保持有效，原来的尾后迭代器失效。

## 调用示例

用行号和长度构造一个分块，再通过返回的引用把长度从 16 改为 20。

```cpp
#include <asc/std/inplace_vector>

struct Tile {
    int row;
    int length;
    Tile(int r, int n) : row(r), length(n)
    {}
};

int main()
{
    asc::std::inplace_vector<Tile, 2> tiles;
    auto& last = tiles.emplace_back(3, 16);
    last.length += 4;
    return tiles.size() == 1 && tiles[0].row == 3 && tiles[0].length == 20 ? 0 : 1;
}
```

## 关联API

- [`try_emplace_back`](inplace_vector_try_emplace_back.md)
- [`asc::std::inplace_vector`](inplace_vector.md)
- [本头文件的接口列表](asc_std_inplace_vector.md)
