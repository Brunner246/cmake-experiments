#include "mylib.h"
#include <sstream>

namespace mylib {

std::string get_version() {
    return "0.1.0";
}

int add(int a, int b) {
    return a + b;
}

int multiply(int a, int b) {
    return a * b;
}

std::string greet(const std::string& name) {
    std::ostringstream oss;
    oss << "Hello, " << name << "! Welcome to mylib.";
    return oss.str();
}

} // namespace mylib
