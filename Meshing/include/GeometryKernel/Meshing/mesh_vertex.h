#pragma once
#include "GeometryKernel/Mathematics/vector.h"

namespace geometrykernel::meshing {
    using mathematics::vector3d;

    struct mesh_vertex {
        vector3d position{};
    };
}