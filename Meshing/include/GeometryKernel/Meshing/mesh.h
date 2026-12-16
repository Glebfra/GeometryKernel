#pragma once
#include <vector>

#include "mesh_vertex.h"
#include "mesh_triangle.h"

namespace geometrykernel::meshing {
    class mesh {
    public:
        using vertex_container = std::vector<mesh_vertex>;
        using triangle_container = std::vector<mesh_triangle>;

        [[nodiscard]]
        const vertex_container& vertices() const noexcept {
            return vertices_;
        }

        [[nodiscard]]
        const triangle_container& triangles() const noexcept {
            return triangles_;
        }

        [[nodiscard]]
        std::size_t vertex_count() const noexcept {
            return vertices_.size();
        }

        [[nodiscard]]
        std::size_t triangle_count() const noexcept {
            return triangles_.size();
        }

        [[nodiscard]]
        bool empty() const noexcept {
            return triangles_.empty();
        }

    private:
        vertex_container vertices_;
        triangle_container triangles_;

        friend class mesh_builder;
    };
}