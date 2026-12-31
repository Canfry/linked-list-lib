# ============================================
# SANITIZER CONFIGURATION
# ============================================

include(CheckCSourceCompiles)
include(CheckCXXSourceCompiles)
include(CMakePushCheckState)

set(enabled_sanitizers "")

if(LLLIBX_ENABLE_ASAN)
    list(APPEND enabled_sanitizers address)
endif()

if(LLLIBX_ENABLE_UBSAN)
    list(APPEND enabled_sanitizers undefined)
endif()

if(LLLIBX_ENABLE_TSAN)
    list(APPEND enabled_sanitizers thread)
endif()

list(LENGTH enabled_sanitizers sanitizer_count)

# Allow only one sanitizer per build
if(sanitizer_count GREATER 1)
    message(FATAL_ERROR
        "Enable only one sanitizer per build."
    )
endif()

set(LLLIBX_SANITIZER_FLAG "")
set(LLLIBX_SANITIZER_COMPILE_OPTIONS "")

# ============================================
# SANITIZER CAPABILITY CHECK
# ============================================

if(sanitizer_count EQUAL 1)

    list(GET enabled_sanitizers 0 selected_sanitizer)

    foreach(language C CXX)

        if(NOT CMAKE_${language}_COMPILER_ID MATCHES
           "^(GNU|Clang|AppleClang)$"
           OR CMAKE_${language}_COMPILER_FRONTEND_VARIANT
           STREQUAL "MSVC")

            message(FATAL_ERROR
                "Sanitizer configuration is not implemented for "
                "${language} compiler: "
                "${CMAKE_${language}_COMPILER_ID}"
            )

        endif()

    endforeach()

    set(LLLIBX_SANITIZER_FLAG
        "-fsanitize=${selected_sanitizer}"
    )

    set(LLLIBX_SANITIZER_COMPILE_OPTIONS
        ${LLLIBX_SANITIZER_FLAG}
        -fno-omit-frame-pointer
    )

    # Make undefined behavior fail the test
    if(LLLIBX_ENABLE_UBSAN)
        list(APPEND LLLIBX_SANITIZER_COMPILE_OPTIONS
            -fno-sanitize-recover=undefined
        )
    endif()

    string(TOUPPER "${selected_sanitizer}" sanitizer_key)

    cmake_push_check_state(RESET)

    string(JOIN " " CMAKE_REQUIRED_FLAGS
        ${LLLIBX_SANITIZER_COMPILE_OPTIONS}
    )

    set(CMAKE_REQUIRED_LINK_OPTIONS
        ${LLLIBX_SANITIZER_FLAG}
    )

    check_c_source_compiles(
        "int main(void) { return 0; }"
        LLLIBX_${sanitizer_key}_C_SUPPORTED
    )

    check_cxx_source_compiles(
        "int main() { return 0; }"
        LLLIBX_${sanitizer_key}_CXX_SUPPORTED
    )

    cmake_pop_check_state()

    if(NOT LLLIBX_${sanitizer_key}_C_SUPPORTED
       OR NOT LLLIBX_${sanitizer_key}_CXX_SUPPORTED)

        message(FATAL_ERROR
            "Selected sanitizer is not supported "
            "by the current C and C++ toolchains."
        )

    endif()

    message(STATUS
        "llLibX sanitizer enabled: ${selected_sanitizer}"
    )

endif()

# ============================================
# TARGET SANITIZER CONFIGURATION
# ============================================

function(lllibx_enable_sanitizers target)

    if(LLLIBX_SANITIZER_FLAG STREQUAL "")
        return()
    endif()

    target_compile_options(
        ${target}
        PRIVATE
            ${LLLIBX_SANITIZER_COMPILE_OPTIONS}
    )

    get_target_property(target_type ${target} TYPE)

    if(target_type STREQUAL "STATIC_LIBRARY")

        set_property(
            TARGET ${target}
            APPEND PROPERTY INTERFACE_LINK_OPTIONS
            ${LLLIBX_SANITIZER_FLAG}
        )

    else()

        target_link_options(
            ${target}
            PRIVATE
                ${LLLIBX_SANITIZER_FLAG}
        )

    endif()

endfunction()
