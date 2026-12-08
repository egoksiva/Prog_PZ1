#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include <typeinfo>
#include <utility>

template <typename T>
class DynamicArray {
public:
    explicit DynamicArray(std::size_t size) : data_(new T[size]{}), size_(size) {}

    DynamicArray(const DynamicArray& other) : DynamicArray(other.size_) {
        for (std::size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    DynamicArray& operator=(const DynamicArray&) = delete;

    ~DynamicArray() {
        delete[] data_;
    }

    std::size_t size() const {
        return size_;
    }

    void print() const {
        std::cout << *this << '\n';
    }

    void set(int index, const T& value) {
        checkIndex(index);
        checkValue(value);
        data_[index] = value;
    }

    T get(int index) const {
        checkIndex(index);
        return data_[index];
    }

    void push_back(const T& value) {
        checkValue(value);
        DynamicArray grown(size_ + 1);
        for (std::size_t i = 0; i < size_; ++i) {
            grown.data_[i] = data_[i];
        }
        grown.data_[size_] = value;
        std::swap(data_, grown.data_);
        std::swap(size_, grown.size_);
    }

    void add(const DynamicArray& other) {
        for (std::size_t i = 0; i < size_ && i < other.size_; ++i) {
            data_[i] += other.data_[i];
        }
    }

    void sub(const DynamicArray& other) {
        for (std::size_t i = 0; i < size_ && i < other.size_; ++i) {
            data_[i] -= other.data_[i];
        }
    }

    double distance(const DynamicArray& other) const {
        if constexpr (std::is_arithmetic_v<T>) {
            if (size_ != other.size_) {
                throw std::invalid_argument("Размеры массивов различаются");
            }
            long double sum = 0;
            for (std::size_t i = 0; i < size_; ++i) {
                long double difference = static_cast<long double>(data_[i]) - other.data_[i];
                sum += difference * difference;
            }
            return std::sqrt(sum);
        } else {
            throw std::bad_typeid();
        }
    }

    friend std::ostream& operator<<(std::ostream& out, const DynamicArray& array) {
        out << '[';
        for (std::size_t i = 0; i < array.size_; ++i) {
            if (i > 0) {
                out << ", ";
            }
            out << array.data_[i];
        }
        return out << ']';
    }

private:
    T* data_;
    std::size_t size_;

    void checkIndex(int index) const {
        if (index < 0 || static_cast<std::size_t>(index) >= size_) {
            throw std::out_of_range("Индекс за границами массива");
        }
    }

    static void checkValue(const T& value) {
        if constexpr (std::is_integral_v<T>) {
            if (value < -100.0 || value > 100.0) {
                throw std::invalid_argument("Значение вне диапазона от -100 до 100");
            }
        }
    }
};

#endif
