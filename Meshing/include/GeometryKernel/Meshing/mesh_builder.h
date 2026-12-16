#pragma once
#include "mesh.h"
#include "mesh_triangle.h"

namespace geometrykernel::meshing {
    class mesh_builder {
    public:
        using index_type = mesh_triangle::index_type;
        using size_type = std::size_t;

        void reserve(const size_type vertex_count, const size_type triangle_count) {
            mesh_.vertices_.reserve(vertex_count);
            mesh_.triangles_.reserve(triangle_count);
        }

        [[nodiscard]]
        size_type add_vertex(const mesh_vertex& vertex) {
            constexpr size_type max_index = std::numeric_limits<size_type>::max();

            if (mesh_.vertices_.size() > max_index) {
                throw std::length_error("Mesh vertex index overflow.");
            }

            const size_type index = mesh_.vertices_.size();
            mesh_.vertices_.push_back(vertex);

            return index;
        }

        [[nodiscard]]
        size_type add_vertex(const vector3d& position) {
            return add_vertex(mesh_vertex{position});
        }

        void add_triangle(const size_type a, const size_type b, const size_type c) {
            const size_type vertex_count = mesh_.vertices_.size();

            if (a >= vertex_count || b >= vertex_count || c >= vertex_count) {
                throw std::out_of_range(
                    "Triangle references a non-existent vertex."
                );
            }

            add_triangle_no_except(a, b, c);
        }

        void add_triangle_no_except(const size_type a, const size_type b, const size_type c) noexcept {
            mesh_.triangles_.push_back({
                static_cast<index_type>(a),
                static_cast<index_type>(b),
                static_cast<index_type>(c)
            });
        }

        [[nodiscard]]
        const mesh& preview() const noexcept {
            return mesh_;
        }

        [[nodiscard]]
        mesh build() && noexcept {
            return std::move(mesh_);
        }

    private:
        mesh mesh_;
    };
}
