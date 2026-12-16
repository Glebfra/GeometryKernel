#include <iostream>

#include "GeometryKernel/Mathematics/matrix.h"
#include "GeometryKernel/Mathematics/vector.h"
#include "GeometryKernel/Meshing/mesh_builder.h"
#include "GeometryKernel/Meshing/mesh_validator.h"

using namespace geometrykernel::mathematics;

int main() {
    using namespace geometrykernel::meshing;
    using namespace geometrykernel::mathematics;

    mesh_builder builder;

    builder.reserve(4, 2);

    const auto v0 = builder.add_vertex(vector3d{0.0, 0.0, 0.0});
    const auto v1 = builder.add_vertex(vector3d{1.0, 0.0, 0.0});
    const auto v2 = builder.add_vertex(vector3d{1.0, 1.0, 0.0});
    const auto v3 = builder.add_vertex(vector3d{0.0, 1.0, 0.0});

    builder.add_triangle(v0, v1, v2);
    builder.add_triangle(v0, v2, v3);

    const mesh result = std::move(builder).build();

    std::cout << "Vertices: " << std::endl;
    for (const auto& [position] : result.vertices()) {
        std::cout << position << std::endl;
    }
    std::cout << std::endl;

    std::cout << "Triangles: " << std::endl;
    for (const auto& triangle : result.triangles()) {
        std::cout << triangle << std::endl;
    }

    mesh_validation_result validation_result = mesh_validator::validate(result);
    if (validation_result.is_valid()) {
        std::cout << "Valid";
    } else {
        std::cout << "Invalid" << std::endl;
        for (const auto& err : validation_result.errors()) {
            std::cout << err.element_index << " : " << static_cast<uint8_t>(err.code) << std::endl;
        }
    }

    return 0;
}
