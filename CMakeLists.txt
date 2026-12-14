
cmake_minimum_required(VERSION 3.25)

project(
        GeometryKernel
        VERSION 0.1.0
        DESCRIPTION "Native C++ Geometry Modeling Kernel"
        LANGUAGES CXX
)

# --------------------------------------------------
# Language configuration
# --------------------------------------------------

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --------------------------------------------------
# Build configuration
# --------------------------------------------------

set(GEOMETRYKERNEL_ARTIFACTS_DIR
        "${PROJECT_SOURCE_DIR}/artifacts"
)

foreach (CONFIG Debug Release RelWithDebInfo MinSizeRel)
    string(TOUPPER "${CONFIG}" CONFIG_UPPER)
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_${CONFIG_UPPER}
            "${GEOMETRYKERNEL_ARTIFACTS_DIR}/${CONFIG}/lib"
    )

    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_${CONFIG_UPPER}
            "${GEOMETRYKERNEL_ARTIFACTS_DIR}/${CONFIG}/lib"
    )

    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${CONFIG_UPPER}
            "${GEOMETRYKERNEL_ARTIFACTS_DIR}/${CONFIG}/bin"
    )
endforeach ()

# --------------------------------------------------
# Options
# --------------------------------------------------

option(GEOMETRYKERNEL_BUILD_TESTS
        "Build unit tests" ON
)

option(GEOMETRYKERNEL_BUILD_EXAMPLES
        "Build examples" ON
)

option(GEOMETRYKERNEL_ENABLE_SANITIZERS
        "Enable address and undefined behavior sanitizers" OFF
)

# --------------------------------------------------
# CMake modules
# --------------------------------------------------

list(APPEND CMAKE_MODULE_PATH
        "${PROJECT_SOURCE_DIR}/cmake"
)

include(CompilerOptions)
include(GeometryKernelModule)

# --------------------------------------------------
# Libraries
# --------------------------------------------------

add_subdirectory(Core)
add_subdirectory(Mathematics)
add_subdirectory(Geometry)
add_subdirectory(Topology)
add_subdirectory(Modeling)
add_subdirectory(Meshing)
add_subdirectory(Application)

# --------------------------------------------------
# Tests
# --------------------------------------------------

if(GEOMETRYKERNEL_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# --------------------------------------------------
# Examples
# --------------------------------------------------

if(GEOMETRYKERNEL_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()


set(GEOMETRYKERNEL_INSTALL_INCLUDE_DIR
        ${CMAKE_INSTALL_INCLUDEDIR}/GeometryKernel
)

include(GNUInstallDirs)

install(
        DIRECTORY
        Core/include/GeometryKernel/
        Mathematics/include/GeometryKernel/
        Geometry/include/GeometryKernel/
        Topology/include/GeometryKernel/
        Modeling/include/GeometryKernel/
        Meshing/include/GeometryKernel/

        DESTINATION
        ${GEOMETRYKERNEL_INSTALL_INCLUDE_DIR}

        FILES_MATCHING
        PATTERN "*.h"
        PATTERN "*.hpp"
)

install(
        TARGETS
        GeometryKernel.Core
        GeometryKernel.Mathematics
        GeometryKernel.Geometry
        GeometryKernel.Topology
        GeometryKernel.Modeling
        GeometryKernel.Meshing

        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
