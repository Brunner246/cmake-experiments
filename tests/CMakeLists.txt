# ==============================================================================
# Tests Directory
# ==============================================================================

message(STATUS "=== Directory Information (tests) ===")
message(STATUS "CMAKE_CURRENT_SOURCE_DIR: ${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "CMAKE_CURRENT_BINARY_DIR: ${CMAKE_CURRENT_BINARY_DIR}")
message(STATUS "CMAKE_CURRENT_LIST_DIR: ${CMAKE_CURRENT_LIST_DIR}")
message(STATUS "CMAKE_CURRENT_LIST_FILE: ${CMAKE_CURRENT_LIST_FILE}")
message(STATUS "CMAKE_CURRENT_LIST_LINE: ${CMAKE_CURRENT_LIST_LINE}")

# Find or include test framework (using simple assert-based tests for now)

# ==============================================================================
# Test Executable
# ==============================================================================

# Define the test executable (empty initially)
add_executable(mylib_tests)

# Add test source files with PRIVATE visibility
# Tests are internal implementation - always PRIVATE
target_sources(mylib_tests
    PRIVATE
        test_main.cpp
)

# Set target properties
set_target_properties(mylib_tests PROPERTIES
    OUTPUT_NAME "mylib_tests"
    FOLDER "Tests"  # Organizes in IDE project folders
    # CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

# Link against the library being tested
# PRIVATE: Tests don't export anything
target_link_libraries(mylib_tests
    PRIVATE 
        mylib::mylib
)

# Include directories (mylib already provides necessary includes)
# Only add if you need additional test-specific includes
# target_include_directories(mylib_tests PRIVATE ${CMAKE_SOURCE_DIR}/src)

# Compiler warnings - be strict in tests to catch issues early
# PRIVATE: Only for building tests
if(MSVC)
    target_compile_options(mylib_tests
        PRIVATE
            /W4
            /WX-  # Could use /WX to treat warnings as errors in tests
    )
else()
    target_compile_options(mylib_tests
        PRIVATE
            -Wall -Wextra -Wpedantic
            # Optionally: -Werror to treat warnings as errors
    )
endif()

# ==============================================================================
# CTest Integration
# ==============================================================================

# Add test to CTest
add_test(NAME mylib_tests
    COMMAND mylib_tests
    WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
)

# Set test properties
set_tests_properties(mylib_tests PROPERTIES
    TIMEOUT 30
    LABELS "unit;mylib"
)

# ==============================================================================
# Additional Test Targets
# ==============================================================================

# Custom target to run tests with verbose output
add_custom_target(run-tests
    COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure --verbose
    DEPENDS mylib_tests
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Running all tests with verbose output"
    VERBATIM
)

# Custom target to run tests with valgrind (Linux only)
if(UNIX AND NOT APPLE)
    find_program(VALGRIND_EXECUTABLE valgrind)
    if(VALGRIND_EXECUTABLE)
        add_custom_target(run-tests-valgrind
            COMMAND ${VALGRIND_EXECUTABLE} --leak-check=full --show-leak-kinds=all
                    --track-origins=yes --verbose
                    $<TARGET_FILE:mylib_tests>
            DEPENDS mylib_tests
            WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
            COMMENT "Running tests with Valgrind"
            VERBATIM
        )
    endif()
endif()
