module;

#include <algorithm>
#include <functional>
#include <iostream>
#include <lambdamodule_export.h>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

export module lambdamodule.historical;

export namespace lambdamodule {

// Helper to print output for demonstration
using OutputFunc = std::function<void(std::string)>;

// ==============================================================================
// C++11 Lambda Features
// ==============================================================================
export namespace cpp11 {

// Basic lambda with capture
inline int basic_capture(int x, int y) {
  auto add_xy = [x, y]() { return x + y; };
  return add_xy();
}

// Capture by reference
inline void modify_by_reference(int &x) {
  auto increment = [&x]() { x++; };
  increment();
}

// Mutable lambda (modifying value capture)
inline int mutable_lambda(int start) {
  // Without mutable, 'counter' would be const inside the lambda
  auto count_up = [start]() mutable -> int { return ++start; };
  return count_up(); // Returns start + 1
}

// Storing lambda in std::function
inline std::function<int(int)> factory_multiplier(int factor) {
  return [factor](int x) { return x * factor; };
}
} // namespace cpp11

// ==============================================================================
// C++14 Lambda Features
// ==============================================================================
export namespace cpp14 {

// Generic Lambda (auto parameters)
inline auto get_generic_add() {
  return [](auto a, auto b) { return a + b; };
}

// Init-capture (Generalized lambda capture)
// Can create new variables in the capture list
inline int init_capture_example() {
  int x = 10;
  // Capture y initialized from x + 5
  auto lambda = [y = x + 5]() { return y; };
  return lambda();
}

// Returning a lambda from a function with auto deduction
inline auto multiplier_factory(int n) {
  return [n](int x) { return x * n; };
}
} // namespace cpp14

// ==============================================================================
// C++17 Lambda Features
// ==============================================================================
export namespace cpp17 {

// Constexpr lambda
// Lambdas are implicitly constexpr if they satisfy the requirements
inline constexpr int constexpr_lambda_example() {
  auto square = [](int n) { return n * n; };
  return square(5);
}

// Capture of *this
// Useful for async operations where the object might be destroyed
export class Processor {
  int value = 10;

public:
  auto get_value_copy_lambda() {
    // Copies the current object into the lambda
    return [*this]() { return value; };
  }
};

LAMBDAMODULE_API int test_star_this() {
  Processor p;
  auto lambda = p.get_value_copy_lambda();
  return lambda();
}
} // namespace cpp17

// ==============================================================================
// C++20 Lambda Features
// ==============================================================================
export namespace cpp20 {

// Template Lambdas
// Useful for accessing type information or constraining types
inline auto template_lambda() {
  return []<typename T>(std::vector<T> &vec)  {
    // We know T here
    T val = {};
    vec.push_back(val);
    return sizeof(T);
  };
}

// Template lambda with Concepts
// (Assuming standard library concepts are available or we define one)
/*
 * Note: In a real C++20 module using std concepts requires <concepts>
 * and typically 'import std' or header inclusion.
 * For this example we use a simple constraint.
 */
inline auto concept_constrained_lambda() {
  return []<typename T>(T x)
    requires std::integral<T>
  { return x * 2; };
}

// Pack expansion in lambda init-capture
template <typename... Args> auto pack_capture(Args &&...args) {
  // Capture parameter pack by value
  return [... args = std::forward<Args>(args)]() {
    // Usage would require fold expressions or recursion
    return sizeof...(args);
  };
}

// Default constructible stateless lambdas
inline void stateless_lambda_usage() {
  auto l = [](int x) { return x + 1; };
  decltype(l) l2; // Allowed in C++20
  l2(5);
}
} // namespace cpp20

// ==============================================================================
// C++23 Lambda Features
// ==============================================================================
export namespace cpp23 {

// Static operator()
// Allows stateless lambdas to be more easily optimized and used as function
// pointers without the instance overhead, though stateless lambdas were already
// efficient. The main benefit is explicit 'static' marking to enforce no
// captures.
inline auto static_lambda() {
#if defined(__cpp_static_call_operator)
  return []() static { return "I am static"; };
#else
  return []() { return "I am static (fallback)"; };
#endif
}

// Attributes on lambdas
inline void attrib_lambda() {
  // Attributes on lambda expression itself
#if defined(__cpp_lambdas) && __cpp_lambdas >= 202211L
  auto l = [](int x) [[nodiscard]] { return x * 2; };
#else
  auto l = [](int x) { return x * 2; };
#endif
  l(10);
}

// Deducing this (Explicit Object Parameter) in lambdas
// Allows recursive lambdas without std::function or fix-point combinators
inline int recursive_lambda_cpp23(int n) {
  auto fib = [](auto &&self, int i) -> int {
    if (i <= 1)
      return i;
    return self(self, i - 1) + self(self, i - 2);
  };
  return fib(fib, n);

  // Note: True "deducing this" syntax 'this auto&& self' support varies
  // by compiler version in current VS2022 previews.
  // The above pass-self-as-param example works in C++14 generic lambdas,
  // but the C++23 feature allows:
  // auto fib = [](this auto&& self, int i) { ... }
  // Let's try to add the actual syntax if supported.
}

/*
// CAUSING INTERNAL COMPILER ERROR IN MSVC MODULES
// inline int deducing_this_syntax_example(int n) {
//   // This is the actual C++23 feature
//   // If compiler supports it
//   auto fib = [](this auto &&self, int i) -> int {
//     if (i <= 1)
//       return i;
//     return self(i - 1) + self(i - 2);
//   };
//   return fib(n);
// }
*/

//         inline int deducing_this_syntax_example(int n) {
//             // This is the actual C++23 feature
//             // If compiler supports it
// #if defined(__cpp_explicit_this_parameter)
//            auto fib = [](this auto&& self, int i) -> int {
//                if (i <= 1) return i;
//                return self(i - 1) + self(i - 2);
//            };
//            return fib(n);
// #else
//            return -1; // Not supported
// #endif
//         }
} // namespace cpp23
} // namespace lambdamodule
