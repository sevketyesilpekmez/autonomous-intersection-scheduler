/**
 * @file LinkedList.h
 * @brief Custom doubly linked list implementation.
 * @author 
 * @date December 2025
 */

#pragma once

#include <stdexcept>

/**
 * @brief Template-based doubly linked list data structure.
 *
 * This linked list uses pointer-based nodes with manual memory management.
 * Supports insertion, deletion, and traversal operations.
 *
 * @tparam T Type of elements stored in the list.
 */
template <typename T>
class LinkedList {
   private:
    /**
     * @brief Node structure for the linked list.
     */
    struct Node {
        T data;
        Node* next;
        Node* prev;

        Node(const T& value) : data(value), next(nullptr), prev(nullptr) {}
    };

    Node* head_;
    Node* tail_;
    int size_;

   public:
    /**
     * @brief Default constructor.
     *
     * @post isEmpty() == true
     * @post getSize() == 0
     */
    LinkedList();

    /**
     * @brief Destructor.
     *
     * @post All nodes are freed.
     */
    ~LinkedList();

    /**
     * @brief Copy constructor.
     *
     * @param other List to copy from.
     */
    LinkedList(const LinkedList& other);

    /**
     * @brief Assignment operator.
     *
     * @param other List to assign from.
     * @return Reference to this list.
     */
    LinkedList& operator=(const LinkedList& other);

    /**
     * @brief Add element to the end of the list.
     *
     * @pre None
     * @post getSize() == old_size + 1
     * @post back() == value
     *
     * @param value Element to add.
     */
    void pushBack(const T& value);

    /**
     * @brief Add element to the front of the list.
     *
     * @pre None
     * @post getSize() == old_size + 1
     * @post front() == value
     *
     * @param value Element to add.
     */
    void pushFront(const T& value);

    /**
     * @brief Remove element from the end.
     *
     * @pre !isEmpty()
     * @post getSize() == old_size - 1
     *
     * @throws std::runtime_error if list is empty.
     */
    void popBack();

    /**
     * @brief Remove element from the front.
     *
     * @pre !isEmpty()
     * @post getSize() == old_size - 1
     *
     * @throws std::runtime_error if list is empty.
     */
    void popFront();

    /**
     * @brief Get reference to first element.
     *
     * @pre !isEmpty()
     *
     * @return Reference to first element.
     * @throws std::runtime_error if list is empty.
     */
    T& front();

    /**
     * @brief Get const reference to first element.
     *
     * @pre !isEmpty()
     *
     * @return Const reference to first element.
     * @throws std::runtime_error if list is empty.
     */
    const T& front() const;

    /**
     * @brief Get reference to last element.
     *
     * @pre !isEmpty()
     *
     * @return Reference to last element.
     * @throws std::runtime_error if list is empty.
     */
    T& back();

    /**
     * @brief Get const reference to last element.
     *
     * @pre !isEmpty()
     *
     * @return Const reference to last element.
     * @throws std::runtime_error if list is empty.
     */
    const T& back() const;

    /**
     * @brief Check if list is empty.
     *
     * @return true if empty, false otherwise.
     */
    bool isEmpty() const;

    /**
     * @brief Get number of elements.
     *
     * @return Number of elements in list.
     */
    int getSize() const;

    /**
     * @brief Remove all elements.
     *
     * @post isEmpty() == true
     * @post getSize() == 0
     */
    void clear();

    /**
     * @brief Simple iterator for traversing the list.
     */
    class Iterator {
       private:
        Node* current_;

       public:
        Iterator(Node* node) : current_(node) {}

        T& operator*() { return current_->data; }

        Iterator& operator++() {
            if (current_) current_ = current_->next;
            return *this;
        }

        bool operator!=(const Iterator& other) const {
            return current_ != other.current_;
        }
    };

    /**
     * @brief Const iterator for traversing the list.
     */
    class ConstIterator {
       private:
        const Node* current_;

