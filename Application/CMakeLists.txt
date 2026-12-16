file(GLOB_RECURSE GEOMETRYKERNEL_APPLICATION_SOURCES
        CONFIGURE_DEPENDS
        ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
)

add_executable(GeometryKernel.Application
        ${GEOMETRYKERNEL_APPLICATION_SOURCES}
)

target_link_libraries(GeometryKernel.Application
        PUBLIC
        GeometryKernel.Core
        GeometryKernel.Mathematics
        GeometryKernel.Meshing
)