# C++20 Module Library - lambdamodule
# Demonstrates modern CMake with C++20 modules support and Lambda features C++11 to C++23

add_library(lambdamodule SHARED)

# Add alias for consistent namespace usage
add_library(lambdamodule::lambdamodule ALIAS lambdamodule)

target_sources(lambdamodule
        PRIVATE
        lambda.cc
        PUBLIC
        FILE_SET CXX_MODULES
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
        FILES
        lambda_examples.ixx
)

# Module libraries require C++20 minimum (Using C++23 for latest features)
#target_compile_features(lambdamodule PUBLIC cxx_std_23)

include(GenerateExportHeader)
generate_export_header(lambdamodule
        BASE_NAME lambdamodule
        EXPORT_FILE_NAME lambdamodule_export.h
        EXPORT_MACRO_NAME LAMBDAMODULE_API
)

target_include_directories(lambdamodule
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
        $<INSTALL_INTERFACE:include>
)

#if(MSVC)
#    target_compile_options(lambdamodule
#        PUBLIC
#            /experimental:module
#            /std:c++latest # Need latest for C++23 features
#    )
#endif()

install(TARGETS lambdamodule
        EXPORT lambdamoduleTargets
        LIBRARY DESTINATION lib
        ARCHIVE DESTINATION lib
        RUNTIME DESTINATION bin
        FILE_SET CXX_MODULES
        DESTINATION include/lambdamodule
        INCLUDES DESTINATION include
)

install(EXPORT lambdamoduleTargets
        FILE lambdamoduleTargets.cmake
        NAMESPACE lambdamodule::
        DESTINATION lib/cmake/lambdamodule
)

message(STATUS "Module library 'lambdamodule' configured with C++20 modules support")
