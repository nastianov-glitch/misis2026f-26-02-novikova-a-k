#include "queuea.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>

std::ptrdiff_t QueueA::count() const {
  return is_empty() ? 0 : (tail_ + size_ - head_) % size_ + 1;
}

QueueA::QueueA(const QueueA& src) {
  if (!src.is_empty()) {
    const std::ptrdiff_t cnt = src.count();
    head_ = 0;
    tail_ = cnt - 1;
    size_ = (cnt + 4) / 4 * 4;
    data_ = new T[size_];
    if (src.head_ <= src.tail_) {
      std::copy(src.data_ + src.head_, src.data_ + src.tail_ + 1, data_);
    } else {
      std::copy(src.data_ + src.head_, src.data_ + src.size_, data_);
      std::copy(src.data_, src.data_ + src.tail_ + 1, data_ + (src.size_ - src.head_));
    }
  }
}

QueueA& QueueA::operator=(const QueueA& src) {
  if (this != &src) {
    QueueA temp(src);
    swap(std::move(temp));
  }
  return *this;
}

QueueA::~QueueA() {
  delete[] data_;
}

void QueueA::swap(QueueA&& src) noexcept {
  std::swap(size_, src.size_);
  std::swap(data_, src.data_);
  std::swap(head_, src.head_);
  std::swap(tail_, src.tail_);
}

bool QueueA::is_empty() const noexcept {
  return head_ < 0;
}

void QueueA::pop() noexcept {
  if (!is_empty()) {
    if (head_ != tail_) {
      head_ = (head_ + 1) % size_;
    } else {
      head_ = -1;
    }
  }
}

void QueueA::push(const T val) {
  if (data_ == nullptr) {
    size_ = 2;
    data_ = new T[size_];
  }

  if (is_empty()) {
    head_ = 0;
    tail_ = 0;
  } else {
    // полная, если следующий за tail == head
    if (((tail_ + 1) % size_) == head_) {
      // resize ×2
      const std::ptrdiff_t old_size = size_;
      const std::ptrdiff_t cnt = count();          // == old_size
      T* new_data = new T[old_size * 2];

      if (head_ <= tail_) {
        std::copy(data_ + head_, data_ + tail_ + 1, new_data);
      } else {
        std::copy(data_ + head_, data_ + old_size, new_data);
        std::copy(data_, data_ + tail_ + 1, new_data + (old_size - head_));
      }

      delete[] data_;
      data_ = new_data;
      size_ = old_size * 2;
      head_ = 0;
      tail_ = cnt - 1;
    } else {
      tail_ = (tail_ + 1) % size_;
    }
  }
  data_[tail_] = val;
}

QueueA::T& QueueA::top() {
  if (is_empty()) {
    throw std::logic_error("QueueA - try get top from empty queue.");
  }
  return data_[head_];
}

const QueueA::T& QueueA::top() const {
  if (is_empty()) {
    throw std::logic_error("QueueA - try get top from empty queue.");
  }
  return data_[head_];
}

void QueueA::clear() noexcept {
  head_ = -1;
}