#include "vector_impl.h"

#include <stdexcept>
#include <utility>

Vector::Vector(size_t size)
    : data_(size > 0 ? new int[size]() : nullptr), size_(size), capacity_(size) {
}

Vector::Vector(std::initializer_list<int> list)
    : data_(list.size() > 0 ? new int[list.size()] : nullptr),
      size_(list.size()),
      capacity_(list.size()) {
    size_t i = 0;
    for (int val : list) {
        data_[i++] = val;
    }
}

Vector::Vector(const Vector& other)
    : data_(other.capacity_ > 0 ? new int[other.capacity_] : nullptr),
      size_(other.size_),
      capacity_(other.capacity_) {
    for (size_t i = 0; i < size_; ++i) {
        data_[i] = other.data_[i];
    }
}

Vector::Vector(Vector&& other) noexcept
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

Vector& Vector::operator=(const Vector& other) {
    if (this != &other) {
        Vector temp(other);
        Swap(temp);
    }
    return *this;
}

Vector& Vector::operator=(Vector&& other) noexcept {
    if (this != &other) {
        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

Vector::~Vector() {
    delete[] data_;
}

size_t Vector::Size() const {
    return size_;
}

size_t Vector::Capacity() const {
    return capacity_;
}

void Vector::Swap(Vector& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

void Vector::Clear() noexcept {
    size_ = 0;
}

void Vector::Reserve(size_t new_capacity) {
    if (new_capacity <= capacity_) {
        return;
    }
    int* new_data = new int[new_capacity];
    for (size_t i = 0; i < size_; ++i) {
        new_data[i] = data_[i];
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
}

void Vector::PushBack(int value) {
    if (size_ == capacity_) {
        size_t new_capacity = (capacity_ == 0) ? 1 : capacity_ * 2;
        Reserve(new_capacity);
    }
    data_[size_++] = value;
}

void Vector::PopBack() {
    if (size_ > 0) {
        --size_;
    }
}

int& Vector::operator[](size_t index) {
    return data_[index];
}

const int& Vector::operator[](size_t index) const {
    return data_[index];
}

int& Vector::At(size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }
    return data_[index];
}

const int& Vector::At(size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }
    return data_[index];
}

std::ostream& operator<<(std::ostream& out, const Vector& vec) {
    out << '[';
    for (size_t i = 0; i < vec.Size(); ++i) {
        if (i > 0) {
            out << ", ";
        }
        out << vec[i];
    }
    out << ']';
    return out;
}
