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

#include <asc/functional>
#include <asc/iterator>

#include "../../test/support/iterator_adaptors.h"

#ifndef asc_stl_lib_experimental_iterator
#error "Expected the experimental <asc/iterator>"
#endif

#ifndef asc_stl_lib_experimental_functional_zip_function_h
#error "Expected the shared experimental tuple adapter"
#endif

namespace {

struct constant_write {
    template <class T>
    constexpr int operator()(const T&) const noexcept
    {
        return 55;
    }
};

using constant = asc::constant_iterator<int>;
using counting = asc::counting_iterator<unsigned char>;
using zipped = asc::zip_iterator<int*, int*>;
static_assert(asc::std::is_same_v<constant::iterator_category, asc::std::input_iterator_tag>);
static_assert(asc::std::is_same_v<counting::iterator_category, asc::std::input_iterator_tag>);
static_assert(asc::std::is_same_v<zipped::iterator_category, asc::std::input_iterator_tag>);
static_assert(*asc::make_counting_iterator(static_cast<unsigned char>(255)) == 255);

bool compare_and_write()
{
    int left[]{10, 20};
    int right[]{30, 40};
    const auto current = asc::make_zip_iterator(left, right);
    const auto different_second = asc::make_zip_iterator(left, right + 1);
    if (current == different_second || current + 1 != asc::make_zip_iterator(left + 1, right + 1)) {
        return false;
    }

    auto writer = asc::make_transform_output_iterator(left, constant_write{});
    using proxy = decltype(*writer);
    static_assert(!asc::std::is_assignable_v<proxy&, proxy&>);
    static_assert(!asc::std::is_assignable_v<proxy&, const proxy&>);
    auto saved = *writer++;
    saved = 1;
    return left[0] == 55 && left[1] == 20;
}

}  // namespace

int main()
{
    const int shared_contracts = asc_stl_iterator_test::evaluate();
    return shared_contracts != 0 ? shared_contracts : (compare_and_write() ? 0 : 90);
}
