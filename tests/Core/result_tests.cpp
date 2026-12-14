#include <gtest/gtest.h>
#include <memory>
#include <stdexcept>
#include <string>

#include <GeometryKernel/Core/result.h>

using namespace geometrykernel::core;

TEST(ResultTests, ConstructsSuccessfulResult)
{
    const result<int> value{42};

    EXPECT_TRUE(value.has_value());
    EXPECT_FALSE(value.has_error());
    EXPECT_TRUE(static_cast<bool>(value));
    EXPECT_EQ(value.value(), 42);
}

TEST(ResultTests, ConstructsErrorResult)
{
    const result<int> value{
        error{
            error_code::invalid_argument,
            "Invalid argument."
        }
    };

    EXPECT_FALSE(value.has_value());
    EXPECT_TRUE(value.has_error());
    EXPECT_FALSE(static_cast<bool>(value));

    EXPECT_EQ(
        value.error_value().code(),
        error_code::invalid_argument
    );
}

TEST(ResultTests, SupportsMoveConstruction)
{
    result<std::string> value{
        std::string{"GeometryKernel"}
    };

    std::string extracted = std::move(value).value();

    EXPECT_EQ(extracted, "GeometryKernel");
}

TEST(ResultTests, SupportsMoveOnlyTypes)
{
    result<std::unique_ptr<int>> value{
        std::make_unique<int>(42)
    };

    ASSERT_TRUE(value);

    EXPECT_EQ(*value.value(), 42);
}

TEST(ResultTests, ValueAccessOnErrorThrows)
{
    const result<int> value{
        error{error_code::unknown}
    };

    EXPECT_THROW(value.value(), std::bad_variant_access);
}

TEST(ResultTests, SupportsConstValueAccess)
{
    const result<int> value{42};

    const int& extracted = value.value();

    EXPECT_EQ(extracted, 42);
}

TEST(ResultVoidTests, DefaultConstructionIsSuccessful)
{
    const result<void> value;

    EXPECT_TRUE(value.has_value());
    EXPECT_FALSE(value.has_error());
    EXPECT_TRUE(static_cast<bool>(value));
    EXPECT_NO_THROW(value.value());
}

TEST(ResultVoidTests, CanConstructFromError)
{
    const result<void> value{
        error{
            error_code::invalid_geometry,
            "Invalid geometry."
        }
    };

    EXPECT_FALSE(value.has_value());
    EXPECT_TRUE(value.has_error());

    EXPECT_EQ(
        value.error_value().code(),
        error_code::invalid_geometry
    );
}

TEST(ResultVoidTests, ValueAccessOnErrorThrows)
{
    const result<void> value{
        error{
            error_code::invalid_geometry,
            "Invalid geometry."
        }
    };

    EXPECT_THROW(value.value(), std::bad_optional_access);
}

TEST(ResultVoidTests, SupportsMoveConstruction)
{
    result<void> original{
        error{
            error_code::invalid_argument,
            "Invalid argument."
        }
    };

    result<void> moved{std::move(original)};

    EXPECT_FALSE(moved);
    EXPECT_EQ(
        moved.error_value().code(),
        error_code::invalid_argument
    );
}