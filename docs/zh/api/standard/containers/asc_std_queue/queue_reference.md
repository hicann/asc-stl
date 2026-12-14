# asc::std::queue::reference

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

`asc::std::queue::reference`标识可写元素引用类型。

标准语义参考：[cppreference `queue`](https://en.cppreference.com/w/cpp/header/queue)。

## 声明

所属类型：[`asc::std::queue`](queue.md)。

```cpp
// asc::std::queue 类内的声明节选；模板形参和其他成员由所属类提供。
using reference = typename Container::reference;
```

## 约束说明

- 类型取自Container的同名成员；引用仅在底层元素仍存活且未按Container规则失效时有效。

## 调用示例

每线程调度最多 4 个分块。忽略编号 0；负编号取绝对值。本页按先入先出派发。把边界任务重映射到编号加 10 的后处理阶段，再通过只读容器回读。 三行 [2,5,0,3]、[0,0,0,0]、[-4,1,0,0] 的输出为 [12, 0, 14]。

```cpp
#include <asc/std/queue>
#include <asc/std/cstddef>
#include <asc/std/inplace_vector>

struct TileBuffer : asc::std::inplace_vector<int, 4> {
    CANN_ASC_STL_API void push_back(int tile) { unchecked_push_back(tile); }
    CANN_ASC_STL_API int& emplace_back(int tile) { return unchecked_emplace_back(tile); }
    CANN_ASC_STL_API void pop_front() { erase(begin()); }
};
using Tasks = asc::std::queue<int, TileBuffer>;

__global__ void dispatch_queue_reference(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    Tasks tasks;
    for (unsigned c = 0; c < 4; ++c) {
        const int tile = input[4 * row + c];
        if (tile > 0) {
            tasks.push(tile);
        } else if (tile < 0) {
            tasks.push(-tile);
        }
    }
    if (tasks.empty()) {
        output[row] = 0;
        return;
    }
    Tasks::reference id = tasks.front();
    id += 10;
    const Tasks& ready = tasks;
    output[row] = ready.front();
}
```

## 关联API

- [`asc::std::queue`](queue.md)
- [本头文件的接口列表](asc_std_queue.md)
