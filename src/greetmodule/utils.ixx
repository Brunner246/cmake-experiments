// C++20 Module with Partitions (Primary Module Interface)
// This is the primary module interface that exports the partitions
// Partitions: utils:string, utils:numeric

module;  // Global module fragment

#include <greetmodule_export.h>

export module utils;  // Primary module interface

// Import and re-export the module partitions
// This makes the partition contents available to users who import 'utils'
export import :string;   // Import utils:string partition
export import :numeric;  // Import utils:numeric partition

// The primary module interface can also export additional content
export namespace utils {

    // Module version
    inline constexpr const char* version = "1.0.0";

    // Module description
    inline constexpr const char* description = "Utility module with string and numeric partitions";

} // namespace utils

// Note: Users can now either:
// 1. import utils;              // Gets everything (string + numeric)
// 2. import utils:string;       // Gets only string utilities
// 3. import utils:numeric;      // Gets only numeric utilities
