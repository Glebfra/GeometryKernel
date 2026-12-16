geometrykernel_add_module(Meshing
        LIBRARY_TYPE STATIC

        SOURCES
        src/meshing.cpp
        src/mesh_validator.cpp

        DEPENDENCIES
        GeometryKernel.Core
        GeometryKernel.Mathematics
        GeometryKernel.Geometry
        GeometryKernel.Topology
)
