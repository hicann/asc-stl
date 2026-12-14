# Header asc/std/algorithm

Provides standard sequential algorithms such as find, comparison, copy, transform, sort, partition, and set operations.

## Usage

```cpp
#include <asc/std/algorithm>
```

[all_of](all_of.md) validates each detection box, [partition_copy](partition_copy.md) separates candidate groups, and [stable_sort](stable_sort.md) retains the input order of tied priorities. SIMT examples parallelize records and apply each algorithm to the corresponding record.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::adjacent_find](adjacent_find.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::all_of](all_of.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::any_of](any_of.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::binary_search](binary_search.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::clamp](clamp.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::copy](copy.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::copy_backward](copy_backward.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::copy_if](copy_if.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::copy_n](copy_n.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::count](count.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::count_if](count_if.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::equal](equal.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::equal_range](equal_range.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::fill](fill.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::fill_n](fill_n.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::find](find.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::find_end](find_end.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::find_first_of](find_first_of.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::find_if](find_if.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::find_if_not](find_if_not.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::for_each](for_each.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::for_each_n](for_each_n.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::generate](generate.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::generate_n](generate_n.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::includes](includes.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::inplace_merge](inplace_merge.md) | Function template | C++17+ | Host, AI Core SIMD programming | Ascend 950 |
| [asc::std::is_heap](is_heap.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::is_heap_until](is_heap_until.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::is_partitioned](is_partitioned.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::is_permutation](is_permutation.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::is_sorted](is_sorted.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::is_sorted_until](is_sorted_until.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::iter_swap](iter_swap.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::lexicographical_compare](lexicographical_compare.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::lower_bound](lower_bound.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::make_heap](make_heap.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::max](max.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::max_element](max_element.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::merge](merge.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::min](min.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::min_element](min_element.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::minmax](minmax.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::minmax_element](minmax_element.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::mismatch](mismatch.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::move](move.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::move_backward](move_backward.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::next_permutation](next_permutation.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::none_of](none_of.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::nth_element](nth_element.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::partial_sort](partial_sort.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::partial_sort_copy](partial_sort_copy.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::partition](partition.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::partition_copy](partition_copy.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::partition_point](partition_point.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::pop_heap](pop_heap.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::prev_permutation](prev_permutation.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::push_heap](push_heap.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::ranges::find_if](ranges_find_if.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::ranges::find_if_not](ranges_find_if_not.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::ranges::for_each](ranges_for_each.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::ranges::for_each_n](ranges_for_each_n.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::ranges::for_each_n_result](ranges_for_each_n_result.md) | Alias template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::ranges::for_each_result](ranges_for_each_result.md) | Alias template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::ranges::in_fun_result](ranges_in_fun_result.md) | Class template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::ranges::min](ranges_min.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::ranges::min_element](ranges_min_element.md) | Variable | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::remove](remove.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::remove_copy](remove_copy.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::remove_copy_if](remove_copy_if.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::remove_if](remove_if.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::replace](replace.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::replace_copy](replace_copy.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::replace_copy_if](replace_copy_if.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::replace_if](replace_if.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::reverse](reverse.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::reverse_copy](reverse_copy.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::rotate](rotate.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::rotate_copy](rotate_copy.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::sample](sample.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::search](search.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::search_n](search_n.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::set_difference](set_difference.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::set_intersection](set_intersection.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::set_symmetric_difference](set_symmetric_difference.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::set_union](set_union.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::shift_left](shift_left.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::shift_right](shift_right.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::shuffle](shuffle.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::sort](sort.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::sort_heap](sort_heap.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::stable_partition](stable_partition.md) | Function template | C++17+ | Host; Host, AI Core SIMD programming | Ascend 950 |
| [asc::std::stable_sort](stable_sort.md) | Function template | C++17+ | Host, AI Core SIMD programming | Ascend 950 |
| [asc::std::swap_ranges](swap_ranges.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::transform](transform.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::unique](unique.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::unique_copy](unique_copy.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::upper_bound](upper_bound.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::ranges::find](ranges_find.md) | Function object | C++17+ | Host, AI Core SIMD, AI Core SIMT | Ascend 950 |
| [asc::std::ranges::contains](ranges_contains.md) | Function object | C++17+ | Host, AI Core SIMD, AI Core SIMT | Ascend 950 |
| [asc::std::ranges::sort](ranges_sort.md) | Function object | C++17+ | Host, AI Core SIMD, AI Core SIMT | Ascend 950 |
| [asc::std::ranges::fold_left](ranges_fold_left.md) | Function object | C++17+ | Host, AI Core SIMD, AI Core SIMT | Ascend 950 |
| [asc::std::ranges::copy](ranges_copy.md) | Function object | C++17+ | Host, AI Core SIMD, AI Core SIMT | Ascend 950 |
| [asc::std::ranges::copy_if](ranges_copy_if.md) | Function object | C++17+ | Host, AI Core SIMD, AI Core SIMT | Ascend 950 |
| [asc::std::ranges::remove_copy_if](ranges_remove_copy_if.md) | Function object | C++17+ | Host, AI Core SIMD, AI Core SIMT | Ascend 950 |
| [asc::std::ranges::fill](ranges_fill.md) | Function object | C++17+ | Host, AI Core SIMD, AI Core SIMT | Ascend 950 |
| [asc::std::ranges::transform](ranges_transform.md) | Function object | C++17+ | Host, AI Core SIMD, AI Core SIMT | Ascend 950 |
| [asc::std::ranges::partition_copy](ranges_partition_copy.md) | Function object | C++17+ | Host, AI Core SIMD, AI Core SIMT | Ascend 950 |
| [asc::std::ranges::remove_if](ranges_remove_if.md) | Function object | C++17+ | Host, AI Core SIMD, AI Core SIMT | Ascend 950 |
| [asc::std::ranges::in_out_result](in_out_result.md) | Class template | C++17+ | Host, AI Core SIMD, AI Core SIMT | Ascend 950 |
| [asc::std::ranges::in_out_out_result](in_out_out_result.md) | Class template | C++17+ | Host, AI Core SIMD, AI Core SIMT | Ascend 950 |
| [asc::std::ranges::in_in_out_result](in_in_out_result.md) | Class template | C++17+ | Host, AI Core SIMD, AI Core SIMT | Ascend 950 |
| [asc::std::ranges::copy_result](copy_result.md) | Alias template | C++17+ | Host, AI Core SIMD, AI Core SIMT | Ascend 950 |
| [asc::std::ranges::copy_if_result](copy_if_result.md) | Alias template | C++17+ | Host, AI Core SIMD, AI Core SIMT | Ascend 950 |
| [asc::std::ranges::remove_copy_if_result](remove_copy_if_result.md) | Alias template | C++17+ | Host, AI Core SIMD, AI Core SIMT | Ascend 950 |
| [asc::std::ranges::unary_transform_result](unary_transform_result.md) | Alias template | C++17+ | Host, AI Core SIMD, AI Core SIMT | Ascend 950 |
| [asc::std::ranges::binary_transform_result](binary_transform_result.md) | Alias template | C++17+ | Host, AI Core SIMD, AI Core SIMT | Ascend 950 |
| [asc::std::ranges::partition_copy_result](partition_copy_result.md) | Alias template | C++17+ | Host, AI Core SIMD, AI Core SIMT | Ascend 950 |
