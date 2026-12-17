#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include <arrayt/arrayt.hpp>
#include <string>
#include <cstdint>

TEST_CASE("ArrayT constructor") {
    ArrayT<uint32_t> a;
    CHECK(a.size() == 0);

    ArrayT<int> b(3);
    CHECK(b.size() == 3);
}

TEST_CASE("ArrayT copy constructor") {
    ArrayT<std::string> a;
    ArrayT<std::string> b(a);

    CHECK(a.size() == b.size());
}

TEST_CASE("ArrayT int") {
    ArrayT<int> a(2);

    a[0] = 10;
    a[1] = 20;

    a.insert(1, 15);

    CHECK(a.size() == 3);
    CHECK(a[1] == 15);

    a.remove(0);

    CHECK(a.size() == 2);
    CHECK(a[0] == 15);
}

TEST_CASE("ArrayT string") {
    ArrayT<std::string> a(2);

    a[0] = "hello";
    a[1] = "world";

    ArrayT<std::string> b(a);

    CHECK(b[0] == "hello");
    CHECK(b[1] == "world");

    b[0] = "test";

    CHECK(a[0] == "hello");
}

TEST_CASE("ArrayT clear") {
    ArrayT<int> a(5);
    a.clear();

    CHECK(a.size() == 0);
}
