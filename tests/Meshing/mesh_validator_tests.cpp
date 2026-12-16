#include <gtest/gtest.h>

#include "GeometryKernel/Meshing/mesh_builder.h"
#include "GeometryKernel/Meshing/mesh_validator.h"

using namespace geometrykernel::meshing;

TEST(MeshValidatorTests, ValidMesh)
{
    mesh_builder builder;

    const auto a = builder.add_vertex({0.0, 0.0, 0.0});
    const auto b = builder.add_vertex({1.0, 0.0, 0.0});
    const auto c = builder.add_vertex({1.0, 1.0, 0.0});
    const auto d = builder.add_vertex({0.0, 1.0, 0.0});

    builder.add_triangle(a, b, c);
    builder.add_triangle(a, c, d);

    const auto value = std::move(builder).build();

    const auto result = mesh_validator::validate(value);

    EXPECT_TRUE(result.is_valid());
    EXPECT_EQ(result.error_count(), 0);
}

TEST(MeshValidatorTests, DetectsDuplicateVertexIndices)
{
    mesh_builder builder;

    const auto a = builder.add_vertex({0.0, 0.0, 0.0});
    const auto b = builder.add_vertex({1.0, 0.0, 0.0});

    builder.add_triangle(a, b, a);

    const auto value = std::move(builder).build();

    const auto result = mesh_validator::validate(value);

    ASSERT_FALSE(result.is_valid());
    ASSERT_EQ(result.error_count(), 1);

    EXPECT_EQ(
        result.errors()[0].code,
        mesh_validation_error_code::duplicate_vertex_index
    );
}

TEST(MeshValidatorTests, DetectsDegenerateTriangle)
{
    mesh_builder builder;

    const auto a = builder.add_vertex({0.0, 0.0, 0.0});
    const auto b = builder.add_vertex({1.0, 0.0, 0.0});
    const auto c = builder.add_vertex({2.0, 0.0, 0.0});

    builder.add_triangle(a, b, c);

    const auto value = std::move(builder).build();

    const auto result = mesh_validator::validate(value);

    ASSERT_FALSE(result.is_valid());
    ASSERT_EQ(result.error_count(), 1);

    EXPECT_EQ(
        result.errors()[0].code,
        mesh_validation_error_code::degenerate_triangle
    );
}

TEST(MeshValidatorTests, DetectsSmallTriangleByAreaTolerance)
{
    mesh_builder builder;

    const auto a = builder.add_vertex({0.0, 0.0, 0.0});
    const auto b = builder.add_vertex({1.0, 0.0, 0.0});
    const auto c = builder.add_vertex({0.0, 0.001, 0.0});

    builder.add_triangle(a, b, c);

    const auto value = std::move(builder).build();

    const auto result = mesh_validator::validate(value, 0.001);

    EXPECT_FALSE(result.is_valid());
}