add_executable(
        GeometryKernel.Example.BasicGeometry
        main.cpp
)

target_link_libraries(
        GeometryKernel.Example.BasicGeometry
        PRIVATE
        GeometryKernel.Geometry
        GeometryKernel.Mathematics
)

geometrykernel_apply_compiler_options(
        GeometryKernel.Example.BasicGeometry
)