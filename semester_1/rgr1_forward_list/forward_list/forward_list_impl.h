#pragma once

#include <cstdint>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <initializer_list>

class ForwardList {

private:
    class ForwardListIterator;
    class ForwardListConstIterator;

    struct Node {
        int32_t value_;
        Node* next_;

        explicit Node(int value) : value_(value), next_(nullptr) {
        }
    };

    class ForwardListIterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using difference_type = std::ptrdiff_t;
        using value_type = int32_t;
        using pointer = value_type*;
        using reference = value_type&;

        explicit ForwardListIterator(Node* position, bool is_before_begin = false)
            : position_(position), is_before_begin_(is_before_begin) {
        }

        ForwardListIterator& operator++() {  // prefix
            if (is_before_begin_) {
                is_before_begin_ = false;
            }
            else if (position_ != nullptr) {
                position_ = position_->next_;
            }
            return *this;
        }

        ForwardListIterator operator++(int) {  // postfix
            ForwardListIterator retval = *this;
            ++(*this);
            return retval;
        }

        bool operator==(const ForwardListIterator& other) const {
            return position_ == other.position_ && is_before_begin_ == other.is_before_begin_;
        }

        bool operator!=(const ForwardListIterator& other) const {
            return !(*this == other);
        }

        reference operator*() const {
            return position_->value_;
        }

        pointer operator->() const {
            return &position_->value_;
        }

    private:
        Node* position_;
        bool is_before_begin_ = false;
        friend class ForwardListConstIterator;
        friend class ForwardList;
    };

    class ForwardListConstIterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using difference_type = std::ptrdiff_t;
        using value_type = int32_t;
        using pointer = const value_type*;
        using reference = const value_type&;

        explicit ForwardListConstIterator(const Node* position, bool is_before_begin = false)
            : position_(position), is_before_begin_(is_before_begin) {
        }

        ForwardListConstIterator(const ForwardListIterator& other)
            : position_(other.position_), is_before_begin_(other.is_before_begin_) {
        }

        ForwardListConstIterator& operator++() {  // prefix
            if (is_before_begin_) {
                is_before_begin_ = false;
            }
            else if (position_ != nullptr) {
                position_ = position_->next_;
            }
            return *this;
        }

        ForwardListConstIterator operator++(int) {  // postfix
            ForwardListConstIterator retval = *this;
            ++(*this);
            return retval;
        }

        bool operator==(const ForwardListConstIterator& other) const {
            return position_ == other.position_ && is_before_begin_ == other.is_before_begin_;
        }

        bool operator!=(const ForwardListConstIterator& other) const {
            return !(*this == other);
        }

        reference operator*() const {
            return position_->value_;
        }

        pointer operator->() const {
            return &position_->value_;
        }

    private:
        const Node* position_;
        bool is_before_begin_ = false;
        friend class ForwardListIterator;
        friend class ForwardList;
    };

public:
    // aliases
    // TODO: think about ConstIterator
    // (is it exactly ForwardListIterator?)
    using Iterator = ForwardListIterator;
    using ConstIterator = ForwardListConstIterator;

    // iterator methods

    // 1) begin, end: non-const version
    Iterator begin();
    Iterator end();

    // 2) begin, end: const version
    ConstIterator begin() const;
    ConstIterator end() const;

    // 3) cbegin, cend
    ConstIterator cbegin() const;
    ConstIterator cend() const;

    // 4) before_begin, cbefore_begin
    // see https://cppreference.com/cpp/container/forward_list/before_begin
    // for more details
    Iterator before_begin();
    ConstIterator before_begin() const;
    ConstIterator cbefore_begin() const;

    // other methods

    // default constructor
    ForwardList();

    // copy constructor
    ForwardList(const ForwardList&);

    // Constructs a ForwardList with `count` copies of elements with value `value`.
    ForwardList(size_t /*count*/, int32_t /*value*/);

    // Constructs a ForwardList with std::initializer_list<int32_t>
    ForwardList(std::initializer_list<int32_t>);

    // operator= overloading
    ForwardList& operator=(const ForwardList&);

    // destructor
    ~ForwardList();

    // insert new element on the top of the list
    void PushFront(int32_t /*value*/);

    // delete first element of the list
    void PopFront();

    // remove every occurrence of an element in the list
    // whose value equals to param `value`,
    // the remaining elements must stay in the same order
    void Remove(int32_t /*value*/);

    // erases all the elements
    void Clear();

    // find list's element by the `value`
    // returns true, if element exists
    // otherwise, returns false
    bool FindByValue(int32_t /*value*/) const;

    // print list's elements to stream separated by space
    void Print(std::ostream&) const;

    // get first element of the list
    int32_t Front() const;

    // get size of the list
    size_t Size() const;

    // see
    // https://cppreference.com/cpp/container/forward_list/splice_after
    // for more details
    //
    // overload (1)
    void SpliceAfter(ConstIterator /*pos*/, ForwardList& /*other*/);
    // overload (3)
    void SpliceAfter(ConstIterator /*pos*/, ForwardList& /*other*/, ConstIterator /*it*/);
    // overload (5)
    void SpliceAfter(ConstIterator /*pos*/, ForwardList& /*other*/, ConstIterator /*first*/,
        ConstIterator /*last*/);

private:
    // your code goes here
    void CopyFrom(const ForwardList& other);

    Node* head_ = nullptr;
    size_t size_ = 0u;
};
