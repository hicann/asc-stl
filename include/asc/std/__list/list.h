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

#ifndef asc_stl_lib_guard_std_detail_list_list_h
#define asc_stl_lib_guard_std_detail_list_list_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/__detail/assert.h>
#include <asc/std/__exception/terminate.h>
#include <asc/std/__iterator/iterator_traits.h>
#include <asc/std/__list/node.h>
#include <asc/std/__memory/addressof.h>
#include <asc/std/__memory/pointer_traits.h>
#include <asc/std/__new/nonallocating_new.h>

namespace asc::std {

template <class T, class Allocator>
class list {
    using link = detail::list_link<T>;
    using node = detail::list_node<T>;
    using node_allocator = typename Allocator::template rebind<node>::other;
    using node_pointer = typename node_allocator::pointer;

public:
    using value_type = T;
    using allocator_type = Allocator;
    using size_type = __SIZE_TYPE__;
    using reference = T&;
    using const_reference = const T&;

    class iterator {
    public:
        using iterator_category = bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = __PTRDIFF_TYPE__;
        using pointer = T*;
        using reference = T&;

        asc_stl_lib_host_simt_api iterator() = default;
        asc_stl_lib_host_simt_api explicit iterator(link* current) : current_(current)
        {}
        asc_stl_lib_host_simt_api reference operator*() const
        {
            asc_stl_lib_detail_assert(current_ && current_->next, "list::operator*: invalid iterator");
            return static_cast<node*>(current_)->value;
        }
        asc_stl_lib_host_simt_api pointer operator->() const
        {
            asc_stl_lib_detail_assert(current_ && current_->next, "list::operator->: invalid iterator");
            return ::asc::std::addressof(static_cast<node*>(current_)->value);
        }
        asc_stl_lib_host_simt_api iterator& operator++()
        {
            asc_stl_lib_detail_assert(current_ && current_->next, "list::operator++: invalid iterator");
            current_ = current_->next;
            return *this;
        }
        asc_stl_lib_host_simt_api iterator operator++(int)
        {
            iterator previous = *this;
            ++*this;
            return previous;
        }
        asc_stl_lib_host_simt_api iterator& operator--()
        {
            asc_stl_lib_detail_assert(
                current_ && current_->previous, "list::operator--: iterator cannot be decremented");
            current_ = current_->previous;
            return *this;
        }
        asc_stl_lib_host_simt_api iterator operator--(int)
        {
            iterator previous = *this;
            --*this;
            return previous;
        }
        friend asc_stl_lib_host_simt_api bool operator==(iterator left, iterator right)
        {
            return left.current_ == right.current_;
        }
        friend asc_stl_lib_host_simt_api bool operator!=(iterator left, iterator right)
        {
            return !(left == right);
        }

    private:
        link* current_ = nullptr;
    };

    asc_stl_lib_host_simt_api explicit list(const Allocator& allocator) noexcept : allocator_(allocator)
    {}
    list(const list&) = delete;
    list& operator=(const list&) = delete;
    asc_stl_lib_host_simt_api list(list&& other) noexcept
        : allocator_(other.allocator_), head_(other.head_), end_{other.end_.previous, nullptr}, size_(other.size_)
    {
        if (end_.previous)
            end_.previous->next = &end_;
        other.head_ = nullptr;
        other.end_.previous = nullptr;
        other.size_ = 0;
    }
    asc_stl_lib_host_simt_api list& operator=(list&& other) noexcept
    {
        if (this != &other) {
            clear();
            allocator_ = other.allocator_;
            head_ = other.head_;
            end_.previous = other.end_.previous;
            size_ = other.size_;
            if (end_.previous)
                end_.previous->next = &end_;
            other.head_ = nullptr;
            other.end_.previous = nullptr;
            other.size_ = 0;
        }
        return *this;
    }
    asc_stl_lib_host_simt_api ~list()
    {
        clear();
    }

