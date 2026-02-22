/**
 * @file HashTable.h
 * @brief Custom hash table implementation with chaining.
 * @author 
 * @date December 2025
 */

#pragma once

#include <stdexcept>
#include <string>
#include <functional>

/**
 * @brief Template-based hash table with separate chaining.
 *
 * This hash table uses pointer-based linked list chaining for collision resolution.
 * Supports insertion, deletion, and lookup operations.
 *
 * @tparam K Key type.
 * @tparam V Value type.
 */
template <typename K, typename V>
class HashTable {
   private:
    /**
     * @brief Key-value pair stored in the hash table.
     */
    struct Entry {
        K key;
        V value;
        Entry* next;

        Entry(const K& k, const V& v) : key(k), value(v), next(nullptr) {}
    };

    Entry** buckets_;
    int capacity_;
    int size_;
    double loadFactorThreshold_;

    /**
     * @brief Hash function for keys.
     */
    int hash(const K& key) const;

    /**
     * @brief Resize and rehash the table.
     */
    void resize();

   public:
    /**
     * @brief Constructor with initial capacity.
     *
     * @pre initialCapacity > 0
     * @post isEmpty() == true
     * @post getCapacity() == initialCapacity
     *
     * @param initialCapacity Initial number of buckets.
     */
    explicit HashTable(int initialCapacity = 16);

    /**
     * @brief Destructor.
     *
     * @post All entries are freed.
     */
    ~HashTable();

    /**
     * @brief Copy constructor.
     *
     * @param other Table to copy from.
     */
    HashTable(const HashTable& other);

    /**
     * @brief Assignment operator.
     *
     * @param other Table to assign from.
     * @return Reference to this table.
     */
    HashTable& operator=(const HashTable& other);

    /**
     * @brief Insert or update key-value pair.
     *
     * @pre None
     * @post contains(key) == true
     * @post get(key) == value
     *
     * @param key Key to insert.
     * @param value Value to associate with key.
     */
    void insert(const K& key, const V& value);

    /**
     * @brief Remove key-value pair.
     *
     * @pre contains(key)
     * @post contains(key) == false
     *
     * @param key Key to remove.
     * @throws std::runtime_error if key not found.
     */
    void remove(const K& key);

    /**
     * @brief Get value associated with key.
     *
     * @pre contains(key)
     *
     * @param key Key to lookup.
     * @return Reference to value.
     * @throws std::runtime_error if key not found.
     */
    V& get(const K& key);

    /**
     * @brief Get value associated with key (const version).
     *
     * @pre contains(key)
     *
     * @param key Key to lookup.
     * @return Const reference to value.
     * @throws std::runtime_error if key not found.
     */
    const V& get(const K& key) const;

    /**
     * @brief Check if key exists.
     *
     * @param key Key to check.
     * @return true if key exists, false otherwise.
     */
    bool contains(const K& key) const;

    /**
     * @brief Check if table is empty.
     *
     * @return true if empty, false otherwise.
     */
    bool isEmpty() const;

    /**
     * @brief Get number of key-value pairs.
     *
     * @return Number of entries in table.
     */
    int getSize() const;

    /**
     * @brief Get capacity (number of buckets).
     *
     * @return Current capacity.
     */
    int getCapacity() const;

    /**
     * @brief Remove all entries.
     *
     * @post isEmpty() == true
     * @post getSize() == 0
     */
    void clear();
};

// Implementation

template <typename K, typename V>
HashTable<K, V>::HashTable(int initialCapacity)
    : capacity_(initialCapacity), size_(0), loadFactorThreshold_(0.75) {
    buckets_ = new Entry*[capacity_];
    for (int i = 0; i < capacity_; i++) {
        buckets_[i] = nullptr;
    }
}

template <typename K, typename V>
HashTable<K, V>::~HashTable() {
    clear();
    delete[] buckets_;
}

template <typename K, typename V>
HashTable<K, V>::HashTable(const HashTable& other)
    : capacity_(other.capacity_), size_(0), loadFactorThreshold_(other.loadFactorThreshold_) {
    buckets_ = new Entry*[capacity_];
    for (int i = 0; i < capacity_; i++) {
        buckets_[i] = nullptr;
    }

    for (int i = 0; i < other.capacity_; i++) {
        Entry* current = other.buckets_[i];
        while (current) {
            insert(current->key, current->value);
            current = current->next;
        }
    }
}

