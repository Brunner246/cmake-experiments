#include "mathutils/mathutils.h"
#include "mylib/mylib.h"
// #include <CLI/CLI.hpp>
#include <chrono>
#include <cppcoro/static_thread_pool.hpp>
#include <cppcoro/sync_wait.hpp>
#include <cppcoro/task.hpp>
#include <cppcoro/when_all.hpp>
#include <iostream>
#include <thread>

#include <vector>

// C++20 Module Imports - no more #include for modules!
import greetings; // Header-only module
import math;      // Module with separate implementation
import utils;     // Partitioned module (imports both string and numeric)
import lambdamodule.historical; // C++11 to C++23 Lambda examples

template <typename T>
  requires requires(T a, T b) { a + b; }
T add(T a, T b) {
  return a + b;
}

template <typename T>
concept PrintAndAddable = std::copyable<T> && requires(T a, T b) {
  a + b;
  std::cout << a;
};

template <PrintAndAddable T> void print_sum(T a, T b) {
  std::cout << (a + b) << '\n';
}

// template<typename T>
// concept Addable = requires(T a, T b) {
//   a + b;
// };
//
// template<Addable T>
// T add(T a, T b) {
//   return a + b;
// }

// template<typename T>
// concept Addable = requires(T a, T b) {
//   { a + b } -> std::same_as<T>;
// };

#include <mutex>

// Global mutex for cout to prevent scrambled output
std::mutex cout_mutex;

// Simulated DB Request
// Returns a task that yields a string after a simulated delay
cppcoro::task<std::string> fake_db_query(cppcoro::static_thread_pool &tp,
                                         int id) {
  // Switch execution to a thread in the thread pool
  co_await tp.schedule();

  {
      std::lock_guard<std::mutex> lock(cout_mutex);
      std::cout << "[DB] Querying ID " << id << " on thread "
                << std::this_thread::get_id() << "...\n";
  }

  // Simulate IO latency (blocking the worker thread, which is fine for this
  // demo)
  std::this_thread::sleep_for(std::chrono::milliseconds(500 + (id * 100)));

  {
      std::lock_guard<std::mutex> lock(cout_mutex);
      std::cout << "[DB] Result ready for ID " << id << "\n";
  }

  co_return "UserData_" + std::to_string(id);
}

cppcoro::task<void> demo_db_requests(cppcoro::static_thread_pool& tp) {
  {
      std::lock_guard<std::mutex> lock(cout_mutex);
      std::cout << "\n=== Async DB Demo ===\n";
      std::cout << "Main thread: " << std::this_thread::get_id() << "\n";
  }

  // create tasks (they don't start yet)
  auto t1 = fake_db_query(tp, 5);
  auto t2 = fake_db_query(tp, 2);
  auto t3 = fake_db_query(tp, 3);

  {
      std::lock_guard<std::mutex> lock(cout_mutex);
      std::cout << "Starting 3 concurrent requests...\n";
  }

  // Run them concurrently and wait for all to complete
  // when_all returns a tuple of results when awaited
  auto [r1, r2, r3] =
      co_await cppcoro::when_all(std::move(t1), std::move(t2), std::move(t3));

  {
      std::lock_guard<std::mutex> lock(cout_mutex);
      std::cout << "All queries finished!\n";
      std::cout << "Result 1: " << r1 << "\n";
      std::cout << "Result 2: " << r2 << "\n";
      std::cout << "Result 3: " << r3 << "\n";
      std::cout << "=== End Demo ===\n\n";
  }
}

