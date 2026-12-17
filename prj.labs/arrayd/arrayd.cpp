#include <arrayd/arrayd.hpp>
#include <algorithm>
#include <stdexcept>
#include <utility>

ArrayD::ArrayD(std::ptrdiff_t size) {
    if (size <= 0) {
        throw std::invalid_argument("Invalid size");
    }

    data_ = new T[size]{};
    size_ = size;
    capacity_ = size;
}

ArrayD::ArrayD(const ArrayD& other) {
    if (other.size_ != 0) {
        data_ = new T[other.size_];

        for (std::ptrdiff_t i = 0; i < other.size_; ++i) {
            data_[i] = other.data_[i];
        }

        size_ = other.size_;
        capacity_ = other.size_;
    }
}

ArrayD::ArrayD(ArrayD&& other) noexcept
    : capacity_(std::exchange(other.capacity_, 0)),
      size_(std::exchange(other.size_, 0)),
      data_(std::exchange(other.data_, nullptr)) {
}

ArrayD::~ArrayD() {
    delete[] data_;
}

ArrayD& ArrayD::operator=(const ArrayD& other) {
    if (this != &other) {
        ArrayD copy(other);

        std::swap(capacity_, copy.capacity_);
        std::swap(size_, copy.size_);
        std::swap(data_, copy.data_);
    }

    return *this;
}

ArrayD& ArrayD::operator=(ArrayD&& other) noexcept {
    if (this != &other) {
        delete[] data_;

        capacity_ = std::exchange(other.capacity_, 0);
        size_ = std::exchange(other.size_, 0);
        data_ = std::exchange(other.data_, nullptr);
    }

    return *this;
}

void ArrayD::resize(std::ptrdiff_t size) {
    if (size < 0) {
        throw std::invalid_argument("Invalid size");
    }

    if (size > capacity_) {
        T* new_data = new T[size]{};

        for (std::ptrdiff_t i = 0; i < size_; ++i) {
            new_data[i] = data_[i];
        }

        delete[] data_;
        data_ = new_data;
        capacity_ = size;
    } else {
        for (std::ptrdiff_t i = size_; i < size; ++i) {
            data_[i] = T{};
        }
    }

    size_ = size;
}

ArrayD::T& ArrayD::operator[](std::ptrdiff_t index) {
    if (index < 0 || index >= size_) {
        throw std::invalid_argument("Invalid index");
    }

    return data_[index];
}

const ArrayD::T& ArrayD::operator[](std::ptrdiff_t index) const {
    if (index < 0 || index >= size_) {
        throw std::invalid_argument("Invalid index");
    }

    return data_[index];
}

void ArrayD::insert(std::ptrdiff_t index, T value) {
    if (index < 0 || index > size_) {
        throw std::invalid_argument("Invalid index");
    }

    resize(size_ + 1);

    for (std::ptrdiff_t i = size_ - 1; i > index; --i) {
        data_[i] = data_[i - 1];
    }

    data_[index] = value;
}

void ArrayD::remove(std::ptrdiff_t index) {
    if (index < 0 || index >= size_) {
        throw std::invalid_argument("Invalid index");
    }

    for (std::ptrdiff_t i = index; i < size_ - 1; ++i) {
        data_[i] = data_[i + 1];
    }

    --size_;
}
