# asc::std::priority_queue::priority_queue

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

头文件路径为：`<asc/std/queue>`。

`asc::std::priority_queue::priority_queue`按本页所列构造形态初始化`priority_queue`对象。

标准语义参考：[cppreference `queue`](https://en.cppreference.com/w/cpp/header/queue)。

## 函数原型

所属类型：[`priority_queue`](priority_queue.md)。编译器生成的复制/移动特殊成员是否可用取决于Container及比较器；没有allocator或迭代器范围构造入口。

### 原型1

```cpp
constexpr priority_queue() = default;
```

### 原型2

```cpp
constexpr explicit priority_queue(const Compare& compare);
```

### 原型3

```cpp
constexpr priority_queue(const Compare& compare, const Container& container);
```

## 参数说明

### 原型1的参数

无参数。

### 原型2的参数

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `compare` | 输入 | 保存的严格弱序比较器；此形式默认构造底层Container。 |

### 原型3的参数

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `compare` | 输入 | 保存的严格弱序比较器。 |
| `container` | 输入 | 复制为底层存储的容器；构造时按compare重新建立堆序。 |

## 返回值说明

无返回值。

## 约束说明

- 默认形式要求Container和Compare可默认构造；Compare形式要求Container可默认构造。
- Compare与Container形式复制两者并重建堆；比较器须满足严格弱序。
- Device使用的Container、元素操作及Compare须可在对应执行位置调用并满足其非抛出要求；Host的异常行为遵循所调用对象，未额外声明noexcept时不承诺不抛出。

## 调用示例

每线程调度最多 4 个分块。忽略编号 0；负编号取绝对值。本页按大编号优先派发。先装载底层定长序列，再从该序列构造派发器并读取首项。 三行 [2,5,0,3]、[0,0,0,0]、[-4,1,0,0] 的输出为 [5, 0, 4]。

```cpp
#include <asc/std/queue>
#include <asc/std/cstddef>
#include <asc/std/inplace_vector>

struct TileBuffer : asc::std::inplace_vector<int, 4> {
    CANN_ASC_STL_API void push_back(int tile) { unchecked_push_back(tile); }
    CANN_ASC_STL_API int& emplace_back(int tile) { return unchecked_emplace_back(tile); }
};
using Tasks = asc::std::priority_queue<int, TileBuffer>;

__global__ void dispatch_priority_queue_priority_queue(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    Tasks::container_type staged;
    for (unsigned c = 0; c < 4; ++c) {
        const int tile = input[4 * row + c];
        if (tile > 0) {
            staged.push_back(tile);
        } else if (tile < 0) {
            staged.push_back(-tile);
        }
    }
    Tasks ready(Tasks::value_compare{}, staged);
    output[row] = ready.empty() ? 0 : ready.top();
}
```

## 关联API

- [本头文件的接口列表](asc_std_queue.md)
