# Header asc/std/atomic

Provides atomic reads and writes, exchange, compare-exchange, and standard memory order control

See [atomic_ref members](atomic_ref.md) for construction, assignment, `is_lock_free`, `load`, `store`, `exchange`, `compare_exchange_strong`, `compare_exchange_weak`, `fetch_add` and `fetch_sub`.

## Memory order preconditions

- `atomic::load`, `atomic_ref::load` and `atomic_flag::test` reject `memory_order_release` and `memory_order_acq_rel`.
- `atomic::store`, `atomic_ref::store` and `atomic_flag::clear` reject `memory_order_consume`, `memory_order_acquire` and `memory_order_acq_rel`.
- Explicit compare-exchange failure orders exclude `memory_order_release` and `memory_order_acq_rel`. The single-order overloads map these two orders to `memory_order_relaxed` and `memory_order_acquire`, respectively, on failure. Other orders stay unchanged.

The corresponding free functions follow the same rules. On Host, define `asc_stl_lib_enable_host_assertions` or `asc_stl_lib_enable_assertions` to check these conditions before the atomic operation and terminate on violations. The preconditions apply even with checks off. Pure SIMT retains its unconditional checks.

## Usage

```cpp
#include <asc/std/atomic>
```

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc_stl_lib_atomic_bool_lock_free](asc_stl_lib_atomic_bool_lock_free.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_atomic_char16_t_lock_free](asc_stl_lib_atomic_char16_t_lock_free.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_atomic_char32_t_lock_free](asc_stl_lib_atomic_char32_t_lock_free.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_atomic_char8_t_lock_free](asc_stl_lib_atomic_char8_t_lock_free.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_atomic_char_lock_free](asc_stl_lib_atomic_char_lock_free.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_atomic_flag_init](asc_stl_lib_atomic_flag_init.md) | Macro | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_atomic_int_lock_free](asc_stl_lib_atomic_int_lock_free.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_atomic_llong_lock_free](asc_stl_lib_atomic_llong_lock_free.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_atomic_long_lock_free](asc_stl_lib_atomic_long_lock_free.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_atomic_pointer_lock_free](asc_stl_lib_atomic_pointer_lock_free.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_atomic_short_lock_free](asc_stl_lib_atomic_short_lock_free.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_atomic_var_init](asc_stl_lib_atomic_var_init.md) | Macro | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc_stl_lib_atomic_wchar_t_lock_free](asc_stl_lib_atomic_wchar_t_lock_free.md) | Macro | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic](atomic.md) | Class template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic::atomic](atomic_atomic.md) | Constructor | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic::compare_exchange_strong](atomic_compare_exchange_strong_member_function.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic::compare_exchange_weak](atomic_compare_exchange_weak_member_function.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic::exchange](atomic_exchange_member_function.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic::fetch_add](atomic_fetch_add_member_function.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic::fetch_and](atomic_fetch_and_member_function.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic::fetch_or](atomic_fetch_or_member_function.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic::fetch_sub](atomic_fetch_sub_member_function.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic::fetch_xor](atomic_fetch_xor_member_function.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic::is_always_lock_free](atomic_is_always_lock_free.md) | Variable | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic::is_lock_free](atomic_is_lock_free_member_function.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic::load](atomic_load_member_function.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic::operator T](atomic_operator_t.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic::operator=](atomic_operator_assign.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic::storage_type](atomic_storage_type.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic::store](atomic_store_member_function.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic::value_type](atomic_value_type.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_bool](atomic_bool.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_char](atomic_char.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_char16_t](atomic_char16_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_char32_t](atomic_char32_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_char8_t](atomic_char8_t.md) | Type alias | C++20+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_compare_exchange_strong](atomic_compare_exchange_strong_function_template.md) | Function template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_compare_exchange_strong_explicit](atomic_compare_exchange_strong_explicit.md) | Function template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_compare_exchange_weak](atomic_compare_exchange_weak_function_template.md) | Function template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_compare_exchange_weak_explicit](atomic_compare_exchange_weak_explicit.md) | Function template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_exchange](atomic_exchange_function_template.md) | Function template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_exchange_explicit](atomic_exchange_explicit.md) | Function template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_fetch_add](atomic_fetch_add_function_template.md) | Function template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_fetch_add_explicit](atomic_fetch_add_explicit.md) | Function template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_fetch_and](atomic_fetch_and_function_template.md) | Function template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_fetch_and_explicit](atomic_fetch_and_explicit.md) | Function template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_fetch_or](atomic_fetch_or_function_template.md) | Function template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_fetch_or_explicit](atomic_fetch_or_explicit.md) | Function template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_fetch_sub](atomic_fetch_sub_function_template.md) | Function template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_fetch_sub_explicit](atomic_fetch_sub_explicit.md) | Function template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_fetch_xor](atomic_fetch_xor_function_template.md) | Function template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_fetch_xor_explicit](atomic_fetch_xor_explicit.md) | Function template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_flag](atomic_flag.md) | Class | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_flag::atomic_flag](atomic_flag_atomic_flag.md) | Constructor | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_flag::clear](atomic_flag_clear_member_function.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_flag::test](atomic_flag_test_member_function.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_flag::test_and_set](atomic_flag_test_and_set_member_function.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_flag_clear](atomic_flag_clear_function.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_flag_clear_explicit](atomic_flag_clear_explicit.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_flag_test](atomic_flag_test_function.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_flag_test_and_set](atomic_flag_test_and_set_function.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_flag_test_and_set_explicit](atomic_flag_test_and_set_explicit.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_flag_test_explicit](atomic_flag_test_explicit.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_init](atomic_init.md) | Function template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_int](atomic_int.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_int16_t](atomic_int16_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_int32_t](atomic_int32_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_int64_t](atomic_int64_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_int8_t](atomic_int8_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_int_fast16_t](atomic_int_fast16_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_int_fast32_t](atomic_int_fast32_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_int_fast64_t](atomic_int_fast64_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_int_fast8_t](atomic_int_fast8_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_int_least16_t](atomic_int_least16_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_int_least32_t](atomic_int_least32_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_int_least64_t](atomic_int_least64_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_int_least8_t](atomic_int_least8_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_intmax_t](atomic_intmax_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_intptr_t](atomic_intptr_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_is_lock_free](atomic_is_lock_free_function_template.md) | Function template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_llong](atomic_llong.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_load](atomic_load_function_template.md) | Function template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_load_explicit](atomic_load_explicit.md) | Function template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_long](atomic_long.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_ptrdiff_t](atomic_ptrdiff_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_ref](atomic_ref.md) | Class template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_ref::fetch_and](atomic_ref_fetch_and.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_ref::fetch_or](atomic_ref_fetch_or.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_ref::fetch_xor](atomic_ref_fetch_xor.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_ref::operator=](atomic_ref_operator_assign.md) | Member function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_schar](atomic_schar.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_short](atomic_short.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_signed_lock_free](atomic_signed_lock_free.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_size_t](atomic_size_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_store](atomic_store_function_template.md) | Function template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_store_explicit](atomic_store_explicit.md) | Function template | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_thread_fence](atomic_thread_fence.md) | Function | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_uchar](atomic_uchar.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_uint](atomic_uint.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_uint16_t](atomic_uint16_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_uint32_t](atomic_uint32_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_uint64_t](atomic_uint64_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_uint8_t](atomic_uint8_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_uint_fast16_t](atomic_uint_fast16_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_uint_fast32_t](atomic_uint_fast32_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_uint_fast64_t](atomic_uint_fast64_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_uint_fast8_t](atomic_uint_fast8_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_uint_least16_t](atomic_uint_least16_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_uint_least32_t](atomic_uint_least32_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_uint_least64_t](atomic_uint_least64_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_uint_least8_t](atomic_uint_least8_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_uintmax_t](atomic_uintmax_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_uintptr_t](atomic_uintptr_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_ullong](atomic_ullong.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_ulong](atomic_ulong.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_unsigned_lock_free](atomic_unsigned_lock_free.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_ushort](atomic_ushort.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::atomic_wchar_t](atomic_wchar_t.md) | Type alias | C++17+ | Host, AI Core SIMT programming | Ascend 950 |
| [asc::std::kill_dependency](kill_dependency.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::memory_order](memory_order.md) | Enum | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::memory_order_acq_rel](memory_order_acq_rel.md) | Enumerator | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::memory_order_acquire](memory_order_acquire.md) | Enumerator | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::memory_order_consume](memory_order_consume.md) | Enumerator | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::memory_order_relaxed](memory_order_relaxed.md) | Enumerator | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::memory_order_release](memory_order_release.md) | Enumerator | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::memory_order_seq_cst](memory_order_seq_cst.md) | Enumerator | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
