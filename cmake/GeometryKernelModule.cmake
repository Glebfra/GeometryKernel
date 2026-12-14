
function(geometrykernel_add_module name)

    cmake_parse_arguments(
            MODULE
            ""
            "LIBRARY_TYPE"
            "SOURCES;DEPENDENCIES"
            ${ARGN}
    )

    if(NOT MODULE_LIBRARY_TYPE)
        set(MODULE_LIBRARY_TYPE STATIC)
    endif()

    set(_valid_types STATIC SHARED MODULE OBJECT)

    if(NOT MODULE_LIBRARY_TYPE IN_LIST _valid_types)
        message(FATAL_ERROR
                "Invalid library type: ${MODULE_LIBRARY_TYPE}"
        )
    endif()

    add_library(
            GeometryKernel.${name}
            ${MODULE_LIBRARY_TYPE}
            ${MODULE_SOURCES}
    )

    target_include_directories(
            GeometryKernel.${name}
            PUBLIC
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    )

    if(MODULE_DEPENDENCIES)
        target_link_libraries(
                GeometryKernel.${name}
                PUBLIC
                ${MODULE_DEPENDENCIES}
        )
    endif()

    geometrykernel_apply_compiler_options(
            GeometryKernel.${name}
    )

    set_target_properties(
            GeometryKernel.${name}
            PROPERTIES
            OUTPUT_NAME "GeometryKernel.${name}"
            CXX_EXTENSIONS OFF
    )

endfunction()
