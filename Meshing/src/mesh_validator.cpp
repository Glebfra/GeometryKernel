#include "GeometryKernel/Meshing/mesh_validator.h"

namespace geometrykernel::meshing {
    mesh_validation_result mesh_validator::validate(const mesh &value, const double minimum_triangle_area) {
        if (!std::isfinite(minimum_triangle_area) ||
            minimum_triangle_area < 0.0) {
            throw std::invalid_argument(
                "Minimum triangle area must be finite and non-negative."
            );
        }

        mesh_validation_result result;

        validate_vertices(value, result);
        validate_triangles(value, minimum_triangle_area, result);

        return result;
    }

    void mesh_validator::validate_vertices(const mesh &value, mesh_validation_result &result) {
        const auto &vertices = value.vertices();

        for (std::size_t i = 0; i < vertices.size(); ++i) {
            if (!vertices[i].position.is_finite()) {
                result.errors_.push_back({
                    mesh_validation_error_code::non_finite_vertex_position,
                    i
                });
            }
        }
    }

    void mesh_validator::validate_triangles(
        const mesh &value,
        const double minimum_triangle_area,
        mesh_validation_result &result
    ) {
        const auto &vertices = value.vertices();
        const auto &triangles = value.triangles();

        const double minimum_double_area = minimum_triangle_area * 2.0;
        const double minimum_double_area_squared = minimum_double_area * minimum_double_area;

        for (std::size_t i = 0; i < triangles.size(); ++i) {
            const auto &triangle = triangles[i];

            const std::size_t a = triangle.a;
            const std::size_t b = triangle.b;
            const std::size_t c = triangle.c;

            // Check vertex indices.
            if (a >= vertices.size() ||
                b >= vertices.size() ||
                c >= vertices.size()) {
                result.errors_.push_back({
                    mesh_validation_error_code::invalid_vertex_index,
                    i
                });

                continue;
            }

            // Check repeated indices.
            if (a == b || b == c || c == a) {
                result.errors_.push_back({
                    mesh_validation_error_code::duplicate_vertex_index,
                    i
                });

                continue;
            }

            const auto &p0 = vertices[a].position;
            const auto &p1 = vertices[b].position;
            const auto &p2 = vertices[c].position;

            // Skip geometry checks if any referenced vertex is invalid.
            if (!p0.is_finite() ||
                !p1.is_finite() ||
                !p2.is_finite()) {
                continue;
            }

            const auto edge_a = p1 - p0;
            const auto edge_b = p2 - p0;

            const auto cross = edge_a.cross(edge_b);

            if (cross.squared_length() <= minimum_double_area_squared) {
                result.errors_.push_back({
                    mesh_validation_error_code::degenerate_triangle,
                    i
                });
            }
        }
    }
}
