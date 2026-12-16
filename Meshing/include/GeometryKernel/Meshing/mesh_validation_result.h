#pragma once

#include <vector>
#include "mesh_validation_error.h"

namespace geometrykernel::meshing {
    class mesh_validation_result {
    public:
        using error_container = std::vector<mesh_validation_error>;

        [[nodiscard]]
        bool is_valid() const noexcept {
            return errors_.empty();
        }

        [[nodiscard]]
        std::size_t error_count() const noexcept {
            return errors_.size();
        }

        [[nodiscard]]
        const error_container& errors() const noexcept {
            return errors_;
        }

    private:
        error_container errors_;
        
        friend class mesh_validator;
    };
}