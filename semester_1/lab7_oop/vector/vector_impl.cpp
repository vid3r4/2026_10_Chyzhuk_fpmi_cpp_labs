#include "vector_impl.h"
#include <algorithm>
#include <utility>

Vector::Vector() = default;

Vector::Vector(size_t size) : Vector(size, 0) {
}

Vector::Vector(size_t size, int value)
    : data_(size > 0 ? new int[size] : nullptr), size_(size), capacity_(size) {
    std::fill(data_, data_ + size_, value);
}

Vector::Vector(std::initializer_list<int> list)
    : data_(list.size() > 0 ? new int[list.size()] : nullptr),
      size_(list.size()),
      capacity_(list.size()) {
    std::copy(list.begin(), list.end(), data_);
}

Vector::Vector(const Vector& other)
    : data_(other.size_ > 0 ? new int[other.size_] : nullptr),
      size_(other.size_),
      capacity_(other.size_) {
    std::copy(other.data_, other.data_ + size_, data_);
}

Vector& Vector::operator=(const Vector& other) {
    if (this == &other) {
        return *this;
    }
    Vector temp(other);
    Swap(temp);
    return *this;
}

Vector::~Vector() {
    delete[] data_;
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

int& Vector::operator[](size_t index) {
    return data_[index];
}

const int& Vector::operator[](size_t index) const {
    return data_[index];
}

int& Vector::Front() {
    return data_[0];
}

const int& Vector::Front() const {
    return data_[0];
}

int& Vector::Back() {
    return data_[size_ - 1];
}

const int& Vector::Back() const {
    return data_[size_ - 1];
}

int* Vector::Data() {
    return data_;
}

const int* Vector::Data() const {
    return data_;
}

bool Vector::Empty() const {
    return size_ == 0;
}

size_t Vector::Size() const {
    return size_;
}

size_t Vector::Capacity() const {
    return capacity_;
}

void Vector::Reserve(size_t new_capacity) {
    if (new_capacity <= capacity_) {
        return;
    }
    int* new_data = new int[new_capacity];
    if (data_ != nullptr) {
        std::copy(data_, data_ + size_, new_data);
        delete[] data_;
    }
    data_ = new_data;
    capacity_ = new_capacity;
}

void Vector::Clear() {
    size_ = 0;
}

void Vector::PushBack(int value) {
    if (size_ == capacity_) {
        Reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    data_[size_++] = value;
}

void Vector::PopBack() {
    if (size_ > 0) {
        --size_;
    }
}

void Vector::Resize(size_t new_size) {
    Resize(new_size, 0);
}

void Vector::Resize(size_t new_size, int value) {
    if (new_size > capacity_) {
        Reserve(new_size);
    }
    if (new_size > size_) {
        std::fill(data_ + size_, data_ + new_size, value);
    }
    size_ = new_size;
}

void Vector::Swap(Vector& other) {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}