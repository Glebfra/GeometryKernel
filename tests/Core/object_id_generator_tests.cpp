#include <gtest/gtest.h>
#include <algorithm>
#include <mutex>
#include <thread>
#include <unordered_set>
#include <vector>

#include <GeometryKernel/Core/object_id_generator.h>

using namespace geometrykernel::core;

TEST(ObjectIdGeneratorTests, GenerateSequentialIds) {
    object_id_generator generator;

    EXPECT_EQ(generator.generate().value().value(), 1);
    EXPECT_EQ(generator.generate().value().value(), 2);
    EXPECT_EQ(generator.generate().value().value(), 3);
}

TEST(ObjectIdGeneratorTests, SupportsCustomInitialValue) {
    object_id_generator generator{100};

    EXPECT_EQ(generator.generate().value().value(), 100);
    EXPECT_EQ(generator.generate().value().value(), 101);
}

TEST(ObjectIdGeneratorTests, PeekReturnsNextId) {
    object_id_generator generator{10};
    EXPECT_EQ(generator.peek(), 10);

    const auto temp = generator.generate();
    EXPECT_EQ(generator.peek(), 11);
}

TEST(ObjectIdGeneratorTests, ReturnsErrorOnOverflow)
{
    object_id_generator generator{
        std::numeric_limits<object_id::value_type>::max()
    };

    const auto result = generator.generate();

    ASSERT_FALSE(result);
    EXPECT_EQ(result.error_value().code(), error_code::overflow);
}

TEST(ObjectIdGeneratorTests, GeneratesUniqueIdsAcrossThreads) {
    constexpr std::size_t thread_count = 8;
    constexpr std::size_t ids_per_thread = 10000;

    object_id_generator generator;

    std::vector<object_id> ids;
    ids.reserve(thread_count * ids_per_thread);

    std::mutex mutex;
    std::vector<std::thread> threads;

    for (std::size_t i = 0; i < thread_count; ++i) {
        threads.emplace_back([&]() {
            std::vector<object_id> local_ids;
            local_ids.reserve(ids_per_thread);

            for (std::size_t j = 0; j < ids_per_thread; ++j) {
                local_ids.push_back(generator.generate().value());
            }

            std::lock_guard<std::mutex> lock(mutex);

            ids.insert(ids.end(), local_ids.begin(), local_ids.end());
        });
    }

    for (auto& thread : threads) {
        thread.join();
    }

    std::unordered_set<object_id> unique_ids(ids.begin(),ids.end());

    EXPECT_EQ(ids.size(), thread_count * ids_per_thread);
    EXPECT_EQ(unique_ids.size(), ids.size());
}
