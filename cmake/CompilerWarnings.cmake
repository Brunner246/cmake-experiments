# CompilerWarnings.cmake
# Custom CMake function to set compiler warnings for targets

# ==============================================================================
# set_target_warnings
# ==============================================================================
# Sets comprehensive compiler warnings for a target
#
# Usage:
#   set_target_warnings(target_name [WERROR])
#
# Arguments:
#   target_name - Name of the target to apply warnings to
#   WERROR      - Optional flag to treat warnings as errors
#
# Example:
#   set_target_warnings(mylib WERROR)
# ==============================================================================
function(set_target_warnings TARGET_NAME)
    # Parse optional WERROR argument
    set(OPTIONS WERROR)
    cmake_parse_arguments(ARG "${OPTIONS}" "" "" ${ARGN})
    
    if(MSVC)
        set(WARNINGS
            /W4                     # High warning level
            /w14242                 # 'identifier': conversion from 'type1' to 'type2', possible loss of data
            /w14254                 # 'operator': conversion from 'type1:field_bits' to 'type2:field_bits', possible loss of data
            /w14263                 # 'function': member function does not override any base class virtual member function
            /w14265                 # 'classname': class has virtual functions, but destructor is not virtual
            /w14287                 # 'operator': unsigned/negative constant mismatch
            /we4289                 # nonstandard extension used: 'variable': loop control variable declared in the for-loop is used outside the for-loop scope
            /w14296                 # 'operator': expression is always 'boolean_value'
            /w14311                 # 'variable': pointer truncation from 'type1' to 'type2'
            /w14545                 # expression before comma evaluates to a function which is missing an argument list
            /w14546                 # function call before comma missing argument list
            /w14547                 # 'operator': operator before comma has no effect; expected operator with side-effect
            /w14549                 # 'operator': operator before comma has no effect; did you intend 'operator'?
            /w14555                 # expression has no effect; expected expression with side-effect
            /w14619                 # pragma warning: there is no warning number 'number'
            /w14640                 # Enable warning on thread un-safe static member initialization
            /w14826                 # Conversion from 'type1' to 'type2' is sign-extended
            /w14905                 # wide string literal cast to 'LPSTR'
            /w14906                 # string literal cast to 'LPWSTR'
            /w14928                 # illegal copy-initialization; more than one user-defined conversion has been implicitly applied
            /permissive-            # standards conformance mode
        )
        
        if(ARG_WERROR)
            list(APPEND WARNINGS /WX)
        endif()
    else()
        set(WARNINGS
            -Wall                   # Enable most warnings
            -Wextra                 # Enable extra warnings
            -Wpedantic              # Strict ISO C++ compliance
            -Wshadow                # Warn when a local variable shadows another
            -Wnon-virtual-dtor      # Warn when a class has virtual functions but no virtual destructor
            -Wold-style-cast        # Warn on C-style casts
            -Wcast-align            # Warn on pointer casts that increase alignment requirements
            -Wunused                # Warn on anything being unused
            -Woverloaded-virtual    # Warn when a virtual function is hidden
            -Wconversion            # Warn on type conversions that may lose data
            -Wsign-conversion       # Warn on sign conversions
            -Wdouble-promotion      # Warn on implicit float to double promotion
            -Wformat=2              # Warn on security issues around format strings
        )
        
        if(CMAKE_CXX_COMPILER_ID MATCHES "GNU")
            list(APPEND WARNINGS
                -Wmisleading-indentation    # Warn on misleading indentation
                -Wduplicated-cond           # Warn on duplicated conditions
                -Wduplicated-branches       # Warn on duplicated branches
                -Wlogical-op                # Warn on logical operations that don't make sense
                -Wnull-dereference          # Warn on null pointer dereferences
            )
        endif()
        
        if(ARG_WERROR)
            list(APPEND WARNINGS -Werror)
        endif()
    endif()
    
    target_compile_options(${TARGET_NAME} PRIVATE ${WARNINGS})
    
    message(STATUS "Applied compiler warnings to target: ${TARGET_NAME}")
endfunction()
