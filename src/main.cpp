#include <iostream>
#include "mylib/mylib.h"
#include "mathutils/mathutils.h"

// C++20 Module Imports - no more #include for modules!
import greetings;      // Header-only module
import math;           // Module with separate implementation
import utils;          // Partitioned module (imports both string and numeric)

int main(int argc, char** argv) {
    std::cout << "Hello, from cmaker!\n";
    std::cout << "Library version: " << mylib::get_version() << "\n";
    std::cout << "Greetings module version: " << greetings::get_version() << "\n";
    std::cout << "Utils module: " << utils::description << " v" << utils::version << "\n\n";
    
    // Demonstrate library functions
    int a = 15, b = 7;
    std::cout << "=== mylib (Shared Library) ===" << "\n";
    std::cout << "Adding " << a << " + " << b << " = " << mylib::add(a, b) << "\n";
    std::cout << "Multiplying " << a << " * " << b << " = " << mylib::multiply(a, b) << "\n\n";
    
    // Demonstrate header-only library functions
    std::cout << "=== mathutils (Header-Only Library) ===" << "\n";
    std::cout << "Square of " << a << " = " << mathutils::square(a) << "\n";
    std::cout << "Cube of " << b << " = " << mathutils::cube(b) << "\n";
    std::cout << "Is " << a << " even? " << (mathutils::is_even(a) ? "Yes" : "No") << "\n";
    std::cout << "Clamp 100 between 0-50: " << mathutils::clamp(100, 0, 50) << "\n";
    std::cout << "Lerp between 0 and 100 at 0.3: " << mathutils::lerp(0, 100, 0.3) << "\n";
    std::cout << "Distance from (0,0) to (3,4): " << mathutils::distance(0, 0, 3, 4) << "\n\n";
    
    // Demonstrate C++20 greetings module (header-only)
    std::cout << "=== greetings (C++20 Module - Header-Only) ===" << "\n";
    std::string name = (argc > 1) ? argv[1] : "World";
    std::cout << greetings::say_hello(name) << "\n";
    std::cout << greetings::say_hello_formal("Dr.", "Smith") << "\n";
    std::cout << greetings::greet_with_time("Alice", greetings::TimeOfDay::Morning) << "\n";
    std::cout << greetings::greet_multilingual("世界", greetings::Language::Japanese) << "\n";
    std::cout << greetings::greet_multilingual("Mundo", greetings::Language::Spanish) << "\n\n";
    
    // Demonstrate math module (with separate implementation)
    std::cout << "=== math (C++20 Module - With Implementation) ===" << "\n";
    std::cout << "PI = " << math::PI << "\n";
    std::cout << "E = " << math::E << "\n";
    std::cout << "sin(PI/2) = " << math::sin(math::PI / 2.0) << "\n";
    std::cout << "cos(0) = " << math::cos(0) << "\n";
    std::cout << "sqrt(16) = " << math::sqrt(16) << "\n";
    std::cout << "pow(2, 8) = " << math::pow(2, 8) << "\n";
    std::cout << "Circle area (r=5): " << math::circle_area(5.0) << "\n";
    std::cout << "Circle circumference (r=5): " << math::circle_circumference(5.0) << "\n";
    std::cout << "Factorial(5) = " << math::factorial(5) << "\n";
    std::cout << "Is 17 prime? " << (math::is_prime(17) ? "Yes" : "No") << "\n";
    std::cout << "Is 18 prime? " << (math::is_prime(18) ? "Yes" : "No") << "\n\n";
    
    // Demonstrate utils module (partitioned module)
    std::cout << "=== utils (C++20 Module - Partitioned) ===" << "\n";
    
    // String partition
    std::cout << "--- utils::string partition ---" << "\n";
    std::string text = "  Hello, Modules!  ";
    std::cout << "Original: '" << text << "'" << "\n";
    std::cout << "Upper: '" << utils::string::to_upper(text) << "'" << "\n";
    std::cout << "Lower: '" << utils::string::to_lower(text) << "'" << "\n";
    std::cout << "Trimmed: '" << utils::string::trim(text) << "'" << "\n";
    std::cout << "Reversed: '" << utils::string::reverse(utils::string::trim(text)) << "'" << "\n";
    std::cout << "Starts with '  Hello'? " << (utils::string::starts_with(text, "  Hello") ? "Yes" : "No") << "\n";
    std::cout << "Ends with 'Modules!  '? " << (utils::string::ends_with(text, "Modules!  ") ? "Yes" : "No") << "\n\n";
    
    // Numeric partition
    std::cout << "--- utils::numeric partition ---" << "\n";
    std::cout << "50 in range [0, 100]? " << (utils::numeric::in_range(50, 0, 100) ? "Yes" : "No") << "\n";
    std::cout << "150 in range [0, 100]? " << (utils::numeric::in_range(150, 0, 100) ? "Yes" : "No") << "\n";
    std::cout << "Safe divide 10/2 = " << utils::numeric::safe_divide(10, 2, -1) << "\n";
    std::cout << "Safe divide 10/0 = " << utils::numeric::safe_divide(10, 0, -1) << " (default)" << "\n";
    std::cout << "Percentage: 25 of 200 = " << utils::numeric::percentage(25, 200) << "%" << "\n";
    std::cout << "Sign of -42 = " << utils::numeric::sign(-42) << "\n";
    std::cout << "Sign of 0 = " << utils::numeric::sign(0) << "\n";
    std::cout << "Sign of 42 = " << utils::numeric::sign(42) << "\n";
    std::cout << "Absolute value of -99 = " << utils::numeric::abs(-99) << "\n";
    std::cout << "Min(15, 7) = " << utils::numeric::min(a, b) << "\n";
    std::cout << "Max(15, 7) = " << utils::numeric::max(a, b) << "\n\n";
    
    std::cout << mylib::greet(name) << "\n";
    
    return 0;
}
