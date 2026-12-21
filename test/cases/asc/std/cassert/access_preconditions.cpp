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

#include <asc/std/bitset>
#include <asc/std/expected>
#include <asc/std/optional>
#include <asc/std/string_view>
#include <cstring>

int main(int argc, char** argv)
{
    namespace s = asc::std;
    using result = s::expected<int, int>;
    const result good(s::in_place, 7);
    result bad(s::unexpect, 9);
    s::optional<int> empty;
    const s::optional<int&> ref;
    s::bitset<3> bits;
    s::string_view text("abc", 3);
    if (argc == 1) {
        bits[2] = true;
        text.remove_prefix(1);
        text.remove_suffix(2);
        constexpr s::string_view zero(nullptr, 0);
        static_assert(zero.empty());
        return !(*good == 7 && bad.error() == 9 && empty.value_or(1) == 1 && !ref && bits[2] && text.empty());
    }
    const char* name = argv[1];
    if (std::strcmp(name, "optional-deref") == 0)
        (void)*empty;
    if (std::strcmp(name, "optional-ref") == 0)
        (void)ref.operator->();
    if (std::strcmp(name, "expected-no-value") == 0)
        (void)bad.operator->();
    if (std::strcmp(name, "expected-no-error") == 0)
        (void)good.error();
    if (std::strcmp(name, "bit-write") == 0)
        bits[bits.size()] = true;
    if (std::strcmp(name, "bit-read") == 0)
        (void)static_cast<const s::bitset<3>&>(bits)[3];
    if (std::strcmp(name, "view-null") == 0)
        (void)s::string_view(nullptr, 1);
    if (std::strcmp(name, "view-index") == 0)
        (void)text[text.size()];
    if (std::strcmp(name, "view-front") == 0)
        (void)s::string_view().front();
    if (std::strcmp(name, "view-back") == 0)
        (void)s::string_view().back();
    if (std::strcmp(name, "view-prefix") == 0)
        text.remove_prefix(4);
    if (std::strcmp(name, "view-suffix") == 0)
        text.remove_suffix(4);
    return 0;
}
