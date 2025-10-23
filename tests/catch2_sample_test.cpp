#define CATCH_CONFIG_MAIN
#include <catch2/catch_test_macros.hpp>

TEST_CASE("Basic arithmetic with Catch2", "[math]") {
    REQUIRE(2 + 2 == 4);
    REQUIRE(5 - 3 == 2);
    REQUIRE(3 * 4 == 12);
    REQUIRE(8 / 2 == 4);
}

TEST_CASE("String operations", "[string]") {
    std::string hello = "Hello";
    std::string world = "World";
    std::string result = hello + " " + world;
    
    REQUIRE(result == "Hello World");
    REQUIRE(hello.length() == 5);
    REQUIRE_FALSE(world.empty());
}

TEST_CASE("Vector operations", "[container]") {
    std::vector<int> vec = {1, 2, 3, 4, 5};
    
    REQUIRE(vec.size() == 5);
    REQUIRE(vec[0] == 1);
    REQUIRE(vec.back() == 5);
    
    vec.push_back(6);
    REQUIRE(vec.size() == 6);
}