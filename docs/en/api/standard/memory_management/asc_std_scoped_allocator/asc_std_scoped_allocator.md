# Header asc/std/scoped_allocator

Stores an outer allocator and optional inner allocators. The outer allocator manages storage. Object construction forwards only the arguments supplied by the caller.

## Usage

```cpp
#include <asc/std/scoped_allocator>
```

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::scoped_allocator_adaptor](scoped_allocator_adaptor.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::allocate](scoped_allocator_adaptor_allocate.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::const_pointer](scoped_allocator_adaptor_const_pointer.md) | Compatibility note | Not currently provided separately | See available alternatives on the page | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::const_void_pointer](scoped_allocator_adaptor_const_void_pointer.md) | Compatibility note | Not currently provided separately | See available alternatives on the page | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::construct](scoped_allocator_adaptor_construct.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::deallocate](scoped_allocator_adaptor_deallocate.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::destroy](scoped_allocator_adaptor_destroy.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::difference_type](scoped_allocator_adaptor_difference_type.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::inner_allocator](scoped_allocator_adaptor_inner_allocator.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::inner_allocator_type](scoped_allocator_adaptor_inner_allocator_type.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::is_always_equal](scoped_allocator_adaptor_is_always_equal.md) | Compatibility note | Not currently provided separately | See available alternatives on the page | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::max_size](scoped_allocator_adaptor_max_size.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::`operator=`](scoped_allocator_adaptor_operator_assign.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::outer_allocator](scoped_allocator_adaptor_outer_allocator.md) | Member function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::outer_allocator_type](scoped_allocator_adaptor_outer_allocator_type.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::outer_traits](scoped_allocator_adaptor_outer_traits.md) | Compatibility note | Not currently provided separately | See available alternatives on the page | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::pointer](scoped_allocator_adaptor_pointer.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::propagate_on_container_copy_assignment](scoped_allocator_adaptor_propagate_on_container_copy_assignment.md) | Compatibility note | Not currently provided separately | See available alternatives on the page | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::propagate_on_container_move_assignment](scoped_allocator_adaptor_propagate_on_container_move_assignment.md) | Compatibility note | Not currently provided separately | See available alternatives on the page | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::propagate_on_container_swap](scoped_allocator_adaptor_propagate_on_container_swap.md) | Compatibility note | Not currently provided separately | See available alternatives on the page | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::rebind](scoped_allocator_adaptor_rebind.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::scoped_allocator_adaptor](scoped_allocator_adaptor_scoped_allocator_adaptor.md) | Constructor | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::select_on_container_copy_construction](scoped_allocator_adaptor_select_on_container_copy_construction.md) | Compatibility note | Not currently provided separately | See available alternatives on the page | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::size_type](scoped_allocator_adaptor_size_type.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::value_type](scoped_allocator_adaptor_value_type.md) | Type alias | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::scoped_allocator_adaptor::void_pointer](scoped_allocator_adaptor_void_pointer.md) | Compatibility note | Not currently provided separately | See available alternatives on the page | Ascend 950 |
| [`asc::std::operator==` (scoped_allocator)](operator_equal.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`asc::std::operator!=` (scoped_allocator)](operator_not_equal.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
