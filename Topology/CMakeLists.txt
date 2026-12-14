geometrykernel_add_module(Topology
        LIBRARY_TYPE STATIC

        SOURCES
        src/topology.cpp

        DEPENDENCIES
        GeometryKernel.Core
        GeometryKernel.Mathematics
        GeometryKernel.Geometry
)
