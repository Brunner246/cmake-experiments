# ==============================================================================
# Source Directory
# ==============================================================================

message(STATUS "=== Directory Information (src) ===")
message(STATUS "CMAKE_CURRENT_SOURCE_DIR: ${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "CMAKE_CURRENT_BINARY_DIR: ${CMAKE_CURRENT_BINARY_DIR}")
message(STATUS "CMAKE_CURRENT_LIST_DIR: ${CMAKE_CURRENT_LIST_DIR}")
message(STATUS "CMAKE_CURRENT_LIST_FILE: ${CMAKE_CURRENT_LIST_FILE}")
message(STATUS "CMAKE_CURRENT_LIST_LINE: ${CMAKE_CURRENT_LIST_LINE}")

# Add the library subdirectory first
add_subdirectory(mylib)

# Add the header-only library
add_subdirectory(mathutils)

# Add the C++20 module library
add_subdirectory(greetmodule)

# Add the C++20/23 Lambda module library
add_subdirectory(lambdamodule)

# find_package(CLI11 CONFIG REQUIRED)
find_package(cppcoro CONFIG REQUIRED)

# ==============================================================================
# Main Executable: cmaker
# ==============================================================================

# Define the executable target (empty initially)
add_executable(cmaker)

# Add source files using target_sources with PRIVATE visibility
# PRIVATE because main.cpp is only for building this executable, not for consumers
target_sources(cmaker
    PRIVATE
        main.cpp
)

#target_compile_features(cmaker PRIVATE cxx_std_23)

# Set target properties
set_target_properties(cmaker PROPERTIES
    OUTPUT_NAME "cmaker"
    DEBUG_POSTFIX "_d"
    # C++ standard (inherited from mylib, but explicit for clarity)
#    CXX_STANDARD 23
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

# Link against the mylib library
# PRIVATE: This executable doesn't export anything, so no PUBLIC dependencies
target_link_libraries(cmaker
    PRIVATE 
        mylib::mylib
        mathutils::mathutils
        greetmodule::greetmodule
        lambdamodule::lambdamodule
        # CLI11::CLI11
        cppcoro
)

# Include directories (if needed beyond what mylib provides)
# In this case, mylib already provides necessary includes via PUBLIC
# target_include_directories(cmaker PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Compiler warnings and options
# PRIVATE: Only for building this target
if(MSVC)
    target_compile_options(cmaker
        PRIVATE
            /W4
            /WX-
            # /std:c++latest
    )
else()
    target_compile_options(cmaker
        PRIVATE
            -Wall -Wextra -Wpedantic
    )
endif()

# Installation rules for the executable
install(TARGETS cmaker
    RUNTIME DESTINATION bin
)

# Add custom command to print message after build
add_custom_command(TARGET cmaker POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E echo "Build completed: $<TARGET_FILE:cmaker>"
    COMMENT "Main executable built successfully"
    VERBATIM
)
