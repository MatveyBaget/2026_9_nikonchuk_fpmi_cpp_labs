#pragma once

#include <cstddef>
#include <initializer_list>
#include <ostream>

class Vector {
private:
    int* data_ = nullptr;
    size_t size_ = 0;
    size_t capacity_ = 0;

public:
    Vector() = default;
    explicit Vector(size_t size);
    Vector(std::initializer_list<int> list);
    Vector(const Vector& other);
    Vector(Vector&& other) noexcept;

    Vector& operator=(const Vector& other);
    Vector& operator=(Vector&& other) noexcept;

    ~Vector();

    size_t Size() const;
    size_t Capacity() const;

    void Swap(Vector& other) noexcept;
    void Clear() noexcept;
    void Reserve(size_t new_capacity);
    void PushBack(int value);
    void PopBack();

    int& operator[](size_t index);
    const int& operator[](size_t index) const;

    int& At(size_t index);
    const int& At(size_t index) const;
};

std::ostream& operator<<(std::ostream& out, const Vector& vec);
