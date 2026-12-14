#pragma once

#include <string>

namespace geometrykernel::core {
    enum class error_code {
        none = 0,

        unknown,
        invalid_argument,
        invalid_state,
        not_implemented,

        invalid_object_id,
        object_not_found,

        invalid_geometry,
        degenerate_geometry,
        unsupported_geometry,
        geometry_out_of_range,

        numerical_error,
        division_by_zero,
        overflow,
        underflow,

        invalid_topology,
        disconnected_topology,
        non_manifold_topology,

        modeling_failed,
        intersection_failed,
        boolean_operation_failed
    };

    class error {
    public:
        error() = default;

        explicit error(const error_code code, const std::string &message = {})
            : code_(code), message_(message) {
        }

        [[nodiscard]]
        error_code code() const noexcept {
            return code_;
        }

        [[nodiscard]]
        const std::string &message() const noexcept {
            return message_;
        }

        [[nodiscard]]
        bool has_error() const noexcept {
            return code_ != error_code::none;
        }

        explicit operator bool() const noexcept {
            return has_error();
        }

    private:
        error_code code_ = error_code::none;
        std::string message_;
    };
}
