geometrykernel_add_module(Geometry
        LIBRARY_TYPE STATIC

        SOURCES
        src/geometry.cpp

        DEPENDENCIES
        GeometryKernel.Core
        GeometryKernel.Mathematics
)