       public:
        ConstIterator(const Node* node) : current_(node) {}

        const T& operator*() const { return current_->data; }

        ConstIterator& operator++() {
            if (current_) current_ = current_->next;
            return *this;
        }

        bool operator!=(const ConstIterator& other) const {
            return current_ != other.current_;
        }
    };

    /**
     * @brief Get iterator to beginning.
     */
    Iterator begin() { return Iterator(head_); }

    /**
     * @brief Get iterator to end.
     */
    Iterator end() { return Iterator(nullptr); }

    /**
     * @brief Get const iterator to beginning.
     */
    ConstIterator begin() const { return ConstIterator(head_); }

    /**
     * @brief Get const iterator to end.
     */
    ConstIterator end() const { return ConstIterator(nullptr); }
};

// Implementation

template <typename T>
LinkedList<T>::LinkedList() : head_(nullptr), tail_(nullptr), size_(0) {}

template <typename T>
LinkedList<T>::~LinkedList() {
    clear();
}

template <typename T>
LinkedList<T>::LinkedList(const LinkedList& other) : head_(nullptr), tail_(nullptr), size_(0) {
    Node* current = other.head_;
    while (current != nullptr) {
        pushBack(current->data);
        current = current->next;
    }
}

template <typename T>
LinkedList<T>& LinkedList<T>::operator=(const LinkedList& other) {
    if (this != &other) {
        clear();
        Node* current = other.head_;
        while (current != nullptr) {
            pushBack(current->data);
            current = current->next;
        }
    }
    return *this;
}

template <typename T>
void LinkedList<T>::pushBack(const T& value) {
    Node* newNode = new Node(value);
    if (isEmpty()) {
        head_ = tail_ = newNode;
    } else {
        tail_->next = newNode;
        newNode->prev = tail_;
        tail_ = newNode;
    }
    size_++;
}

template <typename T>
void LinkedList<T>::pushFront(const T& value) {
    Node* newNode = new Node(value);
    if (isEmpty()) {
        head_ = tail_ = newNode;
    } else {
        newNode->next = head_;
        head_->prev = newNode;
        head_ = newNode;
    }
    size_++;
}

template <typename T>
void LinkedList<T>::popBack() {
    if (isEmpty()) {
        throw std::runtime_error("Cannot pop from empty list");
    }
    Node* toDelete = tail_;
    if (head_ == tail_) {
        head_ = tail_ = nullptr;
    } else {
        tail_ = tail_->prev;
        tail_->next = nullptr;
    }
    delete toDelete;
    size_--;
}

template <typename T>
void LinkedList<T>::popFront() {
    if (isEmpty()) {
        throw std::runtime_error("Cannot pop from empty list");
    }
    Node* toDelete = head_;
    if (head_ == tail_) {
        head_ = tail_ = nullptr;
    } else {
        head_ = head_->next;
        head_->prev = nullptr;
    }
    delete toDelete;
    size_--;
}

template <typename T>
T& LinkedList<T>::front() {
    if (isEmpty()) {
        throw std::runtime_error("List is empty");
    }
    return head_->data;
}

template <typename T>
const T& LinkedList<T>::front() const {
    if (isEmpty()) {
        throw std::runtime_error("List is empty");
    }
    return head_->data;
}

template <typename T>
T& LinkedList<T>::back() {
    if (isEmpty()) {
        throw std::runtime_error("List is empty");
    }
    return tail_->data;
}

template <typename T>
const T& LinkedList<T>::back() const {
    if (isEmpty()) {
        throw std::runtime_error("List is empty");
    }
    return tail_->data;
}

template <typename T>
bool LinkedList<T>::isEmpty() const {
    return size_ == 0;
}

template <typename T>
int LinkedList<T>::getSize() const {
    return size_;
}

template <typename T>
void LinkedList<T>::clear() {
    while (!isEmpty()) {
        popFront();
    }
}
