#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <initializer_list>
#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <ostream>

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
        constexpr T &at(size_type index) {
            return values_.at(index);
        }

        [[nodiscard]]
        constexpr const T &at(size_type index) const {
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
        constexpr vector &operator*=(ScalarT scalar) noexcept requires(std::is_arithmetic_v<ScalarT>) {
            for (size_type i = 0; i < N; ++i) {
                values_[i] *= scalar;
            }
            return *this;
        }

        template<typename ScalarT>
        constexpr vector &operator/=(ScalarT scalar) noexcept requires(std::is_arithmetic_v<ScalarT>) {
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
        constexpr bool is_zero(
            T tolerance = static_cast<T>(1e-6)
        ) const noexcept requires (std::is_floating_point_v<T>) {
            return squared_length() <= tolerance * tolerance;
        }

        [[nodiscard]]
        constexpr bool is_finite() const noexcept {
            for (const auto &value: values_) {
                if (!std::isfinite(value)) {
                    return false;
                }
            }

            return true;
        }

        [[nodiscard]]
        constexpr bool is_almost_equal(
            const vector &other,
            T maximum_absolute_error = static_cast<T>(1e-6)
        ) const noexcept requires (std::is_floating_point_v<T>) {
            for (std::size_t i = 0; i < N; ++i) {
                if (absolute(values_[i] - other.values_[i]) > maximum_absolute_error) {
                    return false;
                }
            }

            return true;
        }

        [[nodiscard]]
        bool is_perpendicular(
            const vector &other,
            T maximum_absolute_error = static_cast<T>(1e-6)
        ) const noexcept requires (std::is_floating_point_v<T>) {
            const T length_a = length();
            const T length_b = other.length();

            if (length_a <= maximum_absolute_error ||
                length_b <= maximum_absolute_error) {
                return false;
            }

            const T cosine = dot(other) / (length_a * length_b);
            return absolute(cosine) < maximum_absolute_error;
        }

        [[nodiscard]]
        bool is_parallel(
            const vector &other,
            T maximum_absolute_error = static_cast<T>(1e-6)
        ) const noexcept requires (std::is_floating_point_v<T>) {
            const T length_a = length();
            const T length_b = other.length();

            if (length_a <= maximum_absolute_error ||
                length_b <= maximum_absolute_error) {
                return false;
            }

            const T cosine = dot(other) / (length_a * length_b);
            return absolute(absolute(cosine) - static_cast<T>(1)) <= maximum_absolute_error;
        }

        [[nodiscard]]
        T angle_to(
            const vector &other,
            T maximum_absolute_error = static_cast<T>(1e-6)
        ) const requires (std::is_floating_point_v<T>) {
            const T length_a = length();
            const T length_b = other.length();

            if (length_a <= maximum_absolute_error ||
                length_b <= maximum_absolute_error) {
                throw std::domain_error("Cannot calculate angle involving a zero vector.");
            }

            const T cosine = dot(other) / (length_a * length_b);
            return std::acos(std::clamp(cosine, T{-1}, T{1}));
        }

        [[nodiscard]]
        constexpr T squared_length() const noexcept {
            return dot(*this);
        }

        [[nodiscard]]
        T length() const noexcept {
            return static_cast<T>(std::sqrt(squared_length()));
        }

        [[nodiscard]]
        vector normalized() const requires(std::is_floating_point_v<T>) {
            const T magnitude = length();
            if (magnitude <= T{}) {
                throw std::domain_error("Cannot normalize a zero vector.");
            }
            return *this / magnitude;
        }

        [[nodiscard]]
        constexpr T l1_norm() const noexcept requires(std::is_floating_point_v<T>) {
            T result{};
            for (const auto& value : values_) {
                result += absolute(value);
            }

            return result;
        }

        [[nodiscard]]
        T l2_norm() const noexcept {
            return length();
        }

        [[nodiscard]]
        constexpr vector negate() const noexcept {
            return -*this;
        }

    public:
        template<std::size_t OtherN>
        [[nodiscard]]
        constexpr vector<T, OtherN> to() const noexcept {
            vector<T, OtherN> result{};

            constexpr std::size_t count = N < OtherN ? N : OtherN;
            for (std::size_t i = 0; i < count; ++i) {
                result[i] = values_[i];
            }

            return result;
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
        friend constexpr vector operator*(
            vector lhs,
            const ScalarT scalar
        ) noexcept requires(std::is_arithmetic_v<ScalarT>) {
            return lhs *= scalar;
        }

        template<typename ScalarT>
        [[nodiscard]]
        friend constexpr vector operator*(
            const ScalarT scalar,
            vector rhs
        ) noexcept requires(std::is_arithmetic_v<ScalarT>) {
            return rhs *= scalar;
        }

        [[nodiscard]]
        friend constexpr T operator*(
            const vector& lhs,
            const vector& rhs
        ) noexcept {
            return lhs.dot(rhs);
        }

        template<typename ScalarT>
        [[nodiscard]]
        friend constexpr vector operator/(
            vector lhs,
            const ScalarT scalar
        ) noexcept requires(std::is_arithmetic_v<ScalarT>) {
            return lhs /= scalar;
        }

        [[nodiscard]]
        friend constexpr bool operator==(const vector &, const vector &) noexcept = default;

        [[nodiscard]]
        friend constexpr bool operator!=(const vector &lhs, const vector &rhs) noexcept {
            return !(lhs == rhs);
        }

    private:
        storage_type values_{};

        [[nodiscard]]
        static constexpr T absolute(T value) noexcept requires(std::is_floating_point_v<T>) {
            return value < T{} ? -value : value;
        }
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

    using vector1 = vector<float, 1>;
    using vector2 = vector<float, 2>;
    using vector3 = vector<float, 3>;
    using vector4 = vector<float, 4>;

    using vector1d = vector<double, 1>;
    using vector2d = vector<double, 2>;
    using vector3d = vector<double, 3>;
    using vector4d = vector<double, 4>;
}
