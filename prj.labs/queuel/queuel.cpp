#include <queuel/queuel.hpp>
#include <stdexcept>
#include <utility>

QueueL::QueueL(const QueueL& other) {
    try {
        Node* current = other.head_;

        while (current != nullptr) {
            push(current->value);
            current = current->next;
        }
    } catch (...) {
        clear();
        throw;
    }
}

QueueL::QueueL(QueueL&& other) noexcept {
    head_ = other.head_;
    tail_ = other.tail_;

    other.head_ = nullptr;
    other.tail_ = nullptr;
}

QueueL::~QueueL() {
    clear();
}

QueueL& QueueL::operator=(const QueueL& other) {
    if (this != &other) {
        QueueL copy(other);

        std::swap(head_, copy.head_);
        std::swap(tail_, copy.tail_);
    }

    return *this;
}

QueueL& QueueL::operator=(QueueL&& other) noexcept {
    if (this != &other) {
        clear();

        head_ = other.head_;
        tail_ = other.tail_;

        other.head_ = nullptr;
        other.tail_ = nullptr;
    }

    return *this;
}

bool QueueL::is_empty() const noexcept {
    return head_ == nullptr;
}

void QueueL::push(const T& value) {
    Node* node = new Node{value, nullptr};

    if (is_empty()) {
        head_ = node;
        tail_ = node;
    } else {
        tail_->next = node;
        tail_ = node;
    }
}

void QueueL::pop() noexcept {
    if (is_empty()) {
        return;
    }

    Node* temp = head_;
    head_ = head_->next;

    delete temp;

    if (head_ == nullptr) {
        tail_ = nullptr;
    }
}

QueueL::T& QueueL::top() {
    if (is_empty()) {
        throw std::logic_error("Queue is empty");
    }

    return head_->value;
}

const QueueL::T& QueueL::top() const {
    if (is_empty()) {
        throw std::logic_error("Queue is empty");
    }

    return head_->value;
}

void QueueL::clear() noexcept {
    while (!is_empty()) {
        pop();
    }
}
