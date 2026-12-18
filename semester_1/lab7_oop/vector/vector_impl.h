#pragma once

#include <ostream>
#include <cstddef>
#include <initializer_list>

class Vector {
public:
    Vector();
    explicit Vector(size_t size);
    Vector(size_t size, int value);
    Vector(std::initializer_list<int> list);
    Vector(const Vector& other);
    Vector& operator=(const Vector& other);
    ~Vector();

    int& At(size_t index);
    const int& At(size_t index) const;

    int& operator[](size_t index);
    const int& operator[](size_t index) const;

    int& Front();
    const int& Front() const;

    int& Back();
    const int& Back() const;

    int* Data();
    const int* Data() const;

    bool Empty() const;
    size_t Size() const;
    size_t Capacity() const;

    void Reserve(size_t new_capacity);
    void Clear();
    void PushBack(int value);
    void PopBack();
    void Resize(size_t new_size);
    void Resize(size_t new_size, int value);
    void Swap(Vector& other);

private:
    int* data_ = nullptr;
    size_t size_ = 0;
    size_t capacity_ = 0;
};
std::ostream& operator<<(std::ostream& out, const Vector& vec);