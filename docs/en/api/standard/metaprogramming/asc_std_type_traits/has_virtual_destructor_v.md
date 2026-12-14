# asc::std::has_virtual_destructor_v

## Product Support

<!-- npu="950" id1 -->
- Ascend 950PR&950DT series products: Supported
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3 series products: Not supported
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2 series products: Not supported
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2 inference products: Not supported
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas inference series products AI Core: Not supported
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas inference series products Vector Core: Not supported
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas training series products: Not supported
<!-- end id7 -->

## Description

Header: `<asc/std/type_traits>`.

`asc::std::has_virtual_destructor_v` determines at compile time whether a type has a virtual destructor, providing the result as a bool variable template.

Standard semantics reference: [cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits).

## Declaration

The following declaration summary uses the `value` of the public trait class to express the equivalent constant value.

```cpp
namespace asc::std {
template<class T>
inline constexpr bool has_virtual_destructor_v = has_virtual_destructor<T>::value;
} // namespace asc::std
```

## Constraints

- Provides the trait class and the _v helper form.

## Example

### Host programming: Manage Host calibration policies

Check the policy interface before building the operator on the Host, then invoke a concrete calibration policy through its base.

```cpp
#include <asc/std/type_traits>

struct Policy {
    virtual ~Policy() = default;
    virtual int apply(int x) const = 0;
};

bool verify_example()
{
    struct Cache final : Policy {
        explicit Cache(int& count) : destroyed(&count) {}
        ~Cache() override { ++*destroyed; }
        int apply(int x) const override { return x; }
        int* destroyed;
    };
    static_assert(asc::std::has_virtual_destructor_v<Policy>);
    int destroyed = 0;
    Policy* cached = new Cache(destroyed);
    const int output = cached->apply(7);
    delete cached;
    return output == 7 && destroyed == 1;
}
```

## Related APIs

- [API list for this header](asc_std_type_traits.md)
