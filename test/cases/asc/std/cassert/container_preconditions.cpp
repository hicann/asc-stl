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

#include <asc/std/deque>
#include <asc/std/forward_list>
#include <asc/std/inplace_vector>
#include <asc/std/list>
#include <asc/std/queue>
#include <asc/std/stack>
#include <asc/std/string>
#include <asc/std/vector>
#include <cstring>

#include "../../../../support/fixed_sequence.h"
#include "../../../../support/inline_arena_allocator.h"

namespace s = asc::std;
using allocator = asc_stl_test::inline_arena_allocator<int>;
using char_allocator = asc_stl_test::inline_arena_allocator<char>;
using sequence = asc_stl_test::fixed_sequence<int, 4>;

int main(int argc, char** argv)
{
    static_assert(CANN_ASC_STL_DETAIL_ASSERTIONS_ENABLED == asc_stl_lib_test_expect_check);
    asc_stl_test::inline_arena arena{};
    s::vector<int, allocator> v{allocator(&arena)};
    s::deque<int, allocator> d{allocator(&arena)};
    s::list<int, allocator> l{allocator(&arena)};
    s::forward_list<int, allocator> f{allocator(&arena)};
    s::basic_string<char, s::char_traits<char>, char_allocator> text{char_allocator(&arena)};
    s::inplace_vector<int, 1> small;
    s::inplace_vector<int, 0> zero;
    s::stack<int, sequence> stack;
    s::queue<int, sequence> queue;
    s::priority_queue<int, sequence> heap;
    const auto& cv = v;
    const auto& cd = d;
    const auto& cl = l;
    const auto& cf = f;
    const auto& ct = text;
    const auto& cs = small;
    const auto& cstack = stack;
    const auto& cqueue = queue;

    // The custom adaptor storage deliberately has no checks of its own.
#define asc_stl_lib_test_check_invalid(operation)  \
    if (::std::strcmp(argv[1], #operation) == 0) { \
        static_cast<void>(operation);              \
        return 2;                                  \
    }
    if (argc > 1) {
        asc_stl_lib_test_check_invalid(v.front());
        asc_stl_lib_test_check_invalid(cv.front());
        asc_stl_lib_test_check_invalid(v.back());
        asc_stl_lib_test_check_invalid(cv.back());
        asc_stl_lib_test_check_invalid(v.pop_back());
        asc_stl_lib_test_check_invalid(d.front());
        asc_stl_lib_test_check_invalid(cd.front());
        asc_stl_lib_test_check_invalid(d.back());
        asc_stl_lib_test_check_invalid(cd.back());
        asc_stl_lib_test_check_invalid(d.pop_front());
        asc_stl_lib_test_check_invalid(d.pop_back());
        asc_stl_lib_test_check_invalid(l.front());
        asc_stl_lib_test_check_invalid(cl.front());
        asc_stl_lib_test_check_invalid(l.back());
        asc_stl_lib_test_check_invalid(cl.back());
        asc_stl_lib_test_check_invalid(l.pop_front());
        asc_stl_lib_test_check_invalid(l.pop_back());
        asc_stl_lib_test_check_invalid(*l.end());
        asc_stl_lib_test_check_invalid(++l.end());
        asc_stl_lib_test_check_invalid(--l.end());
        asc_stl_lib_test_check_invalid(f.front());
        asc_stl_lib_test_check_invalid(cf.front());
        asc_stl_lib_test_check_invalid(f.pop_front());
        asc_stl_lib_test_check_invalid(*f.end());
        asc_stl_lib_test_check_invalid(++f.end());
        asc_stl_lib_test_check_invalid(text.front());
        asc_stl_lib_test_check_invalid(ct.front());
        asc_stl_lib_test_check_invalid(text.back());
        asc_stl_lib_test_check_invalid(ct.back());
        asc_stl_lib_test_check_invalid(small.front());
        asc_stl_lib_test_check_invalid(cs.front());
        asc_stl_lib_test_check_invalid(small.back());
        asc_stl_lib_test_check_invalid(cs.back());
        asc_stl_lib_test_check_invalid(small.pop_back());
        asc_stl_lib_test_check_invalid(zero.unchecked_push_back(1));
        asc_stl_lib_test_check_invalid(stack.top());
        asc_stl_lib_test_check_invalid(cstack.top());
        asc_stl_lib_test_check_invalid(stack.pop());
        asc_stl_lib_test_check_invalid(queue.front());
        asc_stl_lib_test_check_invalid(cqueue.front());
        asc_stl_lib_test_check_invalid(queue.back());
        asc_stl_lib_test_check_invalid(cqueue.back());
        asc_stl_lib_test_check_invalid(queue.pop());
        asc_stl_lib_test_check_invalid(heap.top());
        asc_stl_lib_test_check_invalid(heap.pop());
    }

    if (ct[0] != '\0' || text[0] != '\0' || zero.try_push_back(1) || zero.try_emplace_back(2))
        return 3;
    v.push_back(3);
    d.push_front(4);
    l.push_back(5);
    f.push_front(6);
    text.push_back('a');
    small.unchecked_emplace_back(7);
    if (argc > 1) {
        asc_stl_lib_test_check_invalid(v[1]);
        asc_stl_lib_test_check_invalid(cv[1]);
        asc_stl_lib_test_check_invalid(d[1]);
        asc_stl_lib_test_check_invalid(cd[1]);
        asc_stl_lib_test_check_invalid(d.begin()[1]);
        asc_stl_lib_test_check_invalid(--l.begin());
        asc_stl_lib_test_check_invalid(text[2]);
        asc_stl_lib_test_check_invalid(ct[2]);
        asc_stl_lib_test_check_invalid(small[1]);
        asc_stl_lib_test_check_invalid(cs[1]);
        asc_stl_lib_test_check_invalid(small.unchecked_emplace_back(8));
        asc_stl_lib_test_check_invalid(small.erase(small.end()));
        asc_stl_lib_test_check_invalid(small.erase(small.end(), small.begin()));
        return 4;
    }
#undef asc_stl_lib_test_check_invalid
    if (cv.front() != 3 || v.back() != 3 || cv[0] != 3 || cd.front() != 4 || d.back() != 4 || d.begin()[0] != 4 ||
        cl.front() != 5 || l.back() != 5 || *--l.end() != 5 || cf.front() != 6 || ct[ct.size()] != '\0' ||
        text[text.size()] != '\0' || ct.front() != 'a' || text.back() != 'a' || cs[0] != 7 ||
        small.try_emplace_back(8) || small.try_push_back(9))
        return 5;
    if (small.erase(small.end(), small.end()) != small.end() || small.size() != 1)
        return 6;
    stack.push(8);
    queue.push(9);
    heap.push(10);
    if (cstack.top() != 8 || cqueue.front() != 9 || queue.back() != 9 || heap.top() != 10)
        return 7;
    stack.pop();
    queue.pop();
    heap.pop();
    v.pop_back();
    d.pop_front();
    l.pop_back();
    f.pop_front();
    text.clear();
    small.pop_back();
    return v.empty() && d.empty() && l.empty() && f.empty() && ct[0] == '\0' && small.empty() && stack.empty() &&
            queue.empty() && heap.empty() ?
        0 :
        8;
}
