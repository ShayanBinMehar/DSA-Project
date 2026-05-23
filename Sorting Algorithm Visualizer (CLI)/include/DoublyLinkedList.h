#pragma once

#include <cstddef>
#include <iterator>
#include <stdexcept>
#include <utility>

namespace dsa_lab {

template <typename T>
class DoublyLinkedList {
private:
    struct Node {
        T value;
        Node* prev;
        Node* next;
        explicit Node(const T& val) : value(val), prev(nullptr), next(nullptr) {}
    };

public:
    class iterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        iterator() : node_(nullptr) {}
        explicit iterator(Node* node) : node_(node) {}

        reference operator*() const { return node_->value; }
        pointer operator->() const { return &node_->value; }

        iterator& operator++() {
            node_ = node_->next;
            return *this;
        }
        iterator operator++(int) {
            iterator temp(*this);
            ++(*this);
            return temp;
        }
        iterator& operator--() {
            node_ = node_->prev;
            return *this;
        }
        iterator operator--(int) {
            iterator temp(*this);
            --(*this);
            return temp;
        }

        friend bool operator==(const iterator& lhs, const iterator& rhs) { return lhs.node_ == rhs.node_; }
        friend bool operator!=(const iterator& lhs, const iterator& rhs) { return !(lhs == rhs); }

        Node* raw() const { return node_; }

    private:
        Node* node_;
    };

    class const_iterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        const_iterator() : node_(nullptr) {}
        explicit const_iterator(const Node* node) : node_(node) {}
        const_iterator(const iterator& it) : node_(it.raw()) {}

        reference operator*() const { return node_->value; }
        pointer operator->() const { return &node_->value; }

        const_iterator& operator++() {
            node_ = node_->next;
            return *this;
        }
        const_iterator operator++(int) {
            const_iterator temp(*this);
            ++(*this);
            return temp;
        }
        const_iterator& operator--() {
            node_ = node_->prev;
            return *this;
        }
        const_iterator operator--(int) {
            const_iterator temp(*this);
            --(*this);
            return temp;
        }

        friend bool operator==(const const_iterator& lhs, const const_iterator& rhs) { return lhs.node_ == rhs.node_; }
        friend bool operator!=(const const_iterator& lhs, const const_iterator& rhs) { return !(lhs == rhs); }

    private:
        const Node* node_;
    };

    using value_type = T;

    DoublyLinkedList() : head_(nullptr), tail_(nullptr), size_(0) {}

    DoublyLinkedList(const DoublyLinkedList& other) : DoublyLinkedList() {
        for (const auto& value : other) {
            push_back(value);
        }
    }

    DoublyLinkedList(DoublyLinkedList&& other) noexcept
        : head_(other.head_), tail_(other.tail_), size_(other.size_) {
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size_ = 0;
    }

    DoublyLinkedList& operator=(const DoublyLinkedList& other) {
        if (this == &other) {
            return *this;
        }
        DoublyLinkedList temp(other);
        swap(temp);
        return *this;
    }

    DoublyLinkedList& operator=(DoublyLinkedList&& other) noexcept {
        if (this == &other) {
            return *this;
        }
        clear();
        head_ = other.head_;
        tail_ = other.tail_;
        size_ = other.size_;
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size_ = 0;
        return *this;
    }

    ~DoublyLinkedList() { clear(); }

    void push_back(const T& value) {
        Node* node = new Node(value);
        if (!tail_) {
            head_ = tail_ = node;
        } else {
            tail_->next = node;
            node->prev = tail_;
            tail_ = node;
        }
        ++size_;
    }

    void push_front(const T& value) {
        Node* node = new Node(value);
        if (!head_) {
            head_ = tail_ = node;
        } else {
            node->next = head_;
            head_->prev = node;
            head_ = node;
        }
        ++size_;
    }

    iterator insert(iterator pos, const T& value) {
        if (pos == begin()) {
            push_front(value);
            return begin();
        }
        if (pos == end()) {
            push_back(value);
            return iterator(tail_);
        }

        Node* current = pos.raw();
        Node* previous = current->prev;
        Node* node = new Node(value);
        node->prev = previous;
        node->next = current;
        previous->next = node;
        current->prev = node;
        ++size_;
        return iterator(node);
    }

    iterator erase(iterator pos) {
        if (pos == end()) {
            throw std::out_of_range("cannot erase end iterator");
        }

        Node* node = pos.raw();
        Node* next = node->next;
        Node* prev = node->prev;

        if (node == head_) {
            head_ = next;
        }
        if (node == tail_) {
            tail_ = prev;
        }
        if (prev) {
            prev->next = next;
        }
        if (next) {
            next->prev = prev;
        }
        delete node;
        --size_;
        return iterator(next);
    }

    void pop_back() {
        if (!tail_) {
            throw std::out_of_range("pop_back on empty list");
        }
        erase(iterator(tail_));
    }

    void pop_front() {
        if (!head_) {
            throw std::out_of_range("pop_front on empty list");
        }
        erase(iterator(head_));
    }

    void clear() noexcept {
        Node* current = head_;
        while (current) {
            Node* next = current->next;
            delete current;
            current = next;
        }
        head_ = nullptr;
        tail_ = nullptr;
        size_ = 0;
    }

    [[nodiscard]] bool empty() const noexcept { return size_ == 0; }
    [[nodiscard]] std::size_t size() const noexcept { return size_; }

    T& front() {
        if (!head_) {
            throw std::out_of_range("front on empty list");
        }
        return head_->value;
    }

    const T& front() const {
        if (!head_) {
            throw std::out_of_range("front on empty list");
        }
        return head_->value;
    }

    T& back() {
        if (!tail_) {
            throw std::out_of_range("back on empty list");
        }
        return tail_->value;
    }

    const T& back() const {
        if (!tail_) {
            throw std::out_of_range("back on empty list");
        }
        return tail_->value;
    }

    iterator begin() noexcept { return iterator(head_); }
    iterator end() noexcept { return iterator(nullptr); }
    const_iterator begin() const noexcept { return const_iterator(head_); }
    const_iterator end() const noexcept { return const_iterator(nullptr); }
    const_iterator cbegin() const noexcept { return const_iterator(head_); }
    const_iterator cend() const noexcept { return const_iterator(nullptr); }

    void swap(DoublyLinkedList& other) noexcept {
        using std::swap;
        swap(head_, other.head_);
        swap(tail_, other.tail_);
        swap(size_, other.size_);
    }

private:
    Node* head_;
    Node* tail_;
    std::size_t size_;
};

}  // namespace dsa_lab
