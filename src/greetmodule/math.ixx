// C++20 Module with Separate Implementation
// Interface file: math.ixx
// Implementation file: math.cpp
// Demonstrates module with compiled implementation (not header-only)

module;  // Global module fragment

#include <cmath>
#include <numbers>
#include <greetmodule_export.h>

export module math;  // Module declaration

// Export the public API (declarations only)
export namespace math {

    // Constants
    constexpr double PI = std::numbers::pi;
    constexpr double E = std::numbers::e;

    // Functions with external implementation (defined in math.cpp)
    GREETMODULE_API double sin(double x);
    GREETMODULE_API double cos(double x);
    GREETMODULE_API double tan(double x);
    
    GREETMODULE_API double sqrt(double x);
    GREETMODULE_API double pow(double base, double exponent);
    
    // Calculate circle area
    GREETMODULE_API double circle_area(double radius);
    
    // Calculate circle circumference
    GREETMODULE_API double circle_circumference(double radius);
    
    // Calculate factorial (iterative)
    GREETMODULE_API long long factorial(int n);
    
    // Check if number is prime
    GREETMODULE_API bool is_prime(int n);

} // namespace math
