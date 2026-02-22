/**
 * @file PriorityQueue.h
 * @brief Custom min-heap based priority queue implementation.
 * @author 
 * @date December 2025
 */

#pragma once

#include <stdexcept>
#include <functional>

/**
 * @brief Template-based priority queue using binary heap.
 *
 * This priority queue uses a pointer-based binary heap structure.
 * Elements are ordered by priority (min-heap by default).
 *
 * @tparam T Type of elements stored in the queue.
 * @tparam Compare Comparison function object type.
 */
template <typename T, typename Compare = std::less<T>>
class PriorityQueue {
   private:
    /**
     * @brief Node structure for the heap.
     */
    struct Node {
        T data;
        Node* left;
        Node* right;
        Node* parent;

        Node(const T& value) : data(value), left(nullptr), right(nullptr), parent(nullptr) {}
    };

    Node* root_;
    int size_;
    Compare comp_;

    /**
     * @brief Helper function to find insertion position.
     */
    Node* getInsertionNode();

    /**
     * @brief Helper function to get last node for deletion.
     */
    Node* getLastNode();

    /**
     * @brief Heapify up from given node.
     */
    void heapifyUp(Node* node);

    /**
     * @brief Heapify down from given node.
     */
    void heapifyDown(Node* node);

    /**
     * @brief Swap data between two nodes.
     */
    void swapNodes(Node* a, Node* b);

    /**
     * @brief Recursively clear subtree.
     */
    void clearSubtree(Node* node);

    /**
     * @brief Copy subtree.
     */
    Node* copySubtree(Node* node, Node* parent);

   public:
    /**
     * @brief Default constructor.
     *
     * @post isEmpty() == true
     * @post getSize() == 0
     */
    PriorityQueue();

    /**
     * @brief Destructor.
     *
     * @post All nodes are freed.
     */
    ~PriorityQueue();

    /**
     * @brief Copy constructor.
     *
     * @param other Queue to copy from.
     */
    PriorityQueue(const PriorityQueue& other);

    /**
     * @brief Assignment operator.
     *
     * @param other Queue to assign from.
     * @return Reference to this queue.
     */
    PriorityQueue& operator=(const PriorityQueue& other);

    /**
     * @brief Insert element with priority.
     *
     * @pre None
     * @post getSize() == old_size + 1
     *
     * @param value Element to insert.
     */
    void push(const T& value);

    /**
     * @brief Remove element with highest priority.
     *
     * @pre !isEmpty()
     * @post getSize() == old_size - 1
     *
     * @throws std::runtime_error if queue is empty.
     */
    void pop();

    /**
     * @brief Get element with highest priority.
     *
     * @pre !isEmpty()
     *
     * @return Reference to top element.
     * @throws std::runtime_error if queue is empty.
     */
    const T& top() const;

    /**
     * @brief Check if queue is empty.
     *
     * @return true if empty, false otherwise.
     */
    bool isEmpty() const;

    /**
     * @brief Get number of elements.
     *
     * @return Number of elements in queue.
     */
    int getSize() const;

    /**
     * @brief Remove all elements.
     *
     * @post isEmpty() == true
     * @post getSize() == 0
     */
    void clear();
};

// Implementation

template <typename T, typename Compare>
PriorityQueue<T, Compare>::PriorityQueue() : root_(nullptr), size_(0), comp_() {}

template <typename T, typename Compare>
PriorityQueue<T, Compare>::~PriorityQueue() {
    clear();
}

template <typename T, typename Compare>
PriorityQueue<T, Compare>::PriorityQueue(const PriorityQueue& other)
    : root_(nullptr), size_(0), comp_(other.comp_) {
    if (other.root_) {
        root_ = copySubtree(other.root_, nullptr);
        size_ = other.size_;
    }
}

template <typename T, typename Compare>
PriorityQueue<T, Compare>& PriorityQueue<T, Compare>::operator=(const PriorityQueue& other) {
    if (this != &other) {
        clear();
        if (other.root_) {
            root_ = copySubtree(other.root_, nullptr);
            size_ = other.size_;
            comp_ = other.comp_;
        }
    }
    return *this;
}

