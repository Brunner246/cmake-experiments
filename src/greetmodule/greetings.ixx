// C++20 Module Interface Unit
// File extension: .cppm (C++ Module) or .ixx (MSVC convention)
// This is a module interface file that exports public API

module;  // Global module fragment (for includes if needed)

#include <string>
#include <string_view>
#include <greetmodule_export.h>

export module greetings;  // Module declaration

// Export the public API
export namespace greetings {

    // Simple greeting function
    [[nodiscard]] inline std::string say_hello(std::string_view name) {
        std::string result = "Hello, ";
        result.append(name);
        result.append("!");
        return result;
    }

    // Formal greeting
    [[nodiscard]] inline std::string say_hello_formal(std::string_view title, std::string_view name) {
        std::string result = "Good day, ";
        result.append(title);
        result.append(" ");
        result.append(name);
        result.append("!");
        return result;
    }

    // Get module version
    [[nodiscard]] constexpr std::string_view get_version() noexcept {
        return "1.0.0";
    }

    // Greeting with time of day
    enum class TimeOfDay {
        Morning,
        Afternoon,
        Evening,
        Night
    };

    [[nodiscard]] inline std::string greet_with_time(std::string_view name, TimeOfDay time) {
        std::string_view greeting;
        switch (time) {
            case TimeOfDay::Morning:
                greeting = "Good morning";
                break;
            case TimeOfDay::Afternoon:
                greeting = "Good afternoon";
                break;
            case TimeOfDay::Evening:
                greeting = "Good evening";
                break;
            case TimeOfDay::Night:
                greeting = "Good night";
                break;
        }
        std::string result(greeting);
        result.append(", ");
        result.append(name);
        result.append("!");
        return result;
    }

    // Multilingual greetings
    enum class Language {
        English,
        Spanish,
        French,
        German,
        Japanese
    };

    [[nodiscard]] inline std::string greet_multilingual(std::string_view name, Language lang) {
        std::string_view greeting;
        switch (lang) {
            case Language::English:
                greeting = "Hello";
                break;
            case Language::Spanish:
                greeting = "Hola";
                break;
            case Language::French:
                greeting = "Bonjour";
                break;
            case Language::German:
                greeting = "Guten Tag";
                break;
            case Language::Japanese:
                greeting = "こんにちは";
                break;
        }
        std::string result(greeting);
        result.append(", ");
        result.append(name);
        result.append("!");
        return result;
    }

} // namespace greetings
