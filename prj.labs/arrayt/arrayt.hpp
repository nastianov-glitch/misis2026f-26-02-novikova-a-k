#pragma once
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <memory>

template <typename T>
class ArrayT {
public:
    ArrayT() = default;

    ArrayT(std::ptrdiff_t size) {
        resize(size);
    }

    ArrayT(const ArrayT& other) {
        resize(other.size_);

        for (std::ptrdiff_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    ArrayT(ArrayT&& other) noexcept {
        swap(other);
    }

    ArrayT& operator=(const ArrayT& other) {
        if (this != &other) {
            ArrayT copy(other);
            swap(copy);
        }

        return *this;
    }

    ArrayT& operator=(ArrayT&& other) noexcept {
        if (this != &other) {
            ArrayT temp(std::move(other));
            swap(temp);
        }

        return *this;
    }

    std::ptrdiff_t size() const noexcept {
        return size_;
    }

    void resize(std::ptrdiff_t size) {
        if (size < 0) {
            throw std::invalid_argument("Invalid size");
        }

        if (size > capacity_) {
            auto new_data = std::make_unique<T[]>(size);

            for (std::ptrdiff_t i = 0; i < size_; ++i) {
                new_data[i] = data_[i];
            }

            data_ = std::move(new_data);
            capacity_ = size;
        } else {
            for (std::ptrdiff_t i = size_; i < size; ++i) {
                data_[i] = T{};
            }
        }

        size_ = size;
    }

    T& operator[](std::ptrdiff_t index) {
        if (index < 0 || index >= size_) {
            throw std::invalid_argument("Invalid index");
        }

        return data_[index];
    }

    const T& operator[](std::ptrdiff_t index) const {
        if (index < 0 || index >= size_) {
            throw std::invalid_argument("Invalid index");
        }

        return data_[index];
    }

    void insert(std::ptrdiff_t index, const T& value) {
        if (index < 0 || index > size_) {
            throw std::invalid_argument("Invalid index");
        }

        T saved_value = value;

        resize(size_ + 1);

        for (std::ptrdiff_t i = size_ - 1; i > index; --i) {
            data_[i] = std::move(data_[i - 1]);
        }

        data_[index] = std::move(saved_value);
    }

    void remove(std::ptrdiff_t index) {
        if (index < 0 || index >= size_) {
            throw std::invalid_argument("Invalid index");
        }

        for (std::ptrdiff_t i = index; i < size_ - 1; ++i) {
            data_[i] = std::move(data_[i + 1]);
        }

        --size_;
    }

    void clear() noexcept {
        size_ = 0;
    }

private:
    void swap(ArrayT& other) noexcept {
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
        data_.swap(other.data_);
    }

    std::ptrdiff_t capacity_ = 0;
    std::ptrdiff_t size_ = 0;
    std::unique_ptr<T[]> data_;
};
