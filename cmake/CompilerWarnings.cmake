# ============================================
# COMPILER WARNINGS
# ============================================

function(lllibx_set_project_warnings target)

    foreach(language C CXX)

        # Microsoft-compatible compiler frontend
        if(CMAKE_${language}_COMPILER_ID STREQUAL "MSVC"
           OR CMAKE_${language}_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")

            set(warnings
                /W4
            )

            if(LLLIBX_WARNINGS_AS_ERRORS)
                list(APPEND warnings /WX)
            endif()

        # GCC, Clang and AppleClang
        elseif(CMAKE_${language}_COMPILER_ID MATCHES "^(GNU|Clang|AppleClang)$")

            set(warnings
                -Wall
                -Wextra
                -Wpedantic
            )

            if(LLLIBX_WARNINGS_AS_ERRORS)
                list(APPEND warnings -Werror)
            endif()

        else()

            set(warnings "")

            message(WARNING
                "No warning configuration for ${language} compiler: "
                "${CMAKE_${language}_COMPILER_ID}"
            )

        endif()

        target_compile_options(
            ${target}
            PRIVATE
                "$<$<COMPILE_LANGUAGE:${language}>:${warnings}>"
        )

    endforeach()

endfunction()
