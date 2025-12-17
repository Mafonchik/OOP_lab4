#ifndef ARRAY_HPP
#define ARRAY_HPP

#include <memory>
#include <stdexcept>
#include <type_traits>

template<typename T>
class Array {
private:
    std::shared_ptr<T[]> data;
    size_t capacity;
    size_t size;
    
    void reallocate(size_t newCapacity) {
        std::shared_ptr<T[]> newData(new T[newCapacity]);
        
        if constexpr (std::is_move_constructible_v<T>) {
            for (size_t i = 0; i < size; i++) {
                newData[i] = std::move(data[i]);
            }
        } else {
            for (size_t i = 0; i < size; i++) {
                newData[i] = data[i];
            }
        }
        
        data = std::move(newData);
        capacity = newCapacity;
    }
    
public:
    Array() : data(nullptr), capacity(0), size(0) {}
    
    Array(size_t initialCapacity) : capacity(initialCapacity), size(0) {
        data = std::shared_ptr<T[]>(new T[capacity]);
    }
    
    ~Array() = default;
    
    void push_back(const T& value) {
        if (size >= capacity) {
            size_t newCapacity = (capacity == 0) ? 1 : capacity * 2;
            reallocate(newCapacity);
        }
        data[size++] = value;
    }
    
    void push_back(T&& value) {
        if (size >= capacity) {
            size_t newCapacity = (capacity == 0) ? 1 : capacity * 2;
            reallocate(newCapacity);
        }
        data[size++] = std::move(value);
    }
    
    void erase(size_t index) {
        if (index >= size) return;
        
        if constexpr (std::is_move_assignable_v<T>) {
            for (size_t i = index; i < size - 1; i++) {
                data[i] = std::move(data[i + 1]);
            }
        } else {
            for (size_t i = index; i < size - 1; i++) {
                data[i] = data[i + 1];
            }
        }
        size--;
    }
    
    T& operator[](size_t index) {
        if (index >= size) throw std::out_of_range("Index out of range");
        return data[index];
    }
    
    const T& operator[](size_t index) const {
        if (index >= size) throw std::out_of_range("Index out of range");
        return data[index];
    }
    
    size_t getSize() const { return size; }
    size_t getCapacity() const { return capacity; }
    
    void clear() {
        size = 0;
    }
    
    class Iterator {
    private:
        T* ptr;
        
    public:
        Iterator(T* p) : ptr(p) {}
        
        T& operator*() { return *ptr; }
        Iterator& operator++() { ptr++; return *this; }
        bool operator!=(const Iterator& other) { return ptr != other.ptr; }
    };
    
    Iterator begin() { return Iterator(data.get()); }
    Iterator end() { return Iterator(data.get() + size); }
};

#endif // ARRAY_HPP