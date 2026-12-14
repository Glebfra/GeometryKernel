#pragma once
#include <atomic>

#include "object_id.h"
#include "result.h"

namespace geometrykernel::core {
    class object_id_generator {
    public:
        using value_type = object_id::value_type;

        explicit object_id_generator(value_type initial_value = 1) noexcept;

        result<object_id> generate() noexcept;

        [[nodiscard]]
        value_type peek() const noexcept;

    private:
        std::atomic<value_type> next_id_;
    };
}
