// C++20 Module Partition - Numeric utilities
// This is a module partition interface unit

module;  // Global module fragment

#include <type_traits>
#include <concepts>
#include <greetmodule_export.h>

export module utils:numeric;  // Module partition declaration

// Export numeric utility functions
export namespace utils::numeric {

    // Check if number is within range (inclusive)
    template<typename T>
    requires std::is_arithmetic_v<T>
    constexpr bool in_range(T value, T min, T max) noexcept {
        return value >= min && value <= max;
    }

    // Safe division with zero check
    template<typename T>
    requires std::is_arithmetic_v<T>
    constexpr T safe_divide(T numerator, T denominator, T default_value = T{}) noexcept {
        return denominator != T{} ? numerator / denominator : default_value;
    }

    // Calculate percentage
    template<typename T>
    requires std::is_arithmetic_v<T>
    constexpr double percentage(T part, T whole) noexcept {
        return whole != T{} ? (static_cast<double>(part) / static_cast<double>(whole)) * 100.0 : 0.0;
    }

    // Get sign of number (-1, 0, or 1)
    template<typename T>
    requires std::is_arithmetic_v<T>
    constexpr int sign(T value) noexcept {
        return (T{} < value) - (value < T{});
    }

    // Absolute value
    template<typename T>
    requires std::is_arithmetic_v<T>
    constexpr T abs(T value) noexcept {
        return value < T{} ? -value : value;
    }

    // Get minimum of two values
    template<typename T>
    requires std::is_arithmetic_v<T>
    constexpr T min(T a, T b) noexcept {
        return a < b ? a : b;
    }

    // Get maximum of two values
    template<typename T>
    requires std::is_arithmetic_v<T>
    constexpr T max(T a, T b) noexcept {
        return a > b ? a : b;
    }

} // namespace utils::numeric
