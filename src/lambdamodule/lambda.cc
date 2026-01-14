//
// Created by MichaelBrunner on 14/01/2026.
//

module lambdamodule.historical;

namespace lambdamodule::cpp17 {

std::function<int()> Processor::get_value_copy_lambda() const {
  return [*this]() { return value; };
}

} // namespace lambdamodule::cpp17

namespace lambdamodule::cpp23 {

int deducing_this_syntax_example(int n) {
  // This is the actual C++23 feature
  // If compiler supports it
  auto fib = [](this auto &&self, int i) -> int {
    if (i <= 1)
      return i;
    return self(i - 1) + self(i - 2);
  };
  return fib(n);
}
} // namespace lambdamodule::cpp23