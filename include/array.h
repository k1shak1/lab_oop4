#ifndef ARRAY_H
#define ARRAY_H

#include <memory>
#include <stdexcept>
#include <utility>
#include "figure.h"

template<class T>
class Array {
private:
    std::unique_ptr<T[]> data;
    size_t capacity_;
    size_t size_;
    
    void resize(size_t new_capacity) {
        std::unique_ptr<T[]> new_data = std::make_unique<T[]>(new_capacity);
        
        for (size_t i = 0; i < size_; ++i) {
            new_data[i] = std::move(data[i]);
        }
        
        data = std::move(new_data);
        capacity_ = new_capacity;
    }
    
public:
    Array() : capacity_(10), size_(0) {
        data = std::make_unique<T[]>(capacity_);
    }
    
    Array(size_t initial_capacity) : capacity_(initial_capacity), size_(0) {
        data = std::make_unique<T[]>(capacity_);
    }
    
    ~Array() = default;
    
    void push_back(const T& value) {
        if (size_ >= capacity_) {
            resize(capacity_ * 2);
        }
        data[size_++] = value;
    }
    
    void push_back(T&& value) {
        if (size_ >= capacity_) {
            resize(capacity_ * 2);
        }
        data[size_++] = std::move(value);
    }
    
    void erase(size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        
        for (size_t i = index; i < size_ - 1; ++i) {
            data[i] = std::move(data[i + 1]);
        }
        --size_;
    }
    
    T& operator[](size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }
    
    const T& operator[](size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }
    
    size_t size() const { return size_; }
    size_t capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }
    
    class Iterator {
    private:
        T* ptr;
    public:
        Iterator(T* p) : ptr(p) {}
        
        T& operator*() { return *ptr; }
        Iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const Iterator& other) { return ptr != other.ptr; }
    };
    
    Iterator begin() { return Iterator(data.get()); }
    Iterator end() { return Iterator(data.get() + size_); }
};

#endif