template <typename T, typename Compare>
void PriorityQueue<T, Compare>::push(const T& value) {
    Node* newNode = new Node(value);
    if (isEmpty()) {
        root_ = newNode;
    } else {
        Node* parent = getInsertionNode();
        newNode->parent = parent;
        if (!parent->left) {
            parent->left = newNode;
        } else {
            parent->right = newNode;
        }
        heapifyUp(newNode);
    }
    size_++;
}

template <typename T, typename Compare>
void PriorityQueue<T, Compare>::pop() {
    if (isEmpty()) {
        throw std::runtime_error("Cannot pop from empty priority queue");
    }

    if (size_ == 1) {
        delete root_;
        root_ = nullptr;
        size_ = 0;
        return;
    }

    Node* last = getLastNode();
    root_->data = last->data;

    if (last->parent->left == last) {
        last->parent->left = nullptr;
    } else {
        last->parent->right = nullptr;
    }

    delete last;
    size_--;

    if (root_) {
        heapifyDown(root_);
    }
}

template <typename T, typename Compare>
const T& PriorityQueue<T, Compare>::top() const {
    if (isEmpty()) {
        throw std::runtime_error("Priority queue is empty");
    }
    return root_->data;
}

template <typename T, typename Compare>
bool PriorityQueue<T, Compare>::isEmpty() const {
    return size_ == 0;
}

template <typename T, typename Compare>
int PriorityQueue<T, Compare>::getSize() const {
    return size_;
}

template <typename T, typename Compare>
void PriorityQueue<T, Compare>::clear() {
    if (root_) {
        clearSubtree(root_);
        root_ = nullptr;
        size_ = 0;
    }
}

template <typename T, typename Compare>
typename PriorityQueue<T, Compare>::Node* PriorityQueue<T, Compare>::getInsertionNode() {
    int pos = size_ + 1;
    int path = 0;
    int depth = 0;
    int temp = pos;

    while (temp > 1) {
        temp /= 2;
        depth++;
    }

    for (int i = depth - 1; i > 0; i--) {
        if (pos & (1 << i)) {
            path |= (1 << (i - 1));
        }
    }

    Node* current = root_;
    for (int i = depth - 2; i >= 0; i--) {
        if (path & (1 << i)) {
            current = current->right;
        } else {
            current = current->left;
        }
    }

    return current;
}

template <typename T, typename Compare>
typename PriorityQueue<T, Compare>::Node* PriorityQueue<T, Compare>::getLastNode() {
    int pos = size_;
    int path = 0;
    int depth = 0;
    int temp = pos;

    while (temp > 1) {
        temp /= 2;
        depth++;
    }

    for (int i = depth - 1; i > 0; i--) {
        if (pos & (1 << i)) {
            path |= (1 << (i - 1));
        }
    }

    Node* current = root_;
    for (int i = depth - 2; i >= 0; i--) {
        if (path & (1 << i)) {
            current = current->right;
        } else {
            current = current->left;
        }
    }

    return current;
}

template <typename T, typename Compare>
void PriorityQueue<T, Compare>::heapifyUp(Node* node) {
    while (node->parent && comp_(node->data, node->parent->data)) {
        swapNodes(node, node->parent);
        node = node->parent;
    }
}

template <typename T, typename Compare>
void PriorityQueue<T, Compare>::heapifyDown(Node* node) {
    while (node) {
        Node* smallest = node;

        if (node->left && comp_(node->left->data, smallest->data)) {
            smallest = node->left;
        }
        if (node->right && comp_(node->right->data, smallest->data)) {
            smallest = node->right;
        }

        if (smallest == node) {
            break;
        }

        swapNodes(node, smallest);
        node = smallest;
    }
}

template <typename T, typename Compare>
void PriorityQueue<T, Compare>::swapNodes(Node* a, Node* b) {
    T temp = a->data;
    a->data = b->data;
    b->data = temp;
}

template <typename T, typename Compare>
void PriorityQueue<T, Compare>::clearSubtree(Node* node) {
    if (!node) return;
    clearSubtree(node->left);
    clearSubtree(node->right);
    delete node;
}

template <typename T, typename Compare>
typename PriorityQueue<T, Compare>::Node* PriorityQueue<T, Compare>::copySubtree(Node* node,
                                                                                   Node* parent) {
    if (!node) return nullptr;

    Node* newNode = new Node(node->data);
    newNode->parent = parent;
    newNode->left = copySubtree(node->left, newNode);
    newNode->right = copySubtree(node->right, newNode);
    return newNode;
}
