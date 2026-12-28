/*
 * Copyright 2026 湖北多样性算力应用创新研究院 (Hubei Institute for Heterogeneous Computing Applications)
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <iterator>
#include <type_traits>

#include "../../../support/w09_w10_semantics.h"

using strided_pointer = asc::strided_iterator<int*>;
static_assert(std::is_same<typename std::iterator_traits<strided_pointer>::value_type, int>::value, "");
static_assert(std::is_same<typename std::iterator_traits<strided_pointer>::iterator_category,
                  std::random_access_iterator_tag>::value,
    "");
#if asc_stl_lib_detail_has_cxx20()
static_assert(std::random_access_iterator<strided_pointer>);
#endif

template <class Left, class Right, class = void>
struct has_common_ref : std::false_type {};
template <class Left, class Right>
struct has_common_ref<Left, Right, asc::std::void_t<asc::std::common_reference_t<Left, Right>>> : std::true_type {};

using zip_ref_1 = typename asc::zip_iterator<int*>::reference;
using zip_ref_2 = typename asc::zip_iterator<int*, double*>::reference;
static_assert(has_common_ref<zip_ref_1, asc::std::tuple<int>>::value, "");
static_assert(!has_common_ref<zip_ref_1, asc::std::tuple<int, double>>::value, "");
static_assert(!has_common_ref<asc::std::tuple<int, double>, zip_ref_1>::value, "");
static_assert(!has_common_ref<zip_ref_2, asc::std::tuple<int>>::value, "");
static_assert(!has_common_ref<asc::std::tuple<int>, zip_ref_2>::value, "");
static_assert(!has_common_ref<zip_ref_1, zip_ref_2>::value, "");
static_assert(!has_common_ref<zip_ref_2, zip_ref_1>::value, "");

int main()
{
    int values[] = {4, 5};
    const strided_pointer bound(values, 2);
    if (bound.base() != values || *(bound + 1) != 5 || (bound + 2).base() != values)
        return 1;
    return asc_stl_w09_w10_test::evaluate_iterator();
}
