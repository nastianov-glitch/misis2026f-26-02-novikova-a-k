#pragma once
#include <cstdint>

class QueueL final {
public:
    using T = std::int64_t;

    QueueL() = default;
    QueueL(const QueueL& other);
    QueueL(QueueL&& other) noexcept;
    ~QueueL();

    QueueL& operator=(const QueueL& other);
    QueueL& operator=(QueueL&& other) noexcept;

    bool is_empty() const noexcept;

    void pop() noexcept;
    void push(const T& value);

    T& top();
    const T& top() const;

    void clear() noexcept;

private:
    struct Node {
        T value;
        Node* next = nullptr;
    };

    Node* head_ = nullptr;
    Node* tail_ = nullptr;
};
