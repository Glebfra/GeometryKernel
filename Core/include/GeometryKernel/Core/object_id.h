#pragma once

#include <cstdint>
#include <functional>
#include <ostream>

namespace geometrykernel::core {
    class object_id {
    public:
        using value_type = std::uint64_t;

        constexpr object_id() noexcept = default;
        explicit constexpr object_id(value_type value) noexcept : value_(value) {}

        [[nodiscard]]
        constexpr value_type value() const noexcept {
            return  value_;
        }

        [[nodiscard]]
        constexpr bool is_valid() const noexcept {
            return value_ != 0;
        }

        explicit constexpr operator bool() const noexcept {
            return is_valid();
        }

        friend std::ostream& operator<<(std::ostream& os, const object_id id) noexcept {
            os << id.value();
            return os;
        }

        friend constexpr bool operator==(const object_id lhs, const object_id rhs) noexcept {
            return lhs.value_ == rhs.value_;
        }

        friend constexpr bool operator!=(const object_id lhs, const object_id rhs) noexcept {
            return !(lhs == rhs);
        }

        friend constexpr bool operator<(const object_id lhs, const object_id rhs) noexcept {
            return lhs.value_ < rhs.value_;
        }

    private:
        value_type value_ = 0;
    };
}

namespace std {
    template<>
    struct hash<geometrykernel::core::object_id> {
        size_t operator()(const geometrykernel::core::object_id id) const noexcept {
            return hash<geometrykernel::core::object_id::value_type>{}(id.value());
        }
    };
}