template <typename K, typename V>
HashTable<K, V>& HashTable<K, V>::operator=(const HashTable& other) {
    if (this != &other) {
        clear();
        delete[] buckets_;

        capacity_ = other.capacity_;
        loadFactorThreshold_ = other.loadFactorThreshold_;
        buckets_ = new Entry*[capacity_];

        for (int i = 0; i < capacity_; i++) {
            buckets_[i] = nullptr;
        }

        for (int i = 0; i < other.capacity_; i++) {
            Entry* current = other.buckets_[i];
            while (current) {
                insert(current->key, current->value);
                current = current->next;
            }
        }
    }
    return *this;
}

template <typename K, typename V>
int HashTable<K, V>::hash(const K& key) const {
    std::hash<K> hasher;
    return hasher(key) % capacity_;
}

template <typename K, typename V>
void HashTable<K, V>::insert(const K& key, const V& value) {
    int index = hash(key);
    Entry* current = buckets_[index];

    while (current) {
        if (current->key == key) {
            current->value = value;
            return;
        }
        current = current->next;
    }

    Entry* newEntry = new Entry(key, value);
    newEntry->next = buckets_[index];
    buckets_[index] = newEntry;
    size_++;

    if (static_cast<double>(size_) / capacity_ > loadFactorThreshold_) {
        resize();
    }
}

template <typename K, typename V>
void HashTable<K, V>::remove(const K& key) {
    int index = hash(key);
    Entry* current = buckets_[index];
    Entry* prev = nullptr;

    while (current) {
        if (current->key == key) {
            if (prev) {
                prev->next = current->next;
            } else {
                buckets_[index] = current->next;
            }
            delete current;
            size_--;
            return;
        }
        prev = current;
        current = current->next;
    }

    throw std::runtime_error("Key not found in hash table");
}

template <typename K, typename V>
V& HashTable<K, V>::get(const K& key) {
    int index = hash(key);
    Entry* current = buckets_[index];

    while (current) {
        if (current->key == key) {
            return current->value;
        }
        current = current->next;
    }

    throw std::runtime_error("Key not found in hash table");
}

template <typename K, typename V>
const V& HashTable<K, V>::get(const K& key) const {
    int index = hash(key);
    Entry* current = buckets_[index];

    while (current) {
        if (current->key == key) {
            return current->value;
        }
        current = current->next;
    }

    throw std::runtime_error("Key not found in hash table");
}

template <typename K, typename V>
bool HashTable<K, V>::contains(const K& key) const {
    int index = hash(key);
    Entry* current = buckets_[index];

    while (current) {
        if (current->key == key) {
            return true;
        }
        current = current->next;
    }

    return false;
}

template <typename K, typename V>
bool HashTable<K, V>::isEmpty() const {
    return size_ == 0;
}

template <typename K, typename V>
int HashTable<K, V>::getSize() const {
    return size_;
}

template <typename K, typename V>
int HashTable<K, V>::getCapacity() const {
    return capacity_;
}

template <typename K, typename V>
void HashTable<K, V>::clear() {
    for (int i = 0; i < capacity_; i++) {
        Entry* current = buckets_[i];
        while (current) {
            Entry* toDelete = current;
            current = current->next;
            delete toDelete;
        }
        buckets_[i] = nullptr;
    }
    size_ = 0;
}

template <typename K, typename V>
void HashTable<K, V>::resize() {
    int oldCapacity = capacity_;
    Entry** oldBuckets = buckets_;

    capacity_ *= 2;
    buckets_ = new Entry*[capacity_];
    for (int i = 0; i < capacity_; i++) {
        buckets_[i] = nullptr;
    }

    size_ = 0;

    for (int i = 0; i < oldCapacity; i++) {
        Entry* current = oldBuckets[i];
        while (current) {
            insert(current->key, current->value);
            Entry* toDelete = current;
            current = current->next;
            delete toDelete;
        }
    }

    delete[] oldBuckets;
}
