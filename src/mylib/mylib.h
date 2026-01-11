#ifndef MYLIB_H
#define MYLIB_H

#include <string>
#include <mylib_export.h>

namespace mylib {

/**
 * @brief Get the library version
 * @return Version string in format "major.minor.patch"
 */
MYLIB_API std::string get_version();

/**
 * @brief Add two integers
 * @param a First integer
 * @param b Second integer
 * @return Sum of a and b
 */
MYLIB_API int add(int a, int b);

/**
 * @brief Multiply two integers
 * @param a First integer
 * @param b Second integer
 * @return Product of a and b
 */
MYLIB_API int multiply(int a, int b);

/**
 * @brief Greet a person by name
 * @param name The name to greet
 * @return Greeting message
 */
MYLIB_API std::string greet(const std::string& name);

} // namespace mylib

#endif // MYLIB_H
