#include <gtest/gtest.h>
#include <type_traits>

#include <GeometryKernel/Core/object.h>

using namespace geometrykernel::core;

namespace {
    class test_object final : public object {
    public:
        explicit test_object(object_id id) : object(id) {
        }
    };
}


TEST(ObjectTests, StoresObjectId)
{
    const test_object instance{object_id{42}};

    EXPECT_EQ(instance.id(), object_id{42});
}

TEST(ObjectTests, SupportsPolymorphicDestruction)
{
    object* instance = new test_object{object_id{1}};

    EXPECT_NO_THROW(delete instance);
}

TEST(ObjectTests, IsNotCopyConstructible)
{
    EXPECT_FALSE(std::is_copy_constructible_v<test_object>);
}

TEST(ObjectTests, IsNotCopyAssignable)
{
    EXPECT_FALSE(std::is_copy_assignable_v<test_object>);
}

TEST(ObjectTests, IsNotMoveConstructible)
{
    EXPECT_FALSE(std::is_move_constructible_v<test_object>);
}

TEST(ObjectTests, IsNotMoveAssignable)
{
    EXPECT_FALSE(std::is_move_assignable_v<test_object>);
}
