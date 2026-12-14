#pragma once
#include <cmath>

namespace geometrykernel::core {
    class tolerance {
    public:
        explicit constexpr tolerance(const double linear = 1e-6, const double angular = 1e-9) noexcept
            : linear_(linear), angular_(angular) {
        }

        [[nodiscard]]
        constexpr double linear() const noexcept {
            return linear_;
        }

        [[nodiscard]]
        constexpr double angular() const noexcept {
            return angular_;
        }

        [[nodiscard]]
        bool is_valid() const noexcept {
            return std::isfinite(linear_) &&
                   std::isfinite(angular_) &&
                   linear_ > 0.0 &&
                   angular_ > 0.0;
        }

    private:
        double linear_;
        double angular_;
    };
}
