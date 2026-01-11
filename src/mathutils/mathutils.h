#ifndef MATHUTILS_H
#define MATHUTILS_H

#include <cmath>
#include <type_traits>

namespace mathutils {

/**
 * @brief Header-only utility library demonstrating INTERFACE libraries in CMake
 * 
 * This library contains only inline/template functions in headers,
 * requiring no separate compilation unit (.cpp file).
 */

/**
 * @brief Calculate the square of a number
 * @tparam T Numeric type
 * @param x The number to square
 * @return x * x
 */
template<typename T>
constexpr T square(T x) noexcept {
    static_assert(std::is_arithmetic_v<T>, "square() requires arithmetic type");
    return x * x;
}

/**
 * @brief Calculate the cube of a number
 * @tparam T Numeric type
 * @param x The number to cube
 * @return x * x * x
 */
template<typename T>
constexpr T cube(T x) noexcept {
    static_assert(std::is_arithmetic_v<T>, "cube() requires arithmetic type");
    return x * x * x;
}

/**
 * @brief Check if a number is even
 * @tparam T Integral type
 * @param x The number to check
 * @return true if even, false if odd
 */
template<typename T>
constexpr bool is_even(T x) noexcept {
    static_assert(std::is_integral_v<T>, "is_even() requires integral type");
    return (x % 2) == 0;
}

/**
 * @brief Clamp a value between min and max
 * @tparam T Comparable type
 * @param value The value to clamp
 * @param min_val Minimum value
 * @param max_val Maximum value
 * @return Clamped value
 */
template<typename T>
constexpr T clamp(T value, T min_val, T max_val) noexcept {
    return (value < min_val) ? min_val : (value > max_val) ? max_val : value;
}

/**
 * @brief Linear interpolation between two values
 * @tparam T Numeric type
 * @param a Start value
 * @param b End value
 * @param t Interpolation factor (0.0 to 1.0)
 * @return Interpolated value
 */
template<typename T>
inline T lerp(T a, T b, double t) noexcept {
    return static_cast<T>(a + t * (b - a));
}

/**
 * @brief Calculate distance between two points (2D)
 * @param x1 First point x coordinate
 * @param y1 First point y coordinate
 * @param x2 Second point x coordinate
 * @param y2 Second point y coordinate
 * @return Euclidean distance
 */
inline double distance(double x1, double y1, double x2, double y2) noexcept {
    double dx = x2 - x1;
    double dy = y2 - y1;
    return std::sqrt(dx * dx + dy * dy);
}

} // namespace mathutils

#endif // MATHUTILS_H