int main(int argc, char **argv) {
  // CLI::App app{"CMake Experiments App"};
  // std::string filename = "default";
  // app.add_option("-f,--file", filename, "A help string");
  //
  // // Parse arguments, but don't exit on error just yet, or maybe handle it.
  // // CLI11_PARSE is a macro that returns from main on error/help.
  // // If we want to run the rest of the code, we should be careful.
  // // But usually CLI11_PARSE is fine for a robust app.
  // // However, if I run this in IDE I might not pass args.
  //
  // try {
  //     app.parse(argc, argv);
  // } catch (const CLI::ParseError &e) {
  //     return app.exit(e);
  // }

  // std::cout << "CLI11: Filename argument: " << filename << "\n";

    cppcoro::static_thread_pool tp;

    // Run the async demo synchronously blocking main
    cppcoro::sync_wait(demo_db_requests(tp));

  print_sum(40, 2);

  std::cout << "Hello, from cmaker!\n";
  std::cout << "Library version: " << mylib::get_version() << "\n";
  std::cout << "Greetings module version: " << greetings::get_version() << "\n";
  std::cout << "Utils module: " << utils::description << " v" << utils::version
            << "\n\n";

  // Demonstrate library functions
  int a = 15, b = 7;
  std::cout << "=== mylib (Shared Library) ===" << "\n";
  std::cout << "Adding " << a << " + " << b << " = " << mylib::add(a, b)
            << "\n";
  std::cout << "Multiplying " << a << " * " << b << " = "
            << mylib::multiply(a, b) << "\n\n";

  // Demonstrate header-only library functions
  std::cout << "=== mathutils (Header-Only Library) ===" << "\n";
  std::cout << "Square of " << a << " = " << mathutils::square(a) << "\n";
  std::cout << "Cube of " << b << " = " << mathutils::cube(b) << "\n";
  std::cout << "Is " << a << " even? " << (mathutils::is_even(a) ? "Yes" : "No")
            << "\n";
  std::cout << "Clamp 100 between 0-50: " << mathutils::clamp(100, 0, 50)
            << "\n";
  std::cout << "Lerp between 0 and 100 at 0.3: " << mathutils::lerp(0, 100, 0.3)
            << "\n";
  std::cout << "Distance from (0,0) to (3,4): "
            << mathutils::distance(0, 0, 3, 4) << "\n\n";

  // Demonstrate C++20 greetings module (header-only)
  std::cout << "=== greetings (C++20 Module - Header-Only) ===" << "\n";
  std::string name = (argc > 1) ? argv[1] : "World";
  std::cout << greetings::say_hello(name) << "\n";
  std::cout << greetings::say_hello_formal("Dr.", "Smith") << "\n";
  std::cout << greetings::greet_with_time("Alice",
                                          greetings::TimeOfDay::Morning)
            << "\n";
  std::cout << greetings::greet_multilingual("世界",
                                             greetings::Language::Japanese)
            << "\n";
  std::cout << greetings::greet_multilingual("Mundo",
                                             greetings::Language::Spanish)
            << "\n\n";

  // Demonstrate math module (with separate implementation)
  std::cout << "=== math (C++20 Module - With Implementation) ===" << "\n";
  std::cout << "PI = " << math::PI << "\n";
  std::cout << "E = " << math::E << "\n";
  std::cout << "sin(PI/2) = " << math::sin(math::PI / 2.0) << "\n";
  std::cout << "cos(0) = " << math::cos(0) << "\n";
  std::cout << "sqrt(16) = " << math::sqrt(16) << "\n";
  std::cout << "pow(2, 8) = " << math::pow(2, 8) << "\n";
  std::cout << "Circle area (r=5): " << math::circle_area(5.0) << "\n";
  std::cout << "Circle circumference (r=5): " << math::circle_circumference(5.0)
            << "\n";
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
  std::cout << "Reversed: '"
            << utils::string::reverse(utils::string::trim(text)) << "'" << "\n";
  std::cout << "Starts with '  Hello'? "
            << (utils::string::starts_with(text, "  Hello") ? "Yes" : "No")
            << "\n";
  std::cout << "Ends with 'Modules!  '? "
            << (utils::string::ends_with(text, "Modules!  ") ? "Yes" : "No")
            << "\n\n";

  // Numeric partition
  std::cout << "--- utils::numeric partition ---" << "\n";
  std::cout << "50 in range [0, 100]? "
            << (utils::numeric::in_range(50, 0, 100) ? "Yes" : "No") << "\n";
  std::cout << "150 in range [0, 100]? "
            << (utils::numeric::in_range(150, 0, 100) ? "Yes" : "No") << "\n";
  std::cout << "Safe divide 10/2 = " << utils::numeric::safe_divide(10, 2, -1)
            << "\n";
  std::cout << "Safe divide 10/0 = " << utils::numeric::safe_divide(10, 0, -1)
            << " (default)" << "\n";
  std::cout << "Percentage: 25 of 200 = " << utils::numeric::percentage(25, 200)
            << "%" << "\n";
  std::cout << "Sign of -42 = " << utils::numeric::sign(-42) << "\n";
  std::cout << "Sign of 0 = " << utils::numeric::sign(0) << "\n";
  std::cout << "Sign of 42 = " << utils::numeric::sign(42) << "\n";
  std::cout << "Absolute value of -99 = " << utils::numeric::abs(-99) << "\n";
  std::cout << "Min(15, 7) = " << utils::numeric::min(a, b) << "\n";
  std::cout << "Max(15, 7) = " << utils::numeric::max(a, b) << "\n\n";

  std::cout << mylib::greet(name) << "\n\n";

  // Demonstrate lambdamodule
  std::cout << "=== lambdamodule (C++11 to C++23) ===" << "\n";
  std::cout << "C++11 Basic capture (5+3): "
            << lambdamodule::cpp11::basic_capture(5, 3) << "\n";
  std::cout << "C++11 Mutable lambda(10): "
            << lambdamodule::cpp11::mutable_lambda(10) << "\n";

  std::cout << "C++14 Generic lambda (int): "
            << lambdamodule::cpp14::get_generic_add()(10, 20) << "\n";
  std::cout << "C++14 Generic lambda (string): "
            << lambdamodule::cpp14::get_generic_add()(std::string("Hello "),
                                                      std::string("World"))
            << "\n";
  std::cout << "C++14 Init capture: "
            << lambdamodule::cpp14::init_capture_example() << "\n";

  std::cout << "C++17 Constexpr lambda: "
            << lambdamodule::cpp17::constexpr_lambda_example() << "\n";
  std::cout << "C++17 *this capture: " << lambdamodule::cpp17::test_star_this()
            << "\n";

  std::vector<int> vec_temp;
  std::cout << "C++20 Template lambda size: "
            << lambdamodule::cpp20::template_lambda()(vec_temp) << "\n";

  std::cout << "C++23 Static lambda: " << lambdamodule::cpp23::static_lambda()()
            << "\n";

  return 0;
}
