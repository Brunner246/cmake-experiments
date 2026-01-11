// C++20 Module Implementation
// This file contains the implementation for the math module
// Note: No "export" keyword here, just the module declaration

module;  // Global module fragment

#include <cmath>

module math;  // Module implementation unit

// Implement the functions declared in math.ixx
namespace math {

    double sin(double x) {
        return std::sin(x);
    }

    double cos(double x) {
        return std::cos(x);
    }

    double tan(double x) {
        return std::tan(x);
    }

    double sqrt(double x) {
        return std::sqrt(x);
    }

    double pow(double base, double exponent) {
        return std::pow(base, exponent);
    }

    double circle_area(double radius) {
        return PI * radius * radius;
    }

    double circle_circumference(double radius) {
        return 2.0 * PI * radius;
    }

    long long factorial(int n) {
        if (n < 0) return 0;
        if (n == 0 || n == 1) return 1;
        
        long long result = 1;
        for (int i = 2; i <= n; ++i) {
            result *= i;
        }
        return result;
    }

    bool is_prime(int n) {
        if (n <= 1) return false;
        if (n == 2) return true;
        if (n % 2 == 0) return false;
        
        int limit = static_cast<int>(std::sqrt(n));
        for (int i = 3; i <= limit; i += 2) {
            if (n % i == 0) return false;
        }
        return true;
    }

} // namespace math
