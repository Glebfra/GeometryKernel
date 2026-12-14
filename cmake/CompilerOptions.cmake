function(geometrykernel_apply_compiler_options target)

    target_compile_features(
            ${target}
            PUBLIC
            cxx_std_20
    )

    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")

        target_compile_options(
                ${target}
                PRIVATE
                -Wall
                -Wextra
                -Wpedantic
                -Wconversion
                -Wshadow
                -Wnon-virtual-dtor
        )

        if(GEOMETRYKERNEL_ENABLE_SANITIZERS
                AND CMAKE_BUILD_TYPE STREQUAL "Debug")

            target_compile_options(
                    ${target}
                    PRIVATE
                    -fsanitize=address,undefined
                    -fno-omit-frame-pointer
            )

            target_link_options(
                    ${target}
                    PUBLIC
                    -fsanitize=address,undefined
            )

        endif()
    endif()

endfunction()
