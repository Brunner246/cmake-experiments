// C++20 Module Partition - String utilities
// This is a module partition interface unit
// Syntax: export module <module-name>:<partition-name>

module;  // Global module fragment

#include <string>
#include <string_view>
#include <algorithm>
#include <cctype>
#include <greetmodule_export.h>

export module utils:string;  // Module partition declaration

// Export string utility functions
export namespace utils::string {

    // Convert string to uppercase
    inline std::string to_upper(std::string_view str) {
        std::string result(str);
        std::transform(result.begin(), result.end(), result.begin(),
                      [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
        return result;
    }

    // Convert string to lowercase
    inline std::string to_lower(std::string_view str) {
        std::string result(str);
        std::transform(result.begin(), result.end(), result.begin(),
                      [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return result;
    }

    // Trim whitespace from both ends
    inline std::string trim(std::string_view str) {
        const auto start = str.find_first_not_of(" \t\n\r\f\v");
        if (start == std::string_view::npos) return "";
        
        const auto end = str.find_last_not_of(" \t\n\r\f\v");
        return std::string(str.substr(start, end - start + 1));
    }

    // Check if string starts with prefix
    inline bool starts_with(std::string_view str, std::string_view prefix) {
        return str.size() >= prefix.size() && 
               str.substr(0, prefix.size()) == prefix;
    }

    // Check if string ends with suffix
    inline bool ends_with(std::string_view str, std::string_view suffix) {
        return str.size() >= suffix.size() && 
               str.substr(str.size() - suffix.size()) == suffix;
    }

    // Reverse a string
    inline std::string reverse(std::string_view str) {
        return std::string(str.rbegin(), str.rend());
    }

} // namespace utils::string
