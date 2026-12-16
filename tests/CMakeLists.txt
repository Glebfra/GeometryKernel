if (GEOMETRYKERNEL_BUILD_TESTS)
    include(FetchContent)

    FetchContent_Declare(
            googletest
            GIT_REPOSITORY
            https://github.com/google/googletest.git
            GIT_TAG
            v1.17.0
    )

    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

    FetchContent_MakeAvailable(googletest)

    add_executable(
            GeometryKernel.Tests
            test_main.cpp

            Core/object_id_tests.cpp
            Core/object_id_generator_tests.cpp
            Core/object_tests.cpp
            Core/tolerance_tests.cpp
            Core/error_tests.cpp
            Core/result_tests.cpp

            Mathematics/vector_tests.cpp
            Mathematics/matrix_tests.cpp

            Geometry/geometry_tests.cpp
            Topology/topology_tests.cpp
            Modeling/modeling_tests.cpp

            Meshing/mesh_validator_tests.cpp
    )

    target_link_libraries(
            GeometryKernel.Tests
            PRIVATE
            GTest::gtest
            GeometryKernel.Core
            GeometryKernel.Mathematics
            GeometryKernel.Geometry
            GeometryKernel.Topology
            GeometryKernel.Modeling
            GeometryKernel.Meshing
    )

    geometrykernel_apply_compiler_options(
            GeometryKernel.Tests
    )

    include(GoogleTest)

    gtest_discover_tests(
            GeometryKernel.Tests
    )
endif ()