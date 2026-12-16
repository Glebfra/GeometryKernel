#pragma once

#include <cmath>
#include <cstddef>

#include "mesh.h"
#include "mesh_validation_result.h"

namespace geometrykernel::meshing {
    class mesh_validator {
    public:
        [[nodiscard]]
        static mesh_validation_result validate(const mesh &value, const double minimum_triangle_area = 0.0);

    private:
        static void validate_vertices(const mesh& value, mesh_validation_result& result);
        static void validate_triangles(
            const mesh& value,
            const double minimum_triangle_area,
            mesh_validation_result& result
        );
    };
}
