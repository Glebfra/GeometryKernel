#pragma once
#include <algorithm>
#include <array>
#include <complex>
#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <ostream>

#include "GeometryKernel/Core/tolerance.h"

namespace geometrykernel::mathematics {
    template<typename T, std::size_t N>
    class vector {
        static_assert(N > 0, "Vector dimension must be greater than zero.");
        static_assert(std::is_arithmetic_v<T>, "Vector elements must be arithmetic types.");

    public:
        using value_type = T;
        using size_type = std::size_t;
        using storage_type = std::array<T, N>;

        static constexpr size_type dimension = N;

    public:
        constexpr vector() noexcept = default;

        constexpr explicit vector(const T &value) noexcept {
            values_.fill(value);
        }

        constexpr vector(std::initializer_list<T> values) {
            if (values.size() != N) {
                throw std::invalid_argument("Initializer list size does not match vector dimension.");
            }
            std::copy(values.begin(), values.end(), values_.begin());
        }

        constexpr explicit vector(const storage_type &values) noexcept : values_(values) {
        }

    public:
        [[nodiscard]]
        constexpr size_type size() const noexcept {
            return N;
        }

        [[nodiscard]]
        constexpr bool empty() const noexcept {
            return false;
        }

        [[nodiscard]]
        constexpr T *data() noexcept {
            return values_.data();
        }

        [[nodiscard]]
        constexpr const T *data() const noexcept {
            return values_.data();
        }

        [[nodiscard]]
        constexpr T &operator[](size_type index) noexcept {
            return values_[index];
        }

        [[nodiscard]]
        constexpr const T &operator[](size_type index) const noexcept {
            return values_[index];
        }

        [[nodiscard]]
        constexpr T &at(size_type index) noexcept {
            return values_.at(index);
        }

        [[nodiscard]]
        constexpr const T &at(size_type index) const noexcept {
            return values_.at(index);
        }

        [[nodiscard]]
        constexpr auto begin() noexcept {
            return values_.begin();
        }

        [[nodiscard]]
        constexpr auto end() noexcept {
            return values_.end();
        }

        [[nodiscard]]
        constexpr auto begin() const noexcept {
            return values_.begin();
        }

        [[nodiscard]]
        constexpr auto end() const noexcept {
            return values_.end();
        }

        [[nodiscard]]
        constexpr const storage_type &values() const noexcept {
            return values_;
        }

    public:
        constexpr vector &operator+=(const vector &other) noexcept {
            for (size_type i = 0; i < N; ++i) {
                values_[i] += other.values_[i];
            }
            return *this;
        }

        constexpr vector &operator-=(const vector &other) noexcept {
            for (size_type i = 0; i < N; ++i) {
                values_[i] -= other.values_[i];
            }
            return *this;
        }

        template<typename ScalarT>
        constexpr vector &operator*=(ScalarT scalar) noexcept requires(std::is_arithmetic_v<T>) {
            for (size_type i = 0; i < N; ++i) {
                values_[i] *= scalar;
            }
            return *this;
        }

        template<typename ScalarT>
        constexpr vector &operator/=(ScalarT scalar) noexcept requires(std::is_arithmetic_v<T>) {
            for (size_type i = 0; i < N; ++i) {
                values_[i] /= scalar;
            }
            return *this;
        }

    public:
        [[nodiscard]]
        constexpr T dot(const vector &other) const noexcept {
            T result{};
            for (size_type i = 0; i < N; ++i) {
                result += values_[i] * other.values_[i];
            }
            return result;
        }

        [[nodiscard]]
        constexpr vector cross(const vector &other) const noexcept requires(N == 3) {
            return vector{
                values_[1] * other.values_[2] -
                values_[2] * other.values_[1],

                values_[2] * other.values_[0] -
                values_[0] * other.values_[2],

                values_[0] * other.values_[1] -
                values_[1] * other.values_[0]
            };
        }

        [[nodiscard]]
        constexpr bool is_zero() const noexcept {
            return squared_length() == T{};
        }

        [[nodiscard]]
        constexpr bool is_perpendicular(const vector &other) const noexcept {
            return dot(other) == T{};
        }

        [[nodiscard]]
        constexpr bool is_parallel(const vector &other) const noexcept {
            if (is_zero() || other.is_zero()) {
                return true;
            }

            for (size_type i = 0; i < N; ++i) {
                for (size_type j = i + 1; j < N; ++j) {
                    if (values_[i] * other.values_[j] != values_[j] * other.values_[i]) {
                        return false;
                    }
                }
            }

            return true;
        }

        [[nodiscard]]
        T angle_to(const vector &other) const requires (std::is_floating_point_v<T>) {
            const T lhs_length = length();
            const T rhs_length = other.length();

            if (lhs_length == T{} || rhs_length == T{}) {
                throw std::domain_error("Cannot calculate angle involving a zero vector.");
            }

            const T cosine = dot(other) / (lhs_length * rhs_length);
            return std::acos(std::clamp(cosine, T{-1}, T{1}));
        }

        [[nodiscard]]
        bool almost_equal(const vector &other, const core::tolerance &tolerance) const noexcept {
            for (size_type i = 0; i < N; ++i) {
                if (std::abs(values_[i] - other.values_[i]) > tolerance.linear()) {
                    return false;
                }
            }

            return true;
        }

        [[nodiscard]]
        constexpr T squared_length() const noexcept {
            return dot(*this);
        }

        [[nodiscard]]
        constexpr T length() const noexcept {
            return static_cast<T>(std::sqrt(squared_length()));
        }

        [[nodiscard]]
        constexpr vector normalized() const {
            const T magnitude = length();
            if (magnitude == T{}) {
                throw std::domain_error("Cannot normalize a zero vector.");
            }
            return *this / magnitude;
        }

    public:
        [[nodiscard]]
        constexpr vector operator+() const noexcept {
            return *this;
        }

        [[nodiscard]]
        constexpr vector operator-() const noexcept {
            vector result;

            for (size_type i = 0; i < N; ++i) {
                result[i] = -values_[i];
            }

            return result;
        }

        [[nodiscard]]
        friend constexpr vector operator+(vector lhs, const vector &rhs) noexcept {
            return lhs += rhs;
        }

        [[nodiscard]]
        friend constexpr vector operator-(vector lhs, const vector &rhs) noexcept {
            return lhs -= rhs;
        }

        template<typename ScalarT>
        [[nodiscard]]
        friend constexpr vector operator*(vector lhs, const ScalarT scalar) noexcept {
            return lhs *= scalar;
        }

        template<typename ScalarT>
        [[nodiscard]]
        friend constexpr vector operator*(const ScalarT scalar, vector rhs) noexcept {
            return rhs *= scalar;
        }

        template<typename ScalarT>
        [[nodiscard]]
        friend constexpr vector operator/(vector lhs, const ScalarT scalar) noexcept {
            return lhs /= scalar;
        }

        [[nodiscard]]
        friend constexpr bool operator==(const vector &, const vector &) noexcept = default;

    private:
        storage_type values_;
    };

    template<typename T, std::size_t N>
    std::ostream &operator<<(std::ostream &stream, const vector<T, N> &value) {
        stream << '(';
        for (std::size_t i = 0; i < N; ++i) {
            if (i != 0) {
                stream << ", ";
            }

            stream << value[i];
        }
        return stream << ')';
    }
}
