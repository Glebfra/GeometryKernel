#include "GeometryKernel/Core/object_id_generator.h"

#include <limits>

namespace geometrykernel::core {
    object_id_generator::object_id_generator(const value_type initial_value) noexcept
        : next_id_(initial_value) {
    }

    result<object_id> object_id_generator::generate() noexcept {
        value_type current = next_id_.load(std::memory_order_relaxed);

        while (true) {
            if (current == 0 || current == std::numeric_limits<value_type>::max()) {
                return error{
                    error_code::overflow,
                    "Object ID space exhausted."
                };
            }

            if (next_id_.compare_exchange_weak(
                current,
                current + 1,
                std::memory_order_relaxed,
                std::memory_order_relaxed)) {
                return object_id{current};
            }
        }
    }

    object_id_generator::value_type object_id_generator::peek() const noexcept {
        return next_id_.load(std::memory_order_relaxed);
    }
}
