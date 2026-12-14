#include <gtest/gtest.h>

#include <GeometryKernel/Core/error.h>

using namespace geometrykernel::core;

TEST(ErrorTests, DefaultErrorIsEmpty)
{
    const error err;

    EXPECT_EQ(err.code(), error_code::none);
    EXPECT_TRUE(err.message().empty());
    EXPECT_FALSE(err.has_error());
}

TEST(ErrorTests, StoresErrorCode)
{
    const error err{error_code::invalid_geometry};

    EXPECT_EQ(err.code(), error_code::invalid_geometry);
    EXPECT_TRUE(err.has_error());
}

TEST(ErrorTests, StoresMessage)
{
    const std::string message = "Invalid geometry.";

    const error err{
        error_code::invalid_geometry,
        message
    };

    EXPECT_EQ(err.message(), message);
}

TEST(ErrorTests, SupportsBooleanConversion)
{
    const error no_error;
    const error has_error{error_code::unknown};

    EXPECT_FALSE(static_cast<bool>(no_error));
    EXPECT_TRUE(static_cast<bool>(has_error));
}

TEST(ErrorTests, SupportsMoveConstruction)
{
    error original{
        error_code::invalid_argument,
        "Invalid argument."
    };

    error moved{std::move(original)};

    EXPECT_EQ(moved.code(), error_code::invalid_argument);
    EXPECT_EQ(moved.message(), "Invalid argument.");
}