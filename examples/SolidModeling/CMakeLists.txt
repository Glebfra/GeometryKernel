add_executable(
        GeometryKernel.Example.SolidModeling
        main.cpp
)

target_link_libraries(
        GeometryKernel.Example.SolidModeling
        PRIVATE
        GeometryKernel.Modeling
        GeometryKernel.Meshing
)

geometrykernel_apply_compiler_options(
        GeometryKernel.Example.SolidModeling
)