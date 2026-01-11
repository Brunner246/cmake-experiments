#include <iostream>
#include <cassert>
#include "mylib/mylib.h"

// Simple test framework
int tests_run = 0;
int tests_passed = 0;

#define TEST(name) \
    void test_##name(); \
    void run_test_##name() { \
        tests_run++; \
        std::cout << "Running test: " << #name << "... "; \
        try { \
            test_##name(); \
            tests_passed++; \
            std::cout << "PASSED\n"; \
        } catch (const std::exception& e) { \
            std::cout << "FAILED: " << e.what() << "\n"; \
        } catch (...) { \
            std::cout << "FAILED: Unknown exception\n"; \
        } \
    } \
    void test_##name()

#define RUN_TEST(name) run_test_##name()

// Test cases
TEST(add_positive_numbers) {
    assert(mylib::add(5, 3) == 8);
    assert(mylib::add(10, 20) == 30);
}

TEST(add_negative_numbers) {
    assert(mylib::add(-5, -3) == -8);
    assert(mylib::add(-10, 5) == -5);
}

TEST(add_zero) {
    assert(mylib::add(0, 0) == 0);
    assert(mylib::add(5, 0) == 5);
    assert(mylib::add(0, 5) == 5);
}

TEST(multiply_positive_numbers) {
    assert(mylib::multiply(5, 3) == 15);
    assert(mylib::multiply(10, 20) == 200);
}

TEST(multiply_with_zero) {
    assert(mylib::multiply(0, 5) == 0);
    assert(mylib::multiply(5, 0) == 0);
}

TEST(multiply_negative_numbers) {
    assert(mylib::multiply(-5, 3) == -15);
    assert(mylib::multiply(-5, -3) == 15);
}

TEST(greet_with_name) {
    std::string greeting = mylib::greet("Alice");
    assert(greeting.find("Alice") != std::string::npos);
    assert(greeting.find("Hello") != std::string::npos);
}

TEST(version_format) {
    std::string version = mylib::get_version();
    assert(!version.empty());
    assert(version.find(".") != std::string::npos);
}

int main() {
    std::cout << "=== Running mylib tests ===\n\n";
    
    RUN_TEST(add_positive_numbers);
    RUN_TEST(add_negative_numbers);
    RUN_TEST(add_zero);
    RUN_TEST(multiply_positive_numbers);
    RUN_TEST(multiply_with_zero);
    RUN_TEST(multiply_negative_numbers);
    RUN_TEST(greet_with_name);
    RUN_TEST(version_format);
    
    std::cout << "\n=== Test Summary ===\n";
    std::cout << "Tests run: " << tests_run << "\n";
    std::cout << "Tests passed: " << tests_passed << "\n";
    std::cout << "Tests failed: " << (tests_run - tests_passed) << "\n";
    
    return (tests_run == tests_passed) ? 0 : 1;
}
