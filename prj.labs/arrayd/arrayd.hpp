#pragma once
#include <cstddef>

class ArrayD {
public:
    using T = float;

    ArrayD() = default;
    ArrayD(std::ptrdiff_t size);
    ArrayD(const ArrayD& other);
    ArrayD(ArrayD&& other) noexcept;
    ~ArrayD();

    ArrayD& operator=(const ArrayD& other);
    ArrayD& operator=(ArrayD&& other) noexcept;

    std::ptrdiff_t size() const noexcept {
        return size_;
    }

    void resize(std::ptrdiff_t size);

    T& operator[](std::ptrdiff_t index);
    const T& operator[](std::ptrdiff_t index) const;

    void insert(std::ptrdiff_t index, T value);
    void remove(std::ptrdiff_t index);

    void clear() noexcept {
        size_ = 0;
    }

private:
    std::ptrdiff_t capacity_ = 0;
    std::ptrdiff_t size_ = 0;
    T* data_ = nullptr;
};
