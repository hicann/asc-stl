# 头文件asc/std/unordered_map

提供基于哈希组织的键值关联容器

## 使用方式

```cpp
#include <asc/std/unordered_map>
```

SIMT 分组算子为每条记录分配独立 GM 行工作区，使用 asc::monotonic_arena 和 asc::arena_allocator 创建容器，合并重复标签。哈希表遍历示例使用与顺序无关的统计量。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::unordered_map](unordered_map.md) | 类模板 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_map::begin](unordered_map_begin.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_map::bucket_count](unordered_map_bucket_count.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_map::clear](unordered_map_clear.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_map::count](unordered_map_count.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_map::empty](unordered_map_empty.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_map::end](unordered_map_end.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_map::find](unordered_map_find.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_map::insert](unordered_map_insert.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_map::iterator](unordered_map_iterator.md) | 类型别名 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_map::`operator=`](unordered_map_operator_assign.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_map::operator\[\]](unordered_map_operator_subscript.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_map::size](unordered_map_size.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_map::size_type](unordered_map_size_type.md) | 类型别名 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_map::unordered_map](unordered_map_unordered_map.md) | 构造函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_map::value_type](unordered_map_value_type.md) | 类型别名 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
