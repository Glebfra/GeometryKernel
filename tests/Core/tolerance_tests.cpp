#include <gtest/gtest.h>

#include <GeometryKernel/Core/tolerance.h>

using namespace geometrykernel::core;

TEST(ToleranceTests, UsesDefaultValues)
{
    const tolerance tol;

    EXPECT_DOUBLE_EQ(tol.linear(), 1e-6);
    EXPECT_DOUBLE_EQ(tol.angular(), 1e-9);
}

TEST(ToleranceTests, StoresCustomValues)
{
    const tolerance tol{1e-4, 1e-6};

    EXPECT_DOUBLE_EQ(tol.linear(), 1e-4);
    EXPECT_DOUBLE_EQ(tol.angular(), 1e-6);
}

TEST(ToleranceTests, PositiveValuesAreValid)
{
    const tolerance tol{1e-6, 1e-9};

    EXPECT_TRUE(tol.is_valid());
}

TEST(ToleranceTests, ZeroLinearToleranceIsInvalid)
{
    const tolerance tol{0.0, 1e-9};

    EXPECT_FALSE(tol.is_valid());
}

TEST(ToleranceTests, ZeroAngularToleranceIsInvalid)
{
    const tolerance tol{1e-6, 0.0};

    EXPECT_FALSE(tol.is_valid());
}

TEST(ToleranceTests, NegativeValuesAreInvalid)
{
    const tolerance tol{-1e-6, -1e-9};

    EXPECT_FALSE(tol.is_valid());
}

TEST(ToleranceTests, NaNValuesAreInvalid)
{
    const tolerance tol{
        std::numeric_limits<double>::quiet_NaN(),
        1e-9
    };

    EXPECT_FALSE(tol.is_valid());
}