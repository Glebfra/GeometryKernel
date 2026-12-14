
#include <gtest/gtest.h>

#include <unordered_map>

#include "GeometryKernel/Core/object_id.h"

using namespace geometrykernel::core;

TEST(ObjectIdTests, DefaultConstructorCreatesInvalidId)
{
    constexpr object_id id;

    EXPECT_FALSE(id.is_valid());
    EXPECT_EQ(id.value(), 0);
}

TEST(ObjectIdTests, ConstructorStoresValue)
{
    constexpr object_id id{42};

    EXPECT_TRUE(id.is_valid());
    EXPECT_EQ(id.value(), 42);
}

TEST(ObjectIdTests, ExplicitBoolConversion)
{
    constexpr object_id invalid{0};
    constexpr object_id valid{1};

    EXPECT_FALSE(static_cast<bool>(invalid));
    EXPECT_TRUE(static_cast<bool>(valid));
}

TEST(ObjectIdTests, SupportsEquality)
{
    EXPECT_EQ(object_id{42}, object_id{42});
    EXPECT_NE(object_id{42}, object_id{43});
}

TEST(ObjectIdTests, SupportsOrdering)
{
    EXPECT_LT(object_id{1}, object_id{2});
    EXPECT_FALSE(object_id{2} < object_id{1});
}

TEST(ObjectIdTests, SupportsUnorderedMap)
{
    std::unordered_map<object_id, int> values;

    values.emplace(object_id{1}, 100);
    values.emplace(object_id{2}, 200);

    ASSERT_EQ(values.size(), 2);
    EXPECT_EQ(values.at(object_id{1}), 100);
    EXPECT_EQ(values.at(object_id{2}), 200);
}

TEST(ObjectIdTests, MaximumValueIsValid)
{
    constexpr object_id id{
        std::numeric_limits<object_id::value_type>::max()
    };

    EXPECT_TRUE(id.is_valid());
}