    asc_stl_lib_host_simt_api bool empty() const noexcept
    {
        return size_ == 0;
    }
    asc_stl_lib_host_simt_api size_type size() const noexcept
    {
        return size_;
    }
    asc_stl_lib_host_simt_api reference front() noexcept
    {
        asc_stl_lib_detail_assert(!empty(), "list::front: empty container");
        return head_->value;
    }
    asc_stl_lib_host_simt_api const_reference front() const noexcept
    {
        asc_stl_lib_detail_assert(!empty(), "list::front: empty container");
        return head_->value;
    }
    asc_stl_lib_host_simt_api reference back() noexcept
    {
        asc_stl_lib_detail_assert(!empty(), "list::back: empty container");
        return static_cast<node*>(end_.previous)->value;
    }
    asc_stl_lib_host_simt_api const_reference back() const noexcept
    {
        asc_stl_lib_detail_assert(!empty(), "list::back: empty container");
        return static_cast<node*>(end_.previous)->value;
    }
    asc_stl_lib_host_simt_api iterator begin() noexcept
    {
        return iterator(head_ ? head_ : &end_);
    }
    asc_stl_lib_host_simt_api iterator end() noexcept
    {
        return iterator(&end_);
    }
    asc_stl_lib_host_simt_api void push_front(const T& value)
    {
        emplace_front(value);
    }
    asc_stl_lib_host_simt_api void push_front(T&& value)
    {
        emplace_front(static_cast<T&&>(value));
    }
    asc_stl_lib_host_simt_api void push_back(const T& value)
    {
        emplace_back(value);
    }
    asc_stl_lib_host_simt_api void push_back(T&& value)
    {
        emplace_back(static_cast<T&&>(value));
    }
    template <class... Args>
    asc_stl_lib_host_simt_api reference emplace_front(Args&&... args)
    {
        node* created = make_node(nullptr, head_ ? head_ : &end_, static_cast<Args&&>(args)...);
        if (head_ != nullptr)
            head_->previous = created;
        else
            end_.previous = created;
        head_ = created;
        ++size_;
        return created->value;
    }
    template <class... Args>
    asc_stl_lib_host_simt_api reference emplace_back(Args&&... args)
    {
        node* created = make_node(end_.previous, &end_, static_cast<Args&&>(args)...);
        if (end_.previous != nullptr)
            end_.previous->next = created;
        else
            head_ = created;
        end_.previous = created;
        ++size_;
        return created->value;
    }
    asc_stl_lib_host_simt_api void pop_front()
    {
        asc_stl_lib_detail_assert(!empty(), "list::pop_front: empty container");
        node* removed = head_;
        head_ = removed->next == &end_ ? nullptr : static_cast<node*>(removed->next);
        if (head_ != nullptr)
            head_->previous = nullptr;
        else
            end_.previous = nullptr;
        destroy_node(removed);
        --size_;
    }
    asc_stl_lib_host_simt_api void pop_back()
    {
        asc_stl_lib_detail_assert(!empty(), "list::pop_back: empty container");
        node* removed = static_cast<node*>(end_.previous);
        end_.previous = removed->previous;
        if (end_.previous != nullptr)
            end_.previous->next = &end_;
        else
            head_ = nullptr;
        destroy_node(removed);
        --size_;
    }
    asc_stl_lib_host_simt_api void clear() noexcept
    {
        while (head_ != nullptr)
            pop_front();
    }

private:
    asc_stl_lib_host_simt_api void raise_allocation_failure() const
    {
#if !asc_stl_lib_detail_device_compilation()
        throw ::std::bad_alloc();
#else
        ::asc::std::terminate();
#endif
    }
    template <class... Args>
    asc_stl_lib_host_simt_api node* make_node(link* before, link* after, Args&&... args)
    {
        node_allocator nodes(allocator_);
        node_pointer created = nodes.allocate(1);
        if (created == nullptr)
            raise_allocation_failure();
        // Links are raw node*: reach through the allocated pointer just for
        // construction and deallocation.
        ::new (static_cast<void*>(::asc::std::to_address(created))) node(before, after, static_cast<Args&&>(args)...);
        return ::asc::std::to_address(created);
    }
    asc_stl_lib_host_simt_api void destroy_node(node* removed)
    {
        node_allocator nodes(allocator_);
        node_pointer storage = ::asc::std::pointer_traits<node_pointer>::pointer_to(*removed);
        removed->~node();
        nodes.deallocate(storage, 1);
    }

    Allocator allocator_;
    node* head_ = nullptr;
    // Relink the last node on move so iterators follow the elements to their new end.
    link end_{nullptr, nullptr};
    size_type size_ = 0;
};

}  // namespace asc::std

#endif  // asc_stl_lib_guard_std_detail_list_list_h
