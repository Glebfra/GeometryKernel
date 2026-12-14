geometrykernel_add_module(Modeling
        LIBRARY_TYPE STATIC

        SOURCES
        src/modeling.cpp

        DEPENDENCIES
        GeometryKernel.Core
        GeometryKernel.Mathematics
        GeometryKernel.Geometry
        GeometryKernel.Topology
)
