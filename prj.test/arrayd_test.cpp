#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include <arrayd/arrayd.hpp>
#include <utility>

TEST_CASE("ArrayD constructor") {
    ArrayD a;
    CHECK(a.size() == 0);

    ArrayD b(3);
    CHECK(b.size() == 3);
    CHECK(b[0] == 0);
}

TEST_CASE("ArrayD resize") {
    ArrayD a(2);
    a[0] = 5;

    a.resize(4);

    CHECK(a.size() == 4);
    CHECK(a[0] == 5);
    CHECK(a[3] == 0);
}

TEST_CASE("ArrayD insert and remove") {
    ArrayD a(2);

    a[0] = 2;
    a[1] = 4;

    a.insert(1, 3);

    CHECK(a.size() == 3);
    CHECK(a[1] == 3);

    a.remove(0);

    CHECK(a.size() == 2);
    CHECK(a[0] == 3);
}

TEST_CASE("ArrayD copy") {
    ArrayD a(2);
    a[0] = 10;

    ArrayD b(a);
    b[0] = 20;

    CHECK(a[0] == 10);
    CHECK(b[0] == 20);
}

TEST_CASE("ArrayD clear") {
    ArrayD a(3);
    a.clear();

    CHECK(a.size() == 0);
}

TEST_CASE("ArrayD invalid index") {
    ArrayD a(2);

    CHECK_THROWS(a[-1]);
    CHECK_THROWS(a[5]);
}
