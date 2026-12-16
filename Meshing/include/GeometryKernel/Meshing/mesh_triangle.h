#pragma once
#include <cstdint>
#include <ostream>

namespace geometrykernel::meshing {
    struct mesh_triangle {
        using index_type = std::uint32_t;

        index_type a{};
        index_type b{};
        index_type c{};
    };

    inline std::ostream& operator<<(std::ostream& stream, const mesh_triangle& triangle) {
        stream << "(" << triangle.a << ", " << triangle.b << ", " << triangle.c << ")";
        return stream;
    }
}
