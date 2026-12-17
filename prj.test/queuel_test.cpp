#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include <queuel/queuel.hpp>
#include <utility>

TEST_CASE("QueueL constructor") {
    QueueL q;

    CHECK(q.is_empty());
}

TEST_CASE("QueueL push and pop") {
    QueueL q;

    q.push(10);
    q.push(20);
    q.push(30);

    CHECK_FALSE(q.is_empty());
    CHECK(q.top() == 10);

    q.pop();
    CHECK(q.top() == 20);

    q.pop();
    CHECK(q.top() == 30);

    q.pop();
    CHECK(q.is_empty());
}

TEST_CASE("QueueL copy") {
    QueueL q;

    q.push(1);
    q.push(2);

    QueueL copy(q);

    CHECK(copy.top() == 1);

    copy.pop();

    CHECK(copy.top() == 2);
    CHECK(q.top() == 1);
}

TEST_CASE("QueueL assignment") {
    QueueL a;
    QueueL b;

    a.push(5);
    a.push(10);

    b = a;

    CHECK(b.top() == 5);

    b.pop();

    CHECK(b.top() == 10);
    CHECK(a.top() == 5);
}

TEST_CASE("QueueL clear") {
    QueueL q;

    q.push(1);
    q.push(2);
    q.clear();

    CHECK(q.is_empty());
}

TEST_CASE("QueueL empty top") {
    QueueL q;

    CHECK_THROWS(q.top());
}
