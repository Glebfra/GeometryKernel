#pragma once

#include <cstddef>
#include <cstdint>

namespace geometrykernel::meshing {
    enum class mesh_validation_error_code : std::uint8_t {
        non_finite_vertex_position,
        invalid_vertex_index,
        duplicate_vertex_index,
        degenerate_triangle
    };

    struct mesh_validation_error {
        mesh_validation_error_code code{};
        std::size_t element_index{};
    };
